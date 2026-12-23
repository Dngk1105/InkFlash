# Design: docs/design/figma-to-code.md
"""Snapshot → draw operations.

A position is an edge: (base, offset). Bases are the edges of the rect given to the C function (x0, y0, x1, y1), the edges
of the canvas (cx1, cy1) and the running position of an Auto Layout that is measured on the device (at0, at1, ...).
A box is four edges: left, top, right, bottom.

Operations are tuples, so equal drawing in two variants compares equal and is emitted once:
    ("fill", box, radius, level)                    ("stroke", box, width, radius, level)
    ("text", box, style, source, level, drop)       style: (font symbol, align, max lines); source: ("field" | "literal", value)
    ("icon", left, top, source)                     ("gesture", left, top, size, source)
    ("call", component, box, source)                source: ("field", name) or ("literal", props as JSON)
    ("array", field, component, column, box, item length, pitch)
    ("if", bool field, operations)
    ("flow", depth, column, start, items)           items: (bool field or None, operations, advance)
    advance: px, "result" (size returned by the last operation), ("array", field, pitch, gap),
             ("nested", depth, gap, padding), "fill" (takes the rest: what follows is only shown in its place), "unknown"
"""
import json
import re
from dataclasses import dataclass, field

IDENT = re.compile(r"[a-z][a-z0-9_]*")

# Figma family, font size → (ink_ui font symbol, line height px).
FONTS = {
    ("Ink Sans 12", 16): ("sans_12", 20),
    ("Ink Sans 14", 16): ("sans_14", 22),
    ("Ink Sans 14 Bold", 16): ("sans_14_bold", 23),
    ("Ink Sans 16", 16): ("sans_16", 27),
    ("Ink Sans 16 Bold", 16): ("sans_16_bold", 26),
    ("Ink Sans 20", 16): ("sans_20", 33),
    ("Ink Sans 20 Bold", 16): ("sans_20_bold", 32),
    ("Ink Serif 16", 16): ("serif_16", 23),
    ("Ink Serif 28", 16): ("serif_28", 41),
    ("Ink Serif 36", 16): ("serif_36", 51),
    ("Ink Serif 72", 16): ("serif_72", 52),
}


@dataclass(frozen=True)
class Field:
    """One struct field. kind: text, bool, icon, gesture, enum, number, struct, array."""

    name: str
    kind: str
    type: object = None  # enum: tuple of options; struct and array: component name
    counts: tuple = (0, 0)  # array: items drawn in Figma, portrait and landscape


@dataclass
class Component:
    name: str
    fields: list
    axes: dict = field(default_factory=dict)  # every variant axis, orientation included: options
    variants: list = field(default_factory=list)  # [(axis values, operations, height)]
    native: bool = False


@dataclass
class View:
    name: str
    fields: list
    operations: dict  # landscape → operations
    samples: dict  # landscape → data as drawn in Figma
    ids: dict  # landscape → Figma node id
    sizes: dict = field(default_factory=dict)  # field of an @size component → {landscape: (width, height)}


def add(edge, offset):
    return (edge[0], edge[1] + offset)


class Compiler:
    def __init__(self, snapshot):
        self.snapshot = snapshot
        self.shapes = {c["name"]: c for c in snapshot["components"]}
        self.errors = []
        self.warnings = []
        self.owner = ""
        self.fields = []
        self.sample = {}
        self.sizes = {}
        self.is_view = False

    def error(self, node, message):
        self.errors.append(f"{self.owner}, layer '{node['name']}': {message}")

    # ---- Fields ----

    def add_field(self, node, new):
        """Register a struct field. The same field may be drawn at two places, with the same type."""
        if not IDENT.fullmatch(new.name):
            self.error(node, f"tên '{new.name}' không hợp lệ: chữ thường, số, '_', bắt đầu bằng chữ")
        old = next((f for f in self.fields if f.name == new.name), None)
        if old is None:
            self.fields.append(new)
        elif (old.kind, old.type) != (new.kind, new.type):
            self.error(node, f"field '{new.name}' đã có với kiểu khác")
        elif old.kind == "array":
            self.fields[self.fields.index(old)] = Field(old.name, "array", old.type, tuple(map(max, old.counts, new.counts)))

    def source(self, node, kind, value, ref):
        """("field", name) when the layer is dynamic, ("literal", value) otherwise."""
        name = node.get("refs", {}).get(ref)
        if self.is_view:
            name = node["name"].lstrip("?~")
            name = name[1:-1] if re.fullmatch(r"\{.*\}", name) else None
        elif kind == "struct" and node.get("exposed"):
            name = node["name"]
        if name is None:
            return ("literal", json.dumps(value, ensure_ascii=False, sort_keys=True) if isinstance(value, dict) else value)
        if self.is_view or kind == "struct":
            self.add_field(node, Field(name, kind, node.get("component") if kind == "struct" else None))
        self.sample[name] = value
        return ("field", name)

    def optional(self, node):
        """Name of the bool field that shows the layer, None for a layer that is always drawn."""
        if "visible" in node.get("refs", {}):
            return node["refs"]["visible"]
        if not node["name"].startswith("?"):
            return None
        name = "show_" + node["name"].strip("?{}")
        self.add_field(node, Field(name, "bool"))
        self.sample[name] = not node.get("hidden", False)
        return name

    # ---- Geometry ----

    @staticmethod
    def place(child, parent, box):
        """Box of a child from its constraints, or from its sizing inside an Auto Layout."""
        edges = []
        for axis in (0, 1):
            low, high = box[axis], box[axis + 2]
            start, end = child["box"][axis], child["box"][axis] + child["box"][axis + 2]
            back = parent["box"][axis + 2]
            pin = child["pin"][axis] if "pin" in child else ("stretch" if child["fill_parent"][axis] else "start")
            edges.append((add(high, start - back) if pin == "end" else add(low, start),
                          add(low, end) if pin == "start" else add(high, end - back)))
        return (edges[0][0], edges[1][0], edges[0][1], edges[1][1])

    def heights(self, name):
        """Different heights of a component within one orientation; more than one means it must be measured."""
        found = {}
        for variant in self.shapes[name].get("variants", []):
            found.setdefault(variant["values"].get("orientation"), set()).add(variant["node"]["box"][3])
        return max((len(v) for v in found.values()), default=1)

    def length(self, node, column):
        """Length of a child along an Auto Layout: px, or how to measure it: result, array, nested, fill, unknown."""
        if node.get("fill_parent", (False, False))[1 if column else 0]:
            return "fill"
        fixed = node["box"][3 if column else 2]
        if node["type"] == "text":
            return "result" if node.get("auto") == ("height" if column else "width") else fixed
        if node["type"] == "instance":
            return "result" if column and "props" in node and self.heights(node["component"]) > 1 else fixed
        if node["name"].startswith("*"):
            return "array"
        layout = node.get("layout")
        if not layout or not layout["hug"][1 if column else 0] or not self.is_dynamic(node):
            return fixed
        return "nested" if layout["column"] == column else "unknown"

    def is_dynamic(self, node):
        layout = node.get("layout")
        return any(c["name"].startswith("?") or c.get("auto") or (layout and not isinstance(self.length(c, layout["column"]), int))
                   or (c["type"] == "frame" and self.is_dynamic(c)) for c in node.get("children", []))

    # ---- Layers ----

    def node(self, node, box, depth, in_flow=False):
        """Operations of a layer, wrapped in "if" when it is optional."""
        name = self.optional(node)
        operations = self.body(node, box, depth, in_flow)
        return (("if", name, operations),) if name else operations

    def body(self, node, box, depth, in_flow):
        return {"rect": self.paints, "text": self.text, "instance": self.instance, "frame": self.frame}[node["type"]](
            node, box, depth, in_flow)

    def paints(self, node, box, _depth=0, _in_flow=False):
        out = []
        if "fill" in node:
            out.append(("fill", box, node.get("radius", 0), node["fill"]))
        if "stroke" in node:
            out.append(("stroke", box, node["stroke"]["width"], node.get("radius", 0), node["stroke"]["level"]))
        return tuple(out)

    def text(self, node, box, _depth, in_flow):
        family, size, line = node["font"]
        font, line_px = FONTS.get((family, size), (None, 0))
        if font is None:
            self.error(node, f"font '{family}' cỡ {size} không có trong ink_ui; dùng text style sans_* hoặc serif_*")
            return ()
        if line != line_px:
            self.error(node, f"line height {line} px khác {line_px} px của text style {font}")
        auto = node.get("auto")
        left, top, right, bottom = box
        if auto == "width":
            right, bottom = ("cx1", 0), add(top, line_px)
        elif auto == "height" and not in_flow:
            bottom = ("cy1", 0)
        elif not auto and node["box"][3] < line_px:
            self.error(node, f"cao {node['box'][3]} px, không đủ một dòng {line_px} px")
        source = self.source(node, "text", node["text"] if node["text"].strip() else "", "characters")
        drop = node["name"].lstrip("?").startswith("~")
        style = (font, node["align"], node.get("lines", 0) if auto == "height" else 0)
        return (("text", (left, top, right, bottom), style, source, node["color"], drop),)

    def instance(self, node, box, _depth, _in_flow):
        if "bitmap" in node:
            is_icon = node["component"].startswith("icon/")
            source = self.source(node, "icon" if is_icon else "gesture", node["bitmap"], "mainComponent")
            return (("icon", box[0], box[1], source),) if is_icon else (("gesture", box[0], box[1], node["size"], source),)
        source = self.source(node, "struct", node["props"], "")
        if source[0] == "field" and self.shapes[node["component"]].get("sized"):
            self.sizes.setdefault(source[1], {})[self.landscape] = tuple(node["box"][2:])
        return (("call", node["component"], box, source),)

    def frame(self, node, box, depth, in_flow):
        out = self.paints(node, box)
        if node["name"].lstrip("?").startswith("*"):
            return out + self.array(node, box)
        children, layout = node["children"], node.get("layout")
        if layout and (in_flow or any(self.length(c, layout["column"]) != c["box"][3 if layout["column"] else 2]
                                      or c["name"].startswith("?") for c in children[:-1])):
            return out + (self.flow(node, box, depth),)
        for child in children:
            if not (self.is_view and child["name"] == "system:bar"):
                out += self.node(child, self.place(child, node, box), depth)
        return out

    def flow(self, node, box, depth):
        """Auto Layout whose positions depend on measured children."""
        layout = node["layout"]
        axis = 1 if layout["column"] else 0
        at = (f"at{depth}", 0)
        limit = add(box[axis + 2], -layout["pad"][axis + 2])
        items = []
        for child in node["children"]:
            length = self.length(child, layout["column"])
            if length == "unknown" and child is not node["children"][-1]:
                self.error(child, "frame Hug khác chiều với Auto Layout cha chỉ được đứng cuối")
            placed = list(self.place(child, node, box))
            placed[axis], placed[axis + 2] = at, add(at, length) if isinstance(length, int) else limit
            shown = self.optional(child)
            operations = self.body(child, tuple(placed), depth + 1, True)
            advance = {"nested": ("nested", depth + 1, child.get("layout", {}).get("gap", 0),
                                  child.get("layout", {}).get("pad", [0] * 4)[axis + 2])}.get(length, length)
            if length == "array":
                advance = ("array", operations[-1][1], operations[-1][6], child["layout"]["gap"])
            items.append((shown, operations, advance))
        return ("flow", depth, layout["column"], add(box[axis], layout["pad"][axis]), layout["gap"], tuple(items))

    def array(self, node, box):
        """*name: Auto Layout of instances of one component; the struct gets an array and a count."""
        name, layout, children = node["name"].lstrip("?*"), node.get("layout"), node["children"]
        kinds = {c.get("component") for c in children}
        if not layout or len(kinds) != 1 or not all("props" in c for c in children):
            self.error(node, "*tên phải là Auto Layout chứa instance của cùng một component")
            return ()
        axis = 1 if layout["column"] else 0
        length = children[0]["box"][axis + 2]
        counts = (0, len(children)) if self.landscape else (len(children), 0)
        self.add_field(node, Field(name, "array", children[0]["component"], counts))
        self.sample[name] = [c["props"] for c in children]
        first = self.place(children[0], node, box)
        return (("array", name, children[0]["component"], layout["column"], first, length, length + layout["gap"]),)

    # ---- Components and views ----

    landscape = False

    def component(self, shape):
        self.owner, self.is_view, self.fields = f"component {shape['name']}", False, []
        name = shape["name"]
        if not IDENT.fullmatch(name):
            self.errors.append(f"component '{name}': tên phải là chữ thường, số, '_'")
        axes = {}
        for prop, spec in shape["props"].items():
            if not IDENT.fullmatch(prop):
                self.errors.append(f"component {name}: tên thuộc tính '{prop}' không hợp lệ")
            if spec["kind"] == "variant":
                axes[prop] = spec["options"]
                if prop != "orientation":
                    number = all(o.isdigit() for o in spec["options"])
                    self.fields.append(Field(prop, "number" if number else "enum", tuple(spec["options"])))
            else:
                self.fields.append(Field(prop, spec["kind"]))
        out = Component(name, self.fields, axes, native=shape.get("native", False))
        used = set()
        for variant in shape.get("variants", []):
            node = variant["node"]
            self.landscape = variant["values"].get("orientation") == "landscape"
            self.sample = {}
            operations = self.frame(node, (("x0", 0), ("y0", 0), ("x1", 0), ("y1", 0)), 0, False)
            used |= self.sample.keys() | self.visible_refs(node)
            out.variants.append((variant["values"], operations, node["box"][3]))
        for prop, spec in shape["props"].items():
            if spec["kind"] != "variant" and prop not in used:
                self.errors.append(f"component {name}: thuộc tính '{prop}' không gắn vào layer nào")
        return out

    def visible_refs(self, node):
        own = {node["refs"]["visible"]} if "visible" in node.get("refs", {}) else set()
        return own.union(*(self.visible_refs(c) for c in node.get("children", [])))

    def view(self, name):
        self.owner, self.is_view, self.fields = f"bố cục {name}", True, []
        self.sizes = {}
        out = View(name, self.fields, {}, {}, {}, self.sizes)
        seen = {}
        for layout in sorted((x for x in self.snapshot["layouts"] if x["view"] == name), key=lambda x: x["landscape"]):
            self.landscape, self.sample = layout["landscape"], {}
            root = layout["node"]
            size = [416, 240] if self.landscape else [240, 416]
            if root["box"][2:] != size:
                self.error(root, f"khung phải cỡ {size[0]} x {size[1]}")
            content = next((c for c in root["children"] if c["name"] == "content"), root)
            box = (("x0", 0), ("y0", 0), ("x1", 0), ("y1", 0))
            out.operations[self.landscape] = self.frame(content, box, 0, False)
            out.samples[self.landscape], out.ids[self.landscape] = self.sample, layout["id"]
            seen[self.landscape] = set(self.sample)
        if len(seen) != 2:
            self.errors.append(f"bố cục {name}: cần đủ hai khung {name}_portrait và {name}_landscape")
        else:
            for missing in sorted(seen[False] ^ seen[True]):
                side = "ngang" if missing in seen[False] else "dọc"
                self.warnings.append(f"bố cục {name}: khung {side} không vẽ field '{missing}'")
        return out


def compile_snapshot(snapshot, view_names):
    """(components, views, errors, warnings). Components come out after the ones they use."""
    compiler = Compiler(snapshot)
    order, done = [], set()

    def visit(name):
        if name in done or name not in compiler.shapes:
            return
        done.add(name)
        for variant in compiler.shapes[name].get("variants", []):
            for used in instances(variant["node"]):
                visit(used)
        order.append(name)

    for name in compiler.shapes:
        visit(name)
    components = {name: compiler.component(compiler.shapes[name]) for name in order}
    drawn = {layout["view"] for layout in snapshot["layouts"]}
    for name in sorted(drawn ^ set(view_names)):
        compiler.errors.append(f"view '{name}' phải có cả trong manifest.json lẫn page Bố cục")
    views = {name: compiler.view(name) for name in view_names if name in drawn}
    return components, views, compiler.errors, compiler.warnings


def instances(node):
    if "props" in node:
        yield node["component"]
    for child in node.get("children", []):
        yield from instances(child)
