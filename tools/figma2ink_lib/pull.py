# Design: docs/design/figma-to-code.md
"""Read the Figma pages named in manifest.json and keep only what the generator needs.

Snapshot node: name, type (frame, text, rect, instance), box [x, y, width, height] relative to the parent, and when they
apply: pin, fill, stroke, radius, hidden, layout, text, refs, component, props, children. Instances keep no children:
their component is generated on its own.
"""
import http.client
import json
import os
import re
import time
import urllib.error
import urllib.parse
import urllib.request
from concurrent.futures import ThreadPoolExecutor

API = "https://api.figma.com/v1"
PIN = {"LEFT": "start", "TOP": "start", "RIGHT": "end", "BOTTOM": "end", "LEFT_RIGHT": "stretch", "TOP_BOTTOM": "stretch"}
CONTAINERS = {"FRAME", "GROUP", "COMPONENT"}


class PullError(Exception):
    pass


# ---- REST ----


def read_url(request, what, tries=4):
    """Body of one GET. Figma drops slow transfers now and then, so network errors are retried."""
    for left in range(tries - 1, -1, -1):
        try:
            with urllib.request.urlopen(request, timeout=30) as response:
                return response.read()
        except urllib.error.HTTPError as e:
            if e.code not in (429, 500, 502, 503, 504) or not left:
                hint = " (token sai hoặc thiếu quyền File content)" if e.code in (401, 403) else ""
                raise PullError(f"Figma trả lỗi {e.code} khi {what}{hint}") from e
        except (urllib.error.URLError, TimeoutError, ConnectionError, http.client.IncompleteRead) as e:
            if not left:
                raise PullError(f"đứt mạng khi {what}: {e}") from e
        time.sleep(2 * (tries - left))
    raise AssertionError


def api_get(path, token):
    request = urllib.request.Request(API + path, headers={"X-Figma-Token": token})
    return json.loads(read_url(request, f"gọi {path.split('?')[0]}"))


def token():
    value = os.environ.get("FIGMA_TOKEN")
    if not value:
        raise PullError("chưa đặt FIGMA_TOKEN (Figma → Settings → Security → Personal access tokens, "
                        "quyền File content: Read-only)")
    return value


def fetch_pages(manifest):
    """{page key: document node}. One call per page (1 to 2 MB each), all at once; api_get() retries a dropped call."""
    def fetch(item):
        key, node_id = item
        data = api_get(f"/files/{manifest['file_key']}/nodes?ids={urllib.parse.quote(node_id)}", token())
        entry = (data.get("nodes") or {}).get(node_id)
        if not entry:
            raise PullError(f"file Figma không có page {node_id} ('{key}' trong manifest.json)")
        return key, entry

    with ThreadPoolExecutor(3) as pool:
        return dict(pool.map(fetch, manifest["pages"].items()))


def fetch_images(file_key, ids):
    """{node id: PNG bytes} exported at 1x."""
    def export(part):
        path = f"/images/{file_key}?ids={urllib.parse.quote(','.join(part))}&format=png&scale=1"
        return api_get(path, token()).get("images", {}).items()

    def download(item):
        return item[0], read_url(item[1], "tải ảnh")

    with ThreadPoolExecutor(8) as pool:
        urls = [item for part in pool.map(export, [ids[i:i + 9] for i in range(0, len(ids), 9)]) for item in part]
        return dict(pool.map(download, urls))


# ---- Names ----


def variant_values(name):
    """{'state': 'focus'} from the variant name 'state=focus'."""
    return dict(part.split("=", 1) for part in name.split(", ")) if "=" in name else {}


class Names:
    """What every component id of the icon and kit pages stands for."""

    def __init__(self):
        self.by_id = {}

    def add_page(self, page):
        for node in page.get("children", []):
            if node["type"] == "COMPONENT_SET":
                for variant in node.get("children", []):
                    self.by_id[variant["id"]] = (node["name"], variant_values(variant["name"]))
            elif node["type"] == "COMPONENT":
                self.by_id[node["id"]] = (node["name"], {})

    def bitmap(self, component_id):
        """'flashcard_15' for an icon, 'press_a' for a gesture, None otherwise."""
        name, values = self.by_id.get(component_id, ("", {}))
        if name.startswith("icon/"):
            return f"{name[5:]}_{values.get('size', '')}"
        return values.get("gesture") if name.startswith("gesture/") else None


# ---- Simplifier ----


class Simplifier:
    def __init__(self, names):
        self.names = names
        self.errors = []

    def error(self, node, message):
        self.errors.append(f"layer '{node.get('name', '?')}' ({node.get('id', '?')}): {message}")

    def number(self, node, value, what):
        if abs(value - round(value)) > 0.01:
            self.error(node, f"{what} không nguyên: {value:g}; làm tròn trong Figma")
        return int(round(value))

    def box(self, node, origin):
        box = node.get("absoluteBoundingBox")
        if not box:
            self.error(node, "không có toạ độ")
            return [0, 0, 0, 0]
        values = (box["x"] - origin[0], box["y"] - origin[1], box["width"], box["height"])
        return [self.number(node, v, k) for v, k in zip(values, ("x", "y", "bề rộng", "chiều cao"))]

    def level(self, node, paints, what):
        """0 (black) or 255 (white) of the only visible paint, None when there is none."""
        shown = [p for p in paints or [] if p.get("visible", True)]
        if not shown:
            return None
        color = shown[0].get("color", {})
        rgb = [round(color.get(k, 0) * 255) for k in "rgb"]
        solid = len(shown) == 1 and shown[0].get("type") == "SOLID" and shown[0].get("opacity", 1) * color.get("a", 1) > 0.999
        if not solid or rgb not in ([0, 0, 0], [255, 255, 255]):
            self.error(node, f"{what} phải là một lớp màu đặc, đen hoặc trắng")
            return 0
        return rgb[0]

    def pins(self, node):
        constraints = node.get("constraints", {})
        pins = [PIN.get(constraints.get(axis, "LEFT")) for axis in ("horizontal", "vertical")]
        if None in pins:
            self.error(node, "constraints Center hoặc Scale: chỉ nhận Left, Right, Left and right (và Top, Bottom)")
        return [p or "start" for p in pins]

    def node(self, node, origin, in_layout):
        """Simplified copy of a node, None when it draws nothing."""
        kind = node["type"]
        hidden = not node.get("visible", True)
        if hidden and not node["name"].startswith("?") and "visible" not in (node.get("componentPropertyReferences") or {}):
            return None
        if node.get("opacity", 1) < 0.999 or any(e.get("visible", True) for e in node.get("effects", [])):
            self.error(node, "opacity dưới 100 % hoặc có effect: panel 1 bit không vẽ được")
        out = {"name": node["name"], "type": "", "box": self.box(node, origin)}
        if hidden:
            out["hidden"] = True
        if in_layout and node.get("layoutPositioning") != "ABSOLUTE":
            out["fill_parent"] = [node.get(f"layoutSizing{axis}") == "FILL" for axis in ("Horizontal", "Vertical")]
        else:
            out["pin"] = self.pins(node)
        refs = {k: v.split("#")[0] for k, v in (node.get("componentPropertyReferences") or {}).items()}
        if refs:
            out["refs"] = refs
        handler = {"TEXT": self.text, "RECTANGLE": self.rect, "INSTANCE": self.instance}.get(kind)
        if kind in CONTAINERS:
            handler = self.frame
        if handler is None:
            self.error(node, f"kiểu layer {kind} chưa hỗ trợ; đường kẻ dùng Rectangle, icon dùng component icon/…")
            return None
        handler(node, out)
        return out

    def rect(self, node, out):
        out["type"] = "rect"
        self.paints(node, out)

    def paints(self, node, out):
        fill = self.level(node, node.get("fills"), "fill")
        stroke = self.level(node, node.get("strokes"), "stroke") if node.get("strokeWeight") else None
        radii = set(node.get("rectangleCornerRadii") or [node.get("cornerRadius", 0)])
        if len(radii) > 1:
            self.error(node, "các góc bo khác nhau")
        if fill is not None:
            out["fill"] = fill
        if stroke is not None:
            if node.get("strokeAlign", "INSIDE") != "INSIDE" or node.get("individualStrokeWeights"):
                self.error(node, "stroke phải canh Inside và dày đều bốn cạnh")
            out["stroke"] = {"level": stroke, "width": self.number(node, node["strokeWeight"], "độ dày stroke")}
        if max(radii):
            out["radius"] = self.number(node, max(radii), "corner radius")

    def text(self, node, out):
        style = node.get("style", {})
        out["type"] = "text"
        out["text"] = node.get("characters", "")
        out["font"] = [style.get("fontFamily"), round(style.get("fontSize", 0)), round(style.get("lineHeightPx", 0))]
        out["align"] = {"LEFT": "start", "CENTER": "center", "RIGHT": "end"}.get(style.get("textAlignHorizontal", "LEFT"))
        out["color"] = self.level(node, node.get("fills"), "màu chữ") or 0
        # REST reports TRUNCATE instead of HEIGHT for a hugging text with "Truncate text" on; the sizing tells them apart.
        resize = style.get("textAutoResize", "NONE")
        if resize == "WIDTH_AND_HEIGHT":
            out["auto"] = "width"
        elif resize == "HEIGHT" or node.get("layoutSizingVertical") == "HUG":
            out["auto"] = "height"
        if style.get("maxLines"):
            out["lines"] = int(style["maxLines"])
        if out["align"] is None or any(node.get("characterStyleOverrides", [])) or abs(style.get("letterSpacing", 0)) > 0.01:
            self.error(node, "chữ canh đều hai bên, nhiều style hoặc có letter spacing: chưa hỗ trợ")
        if style.get("textAlignVertical", "TOP") != "TOP":
            self.error(node, "chữ canh giữa hoặc dưới theo chiều dọc: chỉ nhận Top")

    def frame(self, node, out):
        out["type"] = "frame"
        self.paints(node, out)
        mode = node.get("layoutMode", "NONE")
        if mode != "NONE":
            if mode == "GRID" or node.get("layoutWrap") == "WRAP":
                self.error(node, "Auto Layout Wrap hoặc Grid: chưa hỗ trợ")
            if node.get("primaryAxisAlignItems", "MIN") != "MIN" or node.get("counterAxisAlignItems", "MIN") != "MIN":
                self.error(node, "Auto Layout phải canh Top left")
            out["layout"] = {
                "column": mode == "VERTICAL",
                "gap": self.number(node, node.get("itemSpacing", 0), "item spacing"),
                "pad": [self.number(node, node.get("padding" + side, 0), "padding") for side in ("Left", "Top", "Right", "Bottom")],
                "hug": [node.get(f"layoutSizing{axis}") == "HUG" for axis in ("Horizontal", "Vertical")],
            }
        box = node["absoluteBoundingBox"]
        children = (self.node(child, (box["x"], box["y"]), mode != "NONE") for child in node.get("children", []))
        out["children"] = [child for child in children if child]

    def instance(self, node, out):
        out["type"] = "instance"
        name, values = self.names.by_id.get(node.get("componentId"), (None, {}))
        if name is None:
            self.error(node, "instance của component ngoài page Icons và Kit trong manifest.json")
            name = "?"
        out["component"] = name
        if name.startswith(("icon/", "gesture/")):
            out["bitmap"] = self.names.bitmap(node["componentId"])
            out["size"] = int(values.get("size") or name.rsplit("_", 1)[1])
            return
        out["props"] = self.props(node)
        if node.get("isExposedInstance"):
            out["exposed"] = True

    def props(self, node):
        """Property values of an instance; exposed nested instances are nested under their layer name."""
        out = {}
        for key, prop in (node.get("componentProperties") or {}).items():
            value = prop["value"]
            if prop["type"] == "INSTANCE_SWAP":
                value = self.names.bitmap(value)
                if value is None:
                    self.error(node, f"thuộc tính '{key.split('#')[0]}' phải là icon hoặc gesture")
            elif prop["type"] == "TEXT" and not value.strip():
                value = ""  # Figma keeps no empty text property; a space stands for it
            out[key.split("#")[0]] = value
        for child in self.exposed(node):
            out[child["name"]] = self.props(child)
        return out

    def exposed(self, node):
        for child in node.get("children", []):
            if child["type"] == "INSTANCE":
                if child.get("isExposedInstance"):
                    yield child
            else:
                yield from self.exposed(child)


# ---- Snapshot ----


def bitmap_rows(simplifier, node):
    """Rows of '#' and '.' of an icon drawn as pixel-aligned black rectangles."""
    box = node["absoluteBoundingBox"]
    width, height = round(box["width"]), round(box["height"])
    rows = [["."] * width for _ in range(height)]
    for child in node.get("children", []):
        if child["type"] != "RECTANGLE":
            simplifier.error(child, "icon và glyph phải ghép từ Rectangle nằm đúng pixel")
            continue
        x, y, w, h = simplifier.box(child, (box["x"], box["y"]))
        for row in rows[y:y + h]:
            row[x:x + w] = "#" * w
    return ["".join(row) for row in rows]


def property_order(item):
    """Properties in the order they were added in Figma (the number after '#'), variant axes last. Struct fields follow it."""
    key, definition = item
    number = re.search(r"#(\d+):(\d+)$", key)
    return (definition["type"] == "VARIANT", [int(n) for n in number.groups()] if number else [0, 0])


def component_entry(simplifier, node, description):
    is_set = node["type"] == "COMPONENT_SET"
    props = {}
    for key, definition in sorted((node.get("componentPropertyDefinitions") or {}).items(), key=property_order):
        name = key.split("#")[0]
        kind = {"TEXT": "text", "BOOLEAN": "bool", "INSTANCE_SWAP": "bitmap", "VARIANT": "variant"}[definition["type"]]
        props[name] = {"kind": kind}
        if kind == "variant":
            props[name]["options"] = definition["variantOptions"]
        if kind == "bitmap":
            source = simplifier.names.by_id.get(definition["defaultValue"], ("", {}))[0]
            props[name]["kind"] = "gesture" if source.startswith("gesture/") else "icon"
    entry = {"name": node["name"], "id": node["id"], "props": props}
    if "@size" in description:
        entry["sized"] = True
    if "@native" in description:
        entry["native"] = True
        return entry
    entry["variants"] = []
    for variant in node["children"] if is_set else [node]:
        box = variant["absoluteBoundingBox"]
        shape = simplifier.node(dict(variant, constraints={}), (box["x"], box["y"]), False)
        entry["variants"].append({"values": variant_values(variant["name"]) if is_set else {}, "node": shape})
    return entry


def make_snapshot(manifest, pages):
    """(snapshot, errors)."""
    names = Names()
    names.add_page(pages["icons"]["document"])
    names.add_page(pages["kit"]["document"])
    simplifier = Simplifier(names)
    icons, gestures = {}, {}
    for node in pages["icons"]["document"]["children"]:
        if node["type"] != "COMPONENT_SET" or node["name"] in manifest["skip"]:
            continue
        for variant in node["children"]:
            values, rows = variant_values(variant["name"]), bitmap_rows(simplifier, variant)
            if node["name"].startswith("icon/"):
                icons[f"{node['name'][5:]}_{values['size']}"] = rows
            elif node["name"].startswith("gesture/"):
                gestures.setdefault(values["gesture"], {})[node["name"][8:]] = rows
    notes = {**pages["kit"].get("components", {}), **pages["kit"].get("componentSets", {})}
    components = [component_entry(simplifier, node, notes.get(node["id"], {}).get("description", ""))
                  for node in pages["kit"]["document"]["children"] if node["type"] in ("COMPONENT_SET", "COMPONENT")]
    layouts = []
    for node in pages["layouts"]["document"]["children"]:
        match = re.fullmatch(r"(\w+)_(portrait|landscape)", node["name"])
        if node["type"] != "FRAME" or not match:
            simplifier.error(node, "page Bố cục chỉ chứa frame tên <view>_portrait hoặc <view>_landscape")
            continue
        box = node["absoluteBoundingBox"]
        shape = simplifier.node(dict(node, constraints={}), (box["x"], box["y"]), False)
        layouts.append({"view": match[1], "landscape": match[2] == "landscape", "id": node["id"], "node": shape})
    return {"icons": icons, "gestures": gestures, "components": components, "layouts": layouts}, simplifier.errors
