# Design: docs/design/code-structure.md
"""Tạo khối mới từ template.

    python tools/new.py <loại> <tên> --design docs/design/<file>.md

Loại: core (khối C thuần), core_cpp (khối C++20 thuần), shell (khối vỏ có task), driver (driver chip), app (app C), app_cpp (app C++20).
Ví dụ: python tools/new.py core gesture --design docs/design/input/input.md
       python tools/new.py core_cpp study --design docs/design/study/study.md
       python tools/new.py app home --design docs/design/app-framework.md
"""
import argparse
import os
import re
import shutil
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# loại -> (thư mục template, token tên trong template, thư mục đích, tiền tố tên component)
KINDS = {
    "core": ("templates/components/ink_example", "ink_example", "components/core", "ink_"),
    "core_cpp": ("templates/components/ink_cpp_example", "ink_cpp_example", "components/core", "ink_"),
    "shell": ("templates/components/ink_example_shell", "ink_example_shell", "components", "ink_"),
    "driver": ("templates/components/ink_drv_example", "ink_drv_example", "components/drivers", "ink_drv_"),
    "app": ("templates/components/ink_app_example", "ink_app_example", "components/apps", "ink_app_"),
    "app_cpp": ("templates/components/ink_app_cpp_example", "ink_app_cpp_example", "components/apps", "ink_app_"),
}

TEXT_EXT = (".c", ".cpp", ".h", ".hpp", ".txt", ".cmake", ".json")
# Extra tokens renamed per kind: the sample view of the app template (docs/design/figma-to-code.md).
EXTRA_TOKENS = {"app": ("example_view", "{name}_view"), "app_cpp": ("example_view", "{name}_view")}
DESIGN_RE = re.compile(r"(?:Design|Thiết kế): docs/[\w/.-]+\.md")
CMAKE_INCLUDE_RE = re.compile(r"include\(\$\{CMAKE_CURRENT_LIST_DIR\}/[./]*cmake/ink\.cmake\)")


def fail(msg):
    print(f"Lỗi: {msg}", file=sys.stderr)
    sys.exit(1)


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stderr.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description="Tạo khối mới từ template")
    parser.add_argument("kind", choices=KINDS.keys())
    parser.add_argument("name", help="tên khối, chữ thường và gạch dưới, không có tiền tố ink_")
    parser.add_argument("--design", required=True, help="file thiết kế khối này làm theo, ví dụ docs/design/input/input.md")
    args = parser.parse_args()

    if not re.fullmatch(r"[a-z][a-z0-9_]*", args.name) or args.name.startswith("ink_"):
        fail("tên chỉ gồm chữ thường, số, gạch dưới, bắt đầu bằng chữ, không có tiền tố ink_")
    if not os.path.isfile(os.path.join(ROOT, args.design)):
        fail(f"không có file thiết kế {args.design}; viết docs trước rồi mới tạo code")

    src_rel, token, dest_parent, prefix = KINDS[args.kind]
    new_name = prefix + args.name
    src = os.path.join(ROOT, src_rel)
    dest = os.path.join(ROOT, dest_parent, new_name)
    if os.path.exists(dest):
        fail(f"đã có {os.path.relpath(dest, ROOT)}")

    shutil.copytree(src, dest)
    cmake_rel = os.path.relpath(os.path.join(ROOT, "cmake", "ink.cmake"), dest).replace(os.sep, "/")
    renames = [(token, new_name)]
    if args.kind in EXTRA_TOKENS:
        old, new = EXTRA_TOKENS[args.kind]
        renames.append((old, new.format(name=args.name)))
    for dirpath, _, files in os.walk(dest):
        for fname in files:
            path = os.path.join(dirpath, fname)
            if fname.endswith(TEXT_EXT):
                with open(path, encoding="utf-8") as f:
                    text = f.read()
                for old, new in renames:
                    text = text.replace(old, new).replace(old.upper(), new.upper())
                text = DESIGN_RE.sub(f"Design: {args.design}", text, count=1)
                text = CMAKE_INCLUDE_RE.sub(f"include(${{CMAKE_CURRENT_LIST_DIR}}/{cmake_rel})", text)
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
            renamed = fname
            for old, new in renames:
                renamed = renamed.replace(old, new)
            if renamed != fname:
                os.rename(path, os.path.join(dirpath, renamed))

    print(f"Đã tạo {os.path.relpath(dest, ROOT)} từ template {args.kind}.")
    print("Việc tiếp theo:")
    print("  1. Thay code mẫu bằng code thật, giữ nguyên khung (tên, file, dòng Design:), comment tiếng Anh theo docs/writing-comments.md.")
    print("  2. Khai báo REQUIRES trong CMakeLists.txt theo bảng 'Được gọi' trong docs/architecture.md.")
    if args.kind == "driver":
        print("  3. Đổi ink_hal_example (interface mẫu) thành interface HAL thật mà driver làm theo.")
    if args.kind in ("app", "app_cpp"):
        print("  3. Thêm &ink_app_<tên> vào mảng apps trong main/main.c và ink_app_<tên> vào PRIV_REQUIRES của main/CMakeLists.txt.")
    print("  Để clangd thấy khối mới: chạy idf.py reconfigure (terminal ESP-IDF), rồi khởi động lại clangd.")
    print("  Cuối cùng: chạy python tools/check.py.")


if __name__ == "__main__":
    main()
