# Design: docs/design/figma-to-code.md
"""Draw operations → C23 source: ink_kit.gen.c/.h for the components, one <view>_view.gen.c/.h per layout."""
import hashlib
import json
import os
import re
import subprocess

DESIGN_LINE = "/* Design: docs/design/figma-to-code.md */"
SOURCE = "design/figma/snapshot.json"
HASH_RE = re.compile(r"^/\* Generated from Figma: .*; hash: (sha256:[0-9a-f]{16}|none) \*/$")
KIT = "ink_kit"


# ---- Names and literals ----


def c_string(text):
    out = []
    for ch in text:
        if ch in '"\\':
            out.append("\\" + ch)
        elif ch == "\n":
            out.append("\\n")
        elif ord(ch) < 0x20:
            out.append(f"\\{ord(ch):03o}")
        else:
            out.append(ch)
    return '"' + "".join(out) + '"'


def type_name(component):
    return f"{KIT}_{component}_t"


def enum_value(component, prop, option):
    return f"{KIT}_{component}_{prop}_{option}".upper()


def gesture_value(name):
    return f"{KIT}_GESTURE_{name}".upper()


def view_symbol(view, in_kit):
    """C name of a view; views stored in ink_kit take its prefix (kit_list → ink_kit_list_view)."""
    return ("ink_" if in_kit else "") + view + "_view"


def c_value(components, owner, field, value):
    """C initializer of one struct field from its JSON value. Raises KeyError or ValueError on a value that does not fit."""
    if field.kind == "text":
        return c_string(value)
    if field.kind == "bool":
        return "true" if value else "false"
    if field.kind == "number":
        return str(int(value))
    if field.kind == "enum":
        if value not in field.type:
            raise ValueError(f"'{value}' không thuộc {', '.join(field.type)}")
        return enum_value(owner, field.name, value)
    if field.kind == "gesture":
        return gesture_value(value)
    if field.kind == "icon":
        return f"&{KIT}_icon_{value}" if value else "nullptr"
    if field.kind == "struct":
        return c_struct(components, field.type, components[field.type].fields, value)
    raise ValueError(f"kiểu {field.kind} không ghi được")


def c_struct(components, owner, fields, data):
    """Designated initializer in declaration order; keys missing from `data` stay zero."""
    known = {f.name for f in fields} | {"orientation"}
    if unknown := set(data) - known:
        raise ValueError(f"không có field {', '.join(sorted(unknown))}")
    parts = []
    for f in fields:
        if f.name not in data:
            continue
        if f.kind == "array":
            items = [c_struct(components, f.type, components[f.type].fields, item) for item in data[f.name]]
            if len(items) > max(f.counts):
                raise ValueError(f"'{f.name}' có {len(items)} phần tử, tối đa {max(f.counts)}")
            parts += [f".{f.name} = {{{', '.join(items)}}}"] if items else []
            parts.append(f".{f.name}_count = {len(items)}")
        else:
            parts.append(f".{f.name} = {c_value(components, owner, f, data[f.name])}")
    return "{" + ", ".join(parts) + "}"


# ---- Variants → conditions ----


def merge_variants(lists):
    """[(set of variant indices, operation)] keeping the drawing order of every variant."""
    merged = []
    for index, operations in enumerate(lists):
        position = 0
        for operation in operations:
            found = next((i for i in range(position, len(merged)) if merged[i][1] == operation and index not in merged[i][0]), None)
            if found is None:
                merged.insert(position, ({index}, operation))
                found = position
            else:
                merged[found][0].add(index)
            position = found + 1
    return merged


def axis_term(component, axis, options, chosen):
    """C condition for 'axis is one of chosen'."""
    if axis == "orientation":
        return "landscape" if chosen == {"landscape"} else "!landscape"
    name = f"props->{axis}"
    if all(o.isdigit() for o in options):
        numbers = sorted(int(o) for o in chosen)
        if len(numbers) > 1 and numbers == list(range(numbers[0], int(max(options, key=int)) + 1)):
            return f"{name} >= {numbers[0]}"
        terms = [f"{name} == {n}" for n in numbers]
    else:
        left = [o for o in options if o not in chosen]
        if len(left) == 1 and len(chosen) > 1:
            return f"{name} != {enum_value(component, axis, left[0])}"
        terms = [f"{name} == {enum_value(component, axis, o)}" for o in options if o in chosen]
    return terms[0] if len(terms) == 1 else f"({' || '.join(terms)})"


def condition(component, axes, variants, chosen):
    """C condition selecting the variants in `chosen`; None when all are."""
    if len(chosen) == len(variants):
        return None
    picked = [variants[i] for i in chosen]
    sets = {axis: {v[axis] for v in picked} for axis in axes}
    if sum(all(v[a] in sets[a] for a in axes) for v in variants) == len(chosen):
        terms = [axis_term(component, a, axes[a], sets[a]) for a in axes if len(sets[a]) < len({v[a] for v in variants})]
        return terms[0].removeprefix("(").removesuffix(")") if len(terms) == 1 else " && ".join(terms)
    # Not a plain combination: split on the first axis that has more than one value.
    axis = next(a for a in axes if len(sets[a]) > 1)
    parts = [condition(component, axes, variants, {i for i in chosen if variants[i][axis] == value})
             for value in axes[axis] if value in sets[axis]]
    return " || ".join(f"({p})" if "&&" in p else p for p in parts)


# ---- Operations → C ----


class Body:
    """C statements of one function. `data` is the C prefix of a struct field: "props->" or "data->"."""

    def __init__(self, components, styles, data, macro=None):
        self.components = components
        self.styles = styles
        self.data = data
        self.macro = macro
        self.needs_end = False  # the enclosing Auto Layout continues after the nested one being written

    @staticmethod
    def edge(edge):
        base, offset = edge
        return base if not offset else f"{base} {'+' if offset > 0 else '-'} {abs(offset)}"

    def box(self, box):
        return f"{KIT}_rect({', '.join(self.edge(e) for e in box)})"

    @staticmethod
    def paint(level):
        return "INK_UI_PAINT_WHITE" if level else "INK_UI_PAINT_BLACK"

    def style(self, key):
        font, align, lines = key
        name = "s_" + "_".join([font, align] + ([f"l{lines}"] if lines else []))
        self.styles[name] = key
        return name

    def statements(self, operations):
        lines = []
        for operation in operations:
            lines += getattr(self, "do_" + operation[0])(*operation[1:])
        return lines

    def do_fill(self, box, radius, level):
        return [f"ink_ui_fill(canvas, {self.box(box)}, {radius}, {self.paint(level)});"]

    def do_stroke(self, box, width, radius, level):
        return [f"ink_ui_stroke(canvas, {self.box(box)}, {width}, {radius}, {self.paint(level)});"]

    def text_value(self, source):
        return self.data + source[1] if source[0] == "field" else c_string(source[1])

    def do_text(self, box, style, source, level, drop):
        text, name = self.text_value(source), self.style(style)
        line = f"ink_ui_text_draw(canvas, {self.box(box)}, {text}, &{name}, {self.paint(level)});"
        if not drop:
            return [line]
        left, top, right, bottom = (self.edge(e) for e in box)
        return ["/* Left out as a whole when it does not fit. */",
                f"if (ink_ui_text_measure(canvas, {text}, {right} - ({left}), &{name}).height <= {bottom} - ({top})) {{", line, "}"]

    def do_icon(self, left, top, source):
        icon = self.data + source[1] if source[0] == "field" else f"&{KIT}_icon_{source[1]}"
        return [f"ink_ui_bitmap(canvas, {self.edge(left)}, {self.edge(top)}, {icon}, INK_UI_PAINT_BLACK);"]

    def do_gesture(self, left, top, size, source):
        value = self.data + source[1] if source[0] == "field" else gesture_value(source[1])
        return [f"{KIT}_gesture_draw(canvas, {self.edge(left)}, {self.edge(top)}, {size}, {value});"]

    def props(self, component, source):
        if source[0] == "field":
            return f"&{self.data}{source[1]}"
        fields = self.components[component].fields
        return f"&(const {type_name(component)}){c_struct(self.components, component, fields, json.loads(source[1]))}"

    def do_call(self, component, box, source):
        return [f"{KIT}_{component}(canvas, {self.box(box)}, {self.props(component, source)});"]

    def do_if(self, name, operations):
        return [f"if ({self.data}{name}) {{"] + self.statements(operations) + ["}"]

    def do_array(self, name, component, column, first, length, pitch):
        edges = [self.edge(e) for e in first]
        low, high = (1, 3) if column else (0, 2)
        edges[low] = f"{edges[low]} + i * {pitch}"
        edges[high] = f"{edges[low]} + {length}"
        return [f"for (int i = 0; i < {self.data}{name}_count && i < {self.macro}_{name.upper()}_MAX; i++) {{",
                f"{KIT}_{component}(canvas, {KIT}_rect({', '.join(edges)}), &{self.data}{name}[i]);", "}"]

    def do_flow(self, depth, column, start, gap, items):
        size, needs_end = "height" if column else "width", self.needs_end
        lines = ["{", f"int at{depth} = {self.edge(start)};"]
        for index, (shown, operations, advance) in enumerate(items):
            is_last = index == len(items) - 1 and not needs_end
            self.needs_end = not is_last and advance not in ("unknown", "fill")
            body = self.statements(operations)
            body = self.advance(body, operations, f"at{depth}", advance, gap, size, is_last)
            lines += [f"if ({self.data}{shown}) {{"] + body + ["}"] if shown else body
        return lines + ["}"]

    def advance(self, body, operations, at, advance, gap, size, is_last):
        """Statements of one Auto Layout item followed by the move to the next position."""
        plus = f" + {gap}" if gap > 0 else f" - {-gap}" if gap else ""
        if is_last or advance in ("unknown", "fill"):
            return body
        if advance == "result":
            if operations[-1][0] == "text" and operations[-1][5]:
                return body  # a text that may be left out only comes last
            return body[:-1] + [f"{at} += {body[-1][:-1]}.{size}{plus};"]
        if isinstance(advance, int):
            return body + [f"{at} += {advance + gap};"]
        if advance[0] == "array":
            _, name, pitch, inner = advance
            count = f"{self.data}{name}_count"
            return body + ([f"{at} += {count} * {pitch};"] if gap == inner else
                           [f"{at} += {count} > 0 ? {count} * {pitch} + {gap - inner} : 0;"])
        _, inner_depth, inner_gap, pad = advance
        return body[:-1] + [f"{at} = at{inner_depth} + {gap + pad - inner_gap};"] + body[-1:]


def with_locals(lines):
    """Prepend the edge variables the statements use."""
    text = "\n".join(lines)
    uses = lambda name: re.search(rf"\b{name}\b", text)  # noqa: E731
    head = []
    if uses("landscape") or uses("cx1") or uses("cy1"):
        head.append("const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);")
        for name, value in (("landscape", "bounds.width > bounds.height"), ("cx1", "bounds.width"), ("cy1", "bounds.height")):
            if uses(name):
                head.append(f"const {'bool' if name == 'landscape' else 'int'} {name} = {value};")
    for name, value in (("x0", "rect.x"), ("y0", "rect.y"), ("x1", "rect.x + rect.width"), ("y1", "rect.y + rect.height")):
        if uses(name):
            head.append(f"const int {name} = {value};")
    return head + lines


# ---- Files ----


def style_lines(styles):
    return [f"static const ink_ui_text_style_t {name} = {{.font = &ink_ui_font_{font}, .align = INK_UI_ALIGN_{align.upper()}, "
            f".max_lines = {lines}}};" for name, (font, align, lines) in sorted(styles.items())]


C_TYPES = {"text": "const char *", "bool": "bool ", "gesture": f"{KIT}_gesture_t ", "icon": "const ink_ui_bitmap_t *",
           "number": "uint8_t "}


def struct_lines(owner, fields, macro=None):
    lines = []
    for f in fields:
        if f.kind == "enum":
            lines.append(f"{KIT}_{owner}_{f.name}_t {f.name};")
        elif f.kind == "struct":
            lines.append(f"{type_name(f.type)} {f.name};")
        elif f.kind == "array":
            lines.append(f"{type_name(f.type)} {f.name}[{macro}_{f.name.upper()}_MAX];")
            lines.append(f"uint8_t {f.name}_count;")
        else:
            lines.append(f"{C_TYPES[f.kind]}{f.name};")
    return lines


def bitmap_lines(name, rows, prefix=""):
    data = []
    for row in rows:
        bits = row.replace("#", "1").replace(".", "0").ljust((len(row) + 7) // 8 * 8, "0")
        data += [f"0x{int(bits[i:i + 8], 2):02X}" for i in range(0, len(bits), 8)]
    return [f"static const uint8_t s_{name}_data[{len(data)}] = {{{', '.join(data)}}};",
            f"{prefix}{{.width = {len(rows[0])}, .height = {len(rows)}, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = s_{name}_data}}"]


def guard(lines):
    return ["#ifdef __cplusplus", 'extern "C" {', "#endif", ""] + lines + ["", "#ifdef __cplusplus", "}", "#endif"]


def kit_header(snapshot, components):
    lines = [DESIGN_LINE, "#pragma once", "", f"/* Components of the Figma page Kit. Do not edit: edit Figma, then run tools/figma2ink.py sync. */",
             '#include "ink_ui.h"', "#include <stdint.h>", ""]
    body = ["/* ---- Icons ---- */", ""]
    body += [f"extern const ink_ui_bitmap_t {KIT}_icon_{name};" for name in sorted(snapshot["icons"])]
    body += ["", "/* ---- Gestures ---- */", "", "/** Set of gestures: one bit each, drawn on top of each other. */",
             f"typedef uint32_t {KIT}_gesture_t;", "", "enum : uint16_t {", f"    {KIT.upper()}_GESTURE_NONE = 0,"]
    body += [f"    {gesture_value(name)} = 1U << {i}," for i, name in enumerate(snapshot["gestures"])]
    body += ["};", "", f"#define {KIT.upper()}_GESTURE_COUNT {len(snapshot['gestures'])}", "",
             "/** Glyph by bit number, then by orientation (1 = landscape), then by size (0 = 15 px, 1 = 20 px). */",
             f"extern const ink_ui_bitmap_t {KIT}_gesture_bitmaps[{KIT.upper()}_GESTURE_COUNT][2][2];", "",
             "/* ---- Components ---- */",
             "/* Every function draws into `rect`, does not clear the background unless the component has a fill, and returns the",
             " * width of `rect` and the height of the drawn variant. Main task only. */", ""]
    for c in components.values():
        for f in c.fields:
            if f.kind == "enum":
                body += ["typedef enum : uint8_t {"] + [f"    {enum_value(c.name, f.name, o)}," for o in f.type]
                body += [f"}} {KIT}_{c.name}_{f.name}_t;", ""]
        body += ["typedef struct {"] + struct_lines(c.name, c.fields) + [f"}} {type_name(c.name)};", "",
                 f"ink_ui_size_t {KIT}_{c.name}(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const {type_name(c.name)} *props);", ""]
    return lines + guard(body)


def kit_source(snapshot, components):
    styles, functions = {}, []
    for c in components.values():
        if c.native:
            continue
        values = [v[0] for v in c.variants]
        axes = {a: o for a, o in c.axes.items()}
        body, last = [], None
        writer = Body(components, styles, "props->")
        for chosen, operation in merge_variants([v[1] for v in c.variants]):
            test = condition(c.name, axes, values, chosen)
            if test != last and last is not None:
                body.append("}")
            if test != last and test is not None:
                body.append(f"if ({test}) {{")
            body += writer.statements([operation])
            last = test
        body += ["}"] if last is not None else []
        body += height_lines(c, axes, values)
        if not any("props" in line for line in body):
            body.insert(0, "(void)props;")
        functions += [f"ink_ui_size_t {KIT}_{c.name}(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const {type_name(c.name)} *props) {{"]
        functions += with_locals(body) + ["}", ""]
    lines = [DESIGN_LINE, f'#include "{KIT}.h"', "", "/* ---- Icons and glyphs ---- */", ""]
    for name, rows in sorted(snapshot["icons"].items()):
        lines += [line + (";" if i else "") for i, line in
                  enumerate(bitmap_lines("icon_" + name, rows, f"const ink_ui_bitmap_t {KIT}_icon_{name} = "))]
    table = []
    for name, shapes in snapshot["gestures"].items():
        cells = []
        for side in ("portrait", "landscape"):
            pair = [bitmap_lines(f"{name}_{side}_{size}", shapes[f"{side}_{size}"]) for size in (15, 20)]
            lines += [p[0] for p in pair]
            cells.append("{" + ", ".join(p[1] for p in pair) + "}")
        table.append("{" + ", ".join(cells) + "}, /* " + name + " */")
    lines += ["", f"const ink_ui_bitmap_t {KIT}_gesture_bitmaps[{KIT.upper()}_GESTURE_COUNT][2][2] = {{"] + table + ["};", "",
              "/* ---- Components ---- */", ""]
    return lines + style_lines(styles) + [""] + functions


def height_lines(component, axes, values):
    heights = {}
    for index, variant in enumerate(component.variants):
        heights.setdefault(variant[2], set()).add(index)
    result = "return (ink_ui_size_t){.width = rect.width, .height = %s};"
    if len(heights) == 1:
        return [result % next(iter(heights))]
    lines = []
    ordered = sorted(heights.items(), key=lambda item: len(item[1]))
    for height, chosen in ordered[:-1]:
        lines.append(f"if ({condition(component.name, axes, values, chosen)}) {{ {result % height} }}")
    return lines + [result % ordered[-1][0]]


def view_header(view, symbol):
    macro = symbol.upper()
    lines = [DESIGN_LINE, "#pragma once", "", f"/* Layout {view.name}. Do not edit: edit Figma, then run tools/figma2ink.py sync. */",
             f'#include "{KIT}.h"', "#include <stdint.h>", ""]
    for f in view.fields:
        if f.kind == "array":
            name = f"{macro}_{f.name.upper()}"
            lines += [f"#define {name}_PORTRAIT {f.counts[0]} /**< items drawn in the portrait layout */",
                      f"#define {name}_LANDSCAPE {f.counts[1]} /**< items drawn in the landscape layout */",
                      f"#define {name}_MAX {max(f.counts)}"]
    for name, sizes in view.sizes.items():
        for landscape, size in sizes.items():
            prefix = f"{macro}_{name.upper()}_{'LANDSCAPE' if landscape else 'PORTRAIT'}"
            lines += [f"#define {prefix}_WIDTH {size[0]} /**< px */", f"#define {prefix}_HEIGHT {size[1]} /**< px */"]
    body = ["/** Dynamic content of the screen. */", "typedef struct {"] + struct_lines(None, view.fields, macro)
    body += [f"}} {symbol}_data_t;", "",
             "/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */",
             f"void {symbol}_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const {symbol}_data_t *data);"]
    return lines + [""] + guard(body)


def view_source(components, view, symbol, include):
    styles, functions = {}, []
    writer = Body(components, styles, "data->", symbol.upper())
    arguments = f"(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const {symbol}_data_t *data)"
    for landscape, side in ((False, "portrait"), (True, "landscape")):
        body = with_locals(writer.statements(view.operations[landscape]))
        if not any("data->" in line for line in body):
            body.insert(0, "(void)data;")
        functions += [f"static void draw_{side}{arguments} {{"] + body + ["}", ""]
    functions += [f"void {symbol}_draw{arguments} {{", "const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);",
                  "if (bounds.width > bounds.height) {", "draw_landscape(canvas, rect, data);", "} else {",
                  "draw_portrait(canvas, rect, data);", "}", "}"]
    return [DESIGN_LINE, f'#include "{include}"', ""] + style_lines(styles) + [""] + functions


def viewer_files(components, views, manifest, states):
    """Table with every state of the views in ink_kit, for the app that flips through them on the panel."""
    kit_views = {name: view_symbol(name, True) for name, folder in manifest["views"].items() if folder == manifest["kit"]}
    header = [DESIGN_LINE, "#pragma once", "", "/* States of the ink_kit views (design/figma/states). Do not edit: run tools/figma2ink.py build. */",
              f'#include "{KIT}.h"', "#include <stdint.h>", ""]
    header += guard(["typedef struct {", "const char *name;", "bool landscape;",
                     "void (*draw)(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const void *data);", "const void *data;",
                     "} foundations_state_t;", "", "extern const foundations_state_t foundations_states[];",
                     "extern const uint8_t foundations_states_count;"])
    source = [DESIGN_LINE, '#include "foundations_states.gen.h"', ""] + [f'#include "{symbol}.gen.h"' for symbol in kit_views.values()]
    for symbol in kit_views.values():
        source += ["", f"static void draw_{symbol}(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const void *data) {{",
                   f"{symbol}_draw(canvas, rect, data);", "}"]
    table = []
    for i, state in enumerate(s for s in states if s["view"] in kit_views):
        symbol = kit_views[state["view"]]
        source += ["", f"static const {symbol}_data_t s_data_{i} = {c_struct(components, None, views[state['view']].fields, state['data'])};"]
        table.append(f"{{.name = {c_string(state['name'])}, .landscape = {str(state['landscape']).lower()}, .draw = draw_{symbol}, .data = &s_data_{i}}},")
    source += ["", "const foundations_state_t foundations_states[] = {"] + table
    source += ["};", "const uint8_t foundations_states_count = sizeof(foundations_states) / sizeof(foundations_states[0]);"]
    return {f"{manifest['viewer']}/foundations_states.gen.h": header, f"{manifest['viewer']}/foundations_states.gen.c": source}


def generate(snapshot, components, views, manifest, states):
    """{path relative to the repo: C text without the hash line}."""
    kit = manifest["kit"]
    files = {f"{kit}/include/{KIT}.gen.h": kit_header(snapshot, components), f"{kit}/{KIT}.gen.c": kit_source(snapshot, components)}
    for name, view in views.items():
        folder = manifest["views"][name]
        symbol = view_symbol(name, folder == kit)
        header = f"{folder}/include/{symbol}.gen.h" if folder == kit else f"{folder}/{symbol}.gen.h"
        files[header] = view_header(view, symbol)
        files[f"{folder}/{symbol}.gen.c"] = view_source(components, view, symbol, f"{symbol}.gen.h")
    files |= viewer_files(components, views, manifest, states)
    return {path: "\n".join(lines) + "\n" for path, lines in files.items()}


# ---- Hash line ----


def file_hash(body):
    """Hash of a generated file from line 2 on: sha256, first 16 hex digits."""
    return "sha256:" + hashlib.sha256(body.encode("utf-8")).hexdigest()[:16]


def check_generated(_path, text):
    """Error message when a .gen.c/.gen.h was edited by hand (hash mismatch), else None. tools/check.py calls this."""
    first, _, body = text.partition("\n")
    m = HASH_RE.match(first)
    if not m:
        return "dòng 1 phải là '/* Generated from Figma: ...; hash: sha256:<16 hex> */'"
    if m[1] != "none" and file_hash(body) != m[1]:
        return "file sinh từ Figma đã bị sửa tay (hash lệch); sửa Figma rồi chạy lại tools/figma2ink.py sync"
    return None


def write_files(files, root, repo, clang_format):
    """Write under `root`, format in one clang-format call, then put the hash of everything after line 1 into line 1."""
    paths = [os.path.join(root, *path.split("/")) for path in files]
    for path, text in zip(paths, files.values()):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write("/* HASH */\n" + text)
    result = subprocess.run([clang_format, "-i", f"--style=file:{os.path.join(repo, '.clang-format')}", *paths],
                            capture_output=True, text=True, encoding="utf-8")
    if result.returncode != 0:
        raise RuntimeError(f"clang-format lỗi: {result.stderr}")
    for path in paths:
        with open(path, encoding="utf-8") as f:
            body = f.read().split("\n", 1)[1]
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(f"/* Generated from Figma: {SOURCE}; hash: {file_hash(body)} */\n{body}")
