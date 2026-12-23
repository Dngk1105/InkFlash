# Design: docs/design/figma-to-code.md
"""Draw every state with the real ink_ui and ink_kit, compare with design/figma/golden, and write a gallery page."""
import base64
import glob
import html
import json
import os
import subprocess

from . import emit, png

PANEL = (240, 416)  # portrait width, height, px
BAR = 33  # system bar, px
NINJA_FALLBACK = [r"C:\Espressif\tools\ninja\1.12.1", r"C:\msys64\mingw64\bin"]

MAIN = r"""
#define PANEL_WIDTH  240
#define PANEL_HEIGHT 416
#define FRAME_BYTES  (PANEL_WIDTH / 8 * PANEL_HEIGHT)

/* Writes every state to argv[1], one after the other: rows as seen on screen, 1 bit per pixel, 1 = white. */
int main(int argc, char **argv) {
    FILE *file = argc == 2 ? fopen(argv[1], "wb") : NULL;
    if (file == NULL) { return 2; }
    const ink_display_frame_info_t info = {.width = PANEL_WIDTH, .height = PANEL_HEIGHT, .format = INK_DISPLAY_PIXEL_FORMAT_K1};
    static uint8_t         frame[FRAME_BYTES], image[FRAME_BYTES];
    static ink_ui_canvas_t canvas;
    for (size_t i = 0; i < sizeof(s_states) / sizeof(s_states[0]); i++) {
        const state_t *state = &s_states[i];
        if (ink_ui_canvas_init(&canvas, &info, state->landscape ? INK_UI_ROTATION_90 : INK_UI_ROTATION_0) != INK_UI_OK) { return 1; }
        memset(frame, 0xFF, sizeof(frame));
        ink_ui_canvas_bind(&canvas, frame);
        const ink_ui_rect_t bounds  = ink_ui_canvas_bounds(&canvas);
        const int           bar_x   = state->bar != NULL && state->landscape ? bounds.width - BAR : bounds.width;
        const int           bar_y   = state->bar != NULL && !state->landscape ? bounds.height - BAR : bounds.height;
        state->draw(&canvas, ink_kit_rect(0, 0, bar_x, bar_y), state->data);
        if (state->bar != NULL) {
            ink_kit_system_bar(&canvas, ink_kit_rect(state->landscape ? bar_x : 0, state->landscape ? 0 : bar_y, bounds.width, bounds.height),
                               state->bar);
        }
        if (state->landscape) { /* view pixel (x, y) is panel pixel (PANEL_WIDTH - 1 - y, x) */
            memset(image, 0, sizeof(image));
            for (int y = 0; y < PANEL_WIDTH; y++) {
                for (int x = 0; x < PANEL_HEIGHT; x++) {
                    const int column = PANEL_WIDTH - 1 - y;
                    const int bit    = frame[x * PANEL_WIDTH / 8 + column / 8] >> (7 - column % 8) & 1;
                    image[y * PANEL_HEIGHT / 8 + x / 8] |= (uint8_t)(bit << (7 - x % 8));
                }
            }
        }
        if (fwrite(state->landscape ? image : frame, 1, FRAME_BYTES, file) != FRAME_BYTES) { return 1; }
    }
    return fclose(file) == 0 ? 0 : 1;
}
"""


class VerifyError(Exception):
    pass


def load_states(folder, views):
    """States written by hand in design/figma/states/<view>.json: name, landscape, bar (null = hidden), data."""
    states = []
    for name in views:
        path = os.path.join(folder, name + ".json")
        if os.path.isfile(path):
            with open(path, encoding="utf-8") as f:
                states += [dict(state, view=name) for state in json.load(f)]
    names = [s["name"] for s in states]
    if twice := sorted({n for n in names if names.count(n) > 1}):
        raise VerifyError(f"trùng tên trạng thái: {', '.join(twice)}")
    return states


def layout_states(snapshot, views):
    """The 26 layouts as drawn in Figma, with their own sample content."""
    bars = {}
    for layout in snapshot["layouts"]:
        bar = next((c for c in layout["node"]["children"] if c["name"] == "system:bar"), None)
        bars[layout["view"], layout["landscape"]] = bar and bar["props"]
    return [{"name": f"{name}_{'landscape' if side else 'portrait'}", "view": name, "landscape": side, "bar": bars[name, side],
             "data": view.samples[side]} for name, view in views.items() for side in view.samples]


def state_source(states, components, views, manifest):
    """C file with the data of every state and the program that draws them."""
    symbols = {name: emit.view_symbol(name, manifest["views"][name] == manifest["kit"]) for name in views}
    lines = [f'#include "{symbols[name]}.gen.h"' for name in views]
    lines += ["#include <stdio.h>", "#include <string.h>", f"#define BAR {BAR}", "typedef struct {", "bool landscape;",
              "const ink_kit_system_bar_t *bar;", "void (*draw)(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const void *data);",
              "const void *data;", "} state_t;"]
    for symbol in symbols.values():
        lines += [f"static void run_{symbol}(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const void *data) {{",
                  f"{symbol}_draw(canvas, rect, data);", "}"]
    table = []
    for i, state in enumerate(states):
        symbol = symbols[state["view"]]
        try:
            data = emit.c_struct(components, None, views[state["view"]].fields, state["data"])
            bar = state["bar"] and emit.c_struct(components, "system_bar", components["system_bar"].fields, state["bar"])
        except (KeyError, ValueError) as e:
            raise VerifyError(f"trạng thái {state['name']}: {e}") from e
        lines.append(f"static const {symbol}_data_t s_data_{i} = {data};")
        if bar:
            lines.append(f"static const ink_kit_system_bar_t s_bar_{i} = {bar};")
        table.append(f"{{{str(state['landscape']).lower()}, {f'&s_bar_{i}' if bar else 'NULL'}, run_{symbol}, &s_data_{i}}},")
    return "\n".join(lines + ["static const state_t s_states[] = {"] + table + ["};", MAIN])


def run(command, root, what):
    env = dict(os.environ)
    env["PATH"] = os.pathsep.join([env.get("PATH", "")] + [p for p in NINJA_FALLBACK if os.path.isdir(p)])
    result = subprocess.run(command, cwd=root, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace",
                            check=False)
    if result.returncode != 0:
        raise VerifyError(f"{what}:\n{(result.stdout + result.stderr)[-4000:]}")


def draw(states, components, views, manifest, root, build):
    """{state name: (width, rows)}, drawn by one program built with gcc."""
    os.makedirs(build, exist_ok=True)
    source = os.path.join(build, "states.c")
    text = state_source(states, components, views, manifest)
    if not os.path.isfile(source) or open(source, encoding="utf-8").read() != text:
        with open(source, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    folders = [f for f in sorted(set(manifest["views"].values())) if f != manifest["kit"]]
    sources = [p for folder in folders for p in sorted(glob.glob(os.path.join(root, folder, "*.gen.c")))
               if os.path.basename(p)[:-len("_view.gen.c")] in views]
    posix = lambda paths: ";".join(p.replace(os.sep, "/") for p in paths)  # noqa: E731
    run(["cmake", "-S", "tools/render_view", "-B", build, "-G", "Ninja", "-DCMAKE_C_COMPILER=gcc", "-DCMAKE_CXX_COMPILER=g++",
         f"-DRENDER_MAIN={posix([source])}", f"-DVIEW_SOURCES={posix(sources)}"], root, "cấu hình CMake")
    run(["cmake", "--build", build], root, "build chương trình vẽ")
    raw = os.path.join(build, "frames.k1")
    run([os.path.join(build, "render_view"), raw], root, "chạy chương trình vẽ")
    with open(raw, "rb") as f:
        frames = f.read()
    size, images = PANEL[0] * PANEL[1] // 8, {}
    for i, state in enumerate(states):
        width = PANEL[1] if state["landscape"] else PANEL[0]
        frame, stride = frames[i * size:(i + 1) * size], width // 8
        images[state["name"]] = (width, [frame[y:y + stride] for y in range(0, size, stride)])
    return images


def read_png(path):
    with open(path, "rb") as f:
        return png.read(f.read())


def compare(images, folder):
    """{name: differing pixels, None when there is no image to compare with} and the difference images."""
    counts, marks = {}, {}
    for name, (width, rows) in images.items():
        path = os.path.join(folder, name + ".png")
        if not os.path.isfile(path):
            counts[name] = None
            continue
        old_width, old_rows = read_png(path)
        if (old_width, len(old_rows)) != (width, len(rows)):
            counts[name] = width * len(rows)
            continue
        counts[name], marks[name] = png.difference(rows, old_rows)
    return counts, marks


# ---- Gallery ----

PAGE = """<!doctype html><html lang="vi"><meta charset="utf-8"><title>figma2ink verify</title><style>
body{font:15px/1.5 system-ui,sans-serif;margin:24px;background:#f2f1ee;color:#1c1c1a}h2{font-size:17px;margin:28px 0 8px}
.g{display:flex;flex-wrap:wrap;gap:20px}figure{margin:0}figcaption{margin-bottom:4px}img{image-rendering:pixelated;border:1px solid
#c9c6bf;background:#fff;display:block}.t{display:flex;gap:8px}.t span{font-size:13px;color:#6b6963}</style><h1>figma2ink verify</h1>"""


def image_tag(path, label=""):
    if not os.path.isfile(path):
        return f"<div><span>{label}</span><br>không có</div>"
    with open(path, "rb") as f:
        data = base64.b64encode(f.read()).decode()
    return f'<div><span>{label}</span><img alt="{html.escape(label)}" src="data:image/png;base64,{data}"></div>'


def write_gallery(path, folders, golden, figma):
    """Changed states first, as before / after / difference; unchanged ones below."""
    parts = [PAGE]
    for title, counts, base in (("Khác ảnh chuẩn", golden, folders["golden"]), ("Code vẽ khác Figma", figma, folders["figma"])):
        changed = [n for n, count in counts.items() if count]
        parts.append(f"<h2>{title}: {len(changed)}</h2><div class=g>")
        for name in changed:
            triple = "".join(image_tag(os.path.join(folder, name + ".png"), label)
                             for folder, label in ((base, "trước"), (folders["new"], "sau"), (folders["diff"], "lệch")))
            parts.append(f"<figure><figcaption>{html.escape(name)}: {counts[name]} pixel</figcaption><div class=t>{triple}</div></figure>")
        parts.append("</div>")
    fresh = [n for n, count in golden.items() if count is None]
    parts.append(f"<h2>Chưa có ảnh chuẩn: {len(fresh)}</h2><div class=g>")
    same = [n for n, count in golden.items() if count == 0]
    figure = lambda n: f"<figure><figcaption>{html.escape(n)}</figcaption>{image_tag(os.path.join(folders['new'], n + '.png'))}</figure>"  # noqa: E731
    parts += [figure(n) for n in fresh] + [f"</div><h2>Không đổi: {len(same)}</h2><div class=g>"] + [figure(n) for n in same] + ["</div></html>"]
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("".join(parts))


def empty_folder(folder):
    """Remove the images of the last run. The folder stays: on Windows a viewer may still hold it open."""
    os.makedirs(folder, exist_ok=True)
    for path in glob.glob(os.path.join(folder, "*.png")):
        os.remove(path)


def save_images(images, folder):
    empty_folder(folder)
    for name, (width, rows) in images.items():
        png.write(os.path.join(folder, name + ".png"), width, rows)
