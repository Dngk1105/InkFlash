# Design: docs/design/figma-to-code.md
"""python -m unittest discover -s tools/figma2ink_lib -t tools"""
import copy
import os
import tempfile
import unittest

from figma2ink_lib import emit, ir, png, pull

BLACK = [{"type": "SOLID", "color": {"r": 0, "g": 0, "b": 0, "a": 1}}]


def text(name="label", box=(0, 0, 100, 27), **extra):
    return {"name": name, "type": "text", "box": list(box), "pin": ["start", "start"], "text": "abc", "font": ["Ink Sans 16", 16, 27],
            "align": "start", "color": 0, **extra}


def rect(box, **extra):
    return {"name": "rule", "type": "rect", "box": list(box), "pin": ["start", "start"], "fill": 0, **extra}


def frame(children, box=(0, 0, 208, 48), **extra):
    return {"name": "x", "type": "frame", "box": list(box), "pin": ["start", "start"], "children": children, **extra}


def column(children, box=(0, 0, 208, 200), gap=0, hug=(False, False), **extra):
    for child in children:
        child.pop("pin", None)
        child["fill_parent"] = [True, False]
    return frame(children, box, layout={"column": True, "gap": gap, "pad": [0, 0, 0, 0], "hug": list(hug)}, **extra)


def snapshot(variants, props):
    return {"icons": {}, "gestures": {}, "layouts": [],
            "components": [{"name": "row", "id": "1:1", "props": props, "variants": variants}]}


def compile_row(variants, props):
    components, _, errors, _ = ir.compile_snapshot(snapshot(variants, props), [])
    return components["row"], errors


def source(variants, props):
    snap = snapshot(variants, props)
    components, _, errors, _ = ir.compile_snapshot(snap, [])
    assert not errors, errors
    return "\n".join(emit.kit_source(snap, components))


STATE = {"label": {"kind": "text"}, "state": {"kind": "variant", "options": ["idle", "focus", "edit"]}}


class Geometry(unittest.TestCase):
    def test_constraints_become_edges_of_the_rect(self):
        node = frame([rect((0, 0, 10, 4)), rect((198, 0, 10, 4), pin=["end", "start"]), rect((8, 40, 192, 1), pin=["stretch", "end"])])
        component, errors = compile_row([{"values": {}, "node": node}], {})
        boxes = [operation[1] for operation in component.variants[0][1]]
        self.assertEqual(errors, [])
        self.assertEqual(boxes[0], (("x0", 0), ("y0", 0), ("x0", 10), ("y0", 4)))
        self.assertEqual(boxes[1], (("x1", -10), ("y0", 0), ("x1", 0), ("y0", 4)))
        self.assertEqual(boxes[2], (("x0", 8), ("y1", -8), ("x1", -8), ("y1", -7)))

    def test_text_after_a_hugging_text_is_measured(self):
        first = text(auto="height", lines=2, refs={"characters": "label"})
        code = source([{"values": {}, "node": column([first, rect((0, 35, 208, 1))], gap=8)}], {"label": {"kind": "text"}})
        self.assertRegex(code, r"at0 \+= ink_ui_text_draw\(.*props->label.*\)\.height \+ 8;")
        self.assertIn("ink_kit_rect(x0, at0, x1, at0 + 1)", code)

    def test_fixed_layout_needs_no_measuring(self):
        code = source([{"values": {}, "node": column([rect((0, 0, 208, 1)), rect((0, 9, 208, 1))], gap=8)}], {})
        self.assertNotIn("at0", code)
        self.assertIn("y0 + 9", code)


class Variants(unittest.TestCase):
    def test_shared_drawing_is_emitted_once(self):
        label = text(refs={"characters": "label"})
        focus = rect((0, 38, 208, 3))
        variants = [{"values": {"state": s}, "node": frame([copy.deepcopy(label)] + ([focus] if s != "idle" else []))} for s in STATE["state"]["options"]]
        code = source(variants, STATE)
        self.assertEqual(code.count("props->label"), 1)
        self.assertIn("if (props->state != INK_KIT_ROW_STATE_IDLE) {", code)

    def test_numeric_axis_uses_a_range(self):
        axes = {"level": ["0", "1", "2", "3"]}
        values = [{"level": v} for v in axes["level"]]
        self.assertEqual(emit.condition("battery", axes, values, {1, 2, 3}), "props->level >= 1")
        self.assertEqual(emit.condition("battery", axes, values, {2}), "props->level == 2")
        self.assertIsNone(emit.condition("battery", axes, values, {0, 1, 2, 3}))

    def test_two_axes(self):
        axes = {"orientation": ["portrait", "landscape"], "left": ["none", "hint"]}
        values = [{"orientation": o, "left": left} for o in axes["orientation"] for left in axes["left"]]
        self.assertEqual(emit.condition("bar", axes, values, {3}), "landscape && props->left == INK_KIT_BAR_LEFT_HINT")
        self.assertEqual(emit.condition("bar", axes, values, {0, 3}),
                         "(!landscape && props->left == INK_KIT_BAR_LEFT_NONE) || (landscape && props->left == INK_KIT_BAR_LEFT_HINT)")

    def test_drawing_order_is_kept(self):
        merged = emit.merge_variants([("a", "c"), ("a", "b", "c")])
        self.assertEqual([operation for _, operation in merged], ["a", "b", "c"])


class Lint(unittest.TestCase):
    def errors_of(self, node, props=None):
        return "\n".join(compile_row([{"values": {}, "node": node}], props or {})[1])

    def test_unknown_font(self):
        self.assertIn("không có trong ink_ui", self.errors_of(frame([text(font=["Inter", 16, 20])])))

    def test_changed_line_height(self):
        self.assertIn("line height", self.errors_of(frame([text(font=["Ink Sans 16", 16, 30])])))

    def test_text_box_too_low(self):
        self.assertIn("không đủ một dòng", self.errors_of(frame([text(box=(0, 0, 100, 20))])))

    def test_property_without_layer(self):
        self.assertIn("không gắn vào layer nào", self.errors_of(frame([]), {"label": {"kind": "text"}}))

    def test_bad_name(self):
        self.assertIn("không hợp lệ", "\n".join(compile_row([{"values": {}, "node": frame([])}], {"Nhãn": {"kind": "text"}})[1]))

    def test_missing_landscape_layout(self):
        snap = {**snapshot([], {}), "components": [], "layouts": [
            {"view": "kit_list", "landscape": False, "id": "1:2", "node": frame([], (0, 0, 240, 416))}]}
        self.assertIn("cần đủ hai khung", "\n".join(ir.compile_snapshot(snap, ["kit_list"])[2]))

    def simplify(self, node):
        simplifier = pull.Simplifier(pull.Names())
        simplifier.node({"id": "1:1", "name": "n", "absoluteBoundingBox": {"x": 0, "y": 0, "width": 10, "height": 10}, **node}, (0, 0), False)
        return "\n".join(simplifier.errors)

    def test_fractional_position(self):
        box = {"x": 0.5, "y": 0, "width": 10, "height": 10}
        self.assertIn("không nguyên", self.simplify({"type": "RECTANGLE", "fills": BLACK, "absoluteBoundingBox": box}))

    def test_gray_fill(self):
        gray = [{"type": "SOLID", "color": {"r": 0.5, "g": 0.5, "b": 0.5, "a": 1}}]
        self.assertIn("đen hoặc trắng", self.simplify({"type": "RECTANGLE", "fills": gray}))

    def test_scale_constraint(self):
        self.assertIn("constraints", self.simplify({"type": "RECTANGLE", "fills": BLACK, "constraints": {"horizontal": "SCALE", "vertical": "TOP"}}))

    def test_unsupported_layer(self):
        self.assertIn("chưa hỗ trợ", self.simplify({"type": "LINE"}))


class States(unittest.TestCase):
    def test_values_are_checked(self):
        component, _ = compile_row([{"values": {"state": s}, "node": frame([text(refs={"characters": "label"})])} for s in STATE["state"]["options"]], STATE)
        known = {"row": component}
        self.assertEqual(emit.c_struct(known, "row", component.fields, {"state": "focus", "label": 'a"b'}),
                         '{.label = "a\\"b", .state = INK_KIT_ROW_STATE_FOCUS}')
        for data in ({"state": "gone"}, {"nhan": "x"}):
            with self.assertRaises(ValueError):
                emit.c_struct(known, "row", component.fields, data)


class Files(unittest.TestCase):
    def test_png_round_trip_and_difference(self):
        rows = [bytes([0xFF, 0x80]), bytes([0x0F, 0x00])]
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "a.png")
            png.write(path, 9, rows)
            with open(path, "rb") as f:
                self.assertEqual(png.read(f.read()), (9, rows))
        self.assertEqual(png.difference(rows, [rows[0], bytes([0x0E, 0x00])])[0], 1)
        self.assertEqual(png.ink_change(rows, [bytes([0x7F, 0x80]), bytes([0x1F, 0x00])]), (1, 1))

    def test_hand_edit_is_found(self):
        body = "int a;\n"
        first = f"/* Generated from Figma: x; hash: {emit.file_hash(body)} */\n"
        self.assertIsNone(emit.check_generated("a.gen.c", first + body))
        self.assertIn("sửa tay", emit.check_generated("a.gen.c", first + body + " "))


if __name__ == "__main__":
    unittest.main()
