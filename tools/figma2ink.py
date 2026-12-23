# Design: docs/design/figma-to-code.md
"""Figma → code C. Lệnh dùng hằng ngày sau khi sửa Figma:

    python tools/figma2ink.py sync            pull, build, verify rồi mở trang so sánh trước / sau
    python tools/figma2ink.py accept [tên...]  nhận ảnh mới làm ảnh chuẩn (không ghi tên: nhận hết)

Từng bước:

    pull    kéo các page trong design/figma/manifest.json về design/figma/snapshot.json (cần mạng và FIGMA_TOKEN)
    build   sinh ink_kit và mọi view từ snapshot.json
    verify  vẽ mọi trạng thái bằng ink_ui thật, so với design/figma/golden, ghi build-render/gallery.html
    check   báo file sinh ra nào không còn khớp snapshot.json (tools/check.py gọi)

FIGMA_TOKEN: Personal access token của Figma, quyền File content: Read-only.
"""
import argparse
import json
import os
import shutil
import sys
import tempfile
import webbrowser

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from check import find_clang_format  # noqa: E402
from figma2ink_lib import emit, ir, pull, verify  # noqa: E402

DESIGN = os.path.join(ROOT, "design", "figma")
SNAPSHOT = os.path.join(DESIGN, "snapshot.json")
BUILD = os.path.join(ROOT, "build-render")
FOLDERS = {"golden": os.path.join(DESIGN, "golden"), "figma": os.path.join(BUILD, "figma"),
           "new": os.path.join(BUILD, "new"), "diff": os.path.join(BUILD, "diff")}
GALLERY = os.path.join(BUILD, "gallery.html")

check_generated = emit.check_generated  # tools/check.py


def fail(messages):
    for message in [messages] if isinstance(messages, str) else messages:
        print(f"Lỗi: {message}", file=sys.stderr)
    sys.exit(1)


def read_json(path):
    with open(path, encoding="utf-8") as f:
        return json.load(f)


def compile_design(snapshot, manifest, quiet=True):
    """(components, views) of a snapshot; stops at the first list of errors."""
    components, views, errors, warnings = ir.compile_snapshot(snapshot, list(manifest["views"]))
    native = os.path.join(ROOT, manifest["kit"], "ink_kit_native.cpp")
    with open(native, encoding="utf-8") as f:
        code = f.read()
    errors += [f"component {c.name} ghi @native nhưng ink_kit_native.cpp chưa có hàm ink_kit_{c.name}()"
               for c in components.values() if c.native and f"ink_kit_{c.name}(" not in code]
    if errors:
        fail(errors)
    if not quiet:
        for warning in warnings:
            print(f"Cảnh báo: {warning}")
    return components, views


def do_pull(manifest):
    snapshot, errors = pull.make_snapshot(manifest, pull.fetch_pages(manifest))
    if errors:
        fail(errors + [f"{len(errors)} lỗi trong Figma; snapshot.json giữ nguyên"])
    _, views = compile_design(snapshot, manifest, quiet=False)
    with open(SNAPSHOT, "w", encoding="utf-8", newline="\n") as f:
        json.dump(snapshot, f, ensure_ascii=False, indent=1)
        f.write("\n")
    names = {node_id: f"{name}_{'landscape' if side else 'portrait'}" for name, view in views.items() for side, node_id in view.ids.items()}
    verify.empty_folder(FOLDERS["figma"])
    for node_id, data in pull.fetch_images(manifest["file_key"], list(names)).items():
        with open(os.path.join(FOLDERS["figma"], names[node_id] + ".png"), "wb") as f:
            f.write(data)
    print(f"Đã kéo {len(snapshot['components'])} component, {len(snapshot['layouts'])} khung.")


def clang_format():
    exe = find_clang_format()
    if not exe:
        fail("không tìm thấy clang-format (có sẵn trong C:\\Espressif\\tools\\esp-clang)")
    return exe


def generate(root, manifest):
    """Write every generated file under `root`; returns their paths relative to it."""
    snapshot = read_json(SNAPSHOT)
    components, views = compile_design(snapshot, manifest)
    files = emit.generate(snapshot, components, views, manifest, verify.load_states(os.path.join(DESIGN, "states"), views))
    emit.write_files(files, root, ROOT, clang_format())
    return list(files)


def stale_files(manifest):
    """Generated files that differ from what snapshot.json gives, relative to the repo."""
    with tempfile.TemporaryDirectory() as folder:
        def text(root, path):
            full = os.path.join(root, *path.split("/"))
            return open(full, encoding="utf-8").read() if os.path.isfile(full) else None

        return [path for path in generate(folder, manifest) if text(folder, path) != text(ROOT, path)]


def stale():
    """stale_files() for tools/check.py."""
    return stale_files(read_json(os.path.join(DESIGN, "manifest.json")))


def do_build(manifest):
    changed = stale_files(manifest)
    print(f"Đã sinh {len(generate(ROOT, manifest))} file, {len(changed)} file đổi.")


def do_verify(manifest):
    """True when every state equals its golden image."""
    snapshot = read_json(SNAPSHOT)
    components, views = compile_design(snapshot, manifest)
    states = verify.load_states(os.path.join(DESIGN, "states"), views)
    own = verify.layout_states(snapshot, views)
    images = verify.draw(states + own, components, views, manifest, ROOT, os.path.join(BUILD, "verify"))
    verify.save_images(images, FOLDERS["new"])
    drawn = {s["name"]: images[s["name"]] for s in states}
    golden, marks = verify.compare(drawn, FOLDERS["golden"])
    figma, figma_marks = verify.compare({s["name"]: images[s["name"]] for s in own}, FOLDERS["figma"])
    verify.save_images({n: (images[n][0], rows) for n, rows in {**marks, **figma_marks}.items()}, FOLDERS["diff"])
    verify.write_gallery(GALLERY, FOLDERS, golden, figma)
    for title, counts in (("Khác ảnh chuẩn", golden), ("Code vẽ khác Figma", figma)):
        for name, count in counts.items():
            if count:
                print(f"{title}: {name}, {count} pixel")
    missing = [n for n, count in golden.items() if count is None]
    if missing:
        print(f"Chưa có ảnh chuẩn: {', '.join(missing)}")
    same = sum(count == 0 for count in golden.values())
    print(f"{same}/{len(golden)} trạng thái trùng ảnh chuẩn. Xem: {os.path.relpath(GALLERY, ROOT)}")
    return same == len(golden)


def do_accept(names):
    states = {s["name"] for s in verify.load_states(os.path.join(DESIGN, "states"), read_json(os.path.join(DESIGN, "manifest.json"))["views"])}
    if unknown := set(names) - states:
        fail(f"không có trạng thái {', '.join(sorted(unknown))}")
    os.makedirs(FOLDERS["golden"], exist_ok=True)
    for name in names or states:
        source = os.path.join(FOLDERS["new"], name + ".png")
        if not os.path.isfile(source):
            fail(f"chưa có ảnh mới của {name}: chạy verify trước")
        shutil.copyfile(source, os.path.join(FOLDERS["golden"], name + ".png"))
    print(f"Đã nhận {len(names or states)} ảnh làm ảnh chuẩn.")


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stderr.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("sync", "pull", "build", "verify", "accept", "check"))
    parser.add_argument("names", nargs="*", help="tên trạng thái, chỉ dùng với accept")
    args = parser.parse_args()
    manifest = read_json(os.path.join(DESIGN, "manifest.json"))
    try:
        if args.command in ("sync", "pull"):
            do_pull(manifest)
        if args.command in ("sync", "build"):
            do_build(manifest)
        if args.command == "accept":
            do_accept(args.names)
        if args.command == "check":
            if stale := stale_files(manifest):
                fail([f"{path} không khớp snapshot.json" for path in stale] + ["chạy python tools/figma2ink.py build"])
        if args.command in ("sync", "verify"):
            same = do_verify(manifest)
            if args.command == "sync" and not same:
                webbrowser.open("file:///" + GALLERY.replace(os.sep, "/"))
            sys.exit(0 if same else 1)
    except (pull.PullError, verify.VerifyError, RuntimeError) as e:
        fail(str(e))


if __name__ == "__main__":
    main()
