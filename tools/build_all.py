# Thiết kế: docs/design/code-structure.md
"""Build và kiểm tra toàn bộ repo. Chạy trong terminal ESP-IDF (idf.py có trong PATH):

    python tools/build_all.py

Các bước: tools/check.py → clang-tidy và host test (tools/gate.py) → host renderer vẽ view mẫu → công cụ sinh view chạy
trên snapshot mẫu (tools/figma2ink/) rồi vẽ → build templates/ → build firmware (thêm board BB1) → stack
frame và DIRAM (tools/gate.py).
Dừng ở bước đầu tiên lỗi.
"""
import os
import shutil
import subprocess
import sys

import gate

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def run(title, cmd, env=None):
    print(f"\n== {title}: {' '.join(cmd)}", flush=True)
    if subprocess.run(cmd, cwd=ROOT, env=env).returncode != 0:
        print(f"\nLỗi ở bước: {title}")
        sys.exit(1)


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    env = gate.tool_env()

    run("Kiểm tra quy ước", [sys.executable, "tools/check.py"])
    run("clang-tidy", [sys.executable, "tools/gate.py", "tidy"])
    run("Host test, GCC", [sys.executable, "tools/gate.py", "host"])
    run("Host test, sanitizer", [sys.executable, "tools/gate.py", "host-asan"])
    run("Host renderer, view mẫu", [sys.executable, "tools/render_view.py", "example_view"], env)
    for fixture, view in (("fixture", "flashcard_front_view"), ("fixture_wide", "flashcard_wide_view"),
                          ("fixture_figma", "flashcard_front_view")):
        out = os.path.join("build-render", "figma2ink")
        run(f"Công cụ sinh view, {fixture}", [sys.executable, "tools/figma2ink.py", f"tools/figma2ink/{fixture}",
                                              "--app", "flashcard", "--out", out])
        run(f"Host renderer, {view}", [sys.executable, "tools/render_view.py", os.path.join(out, f"{view}.gen.h")], env)

    idf = shutil.which("idf.py") or shutil.which("idf.py.exe")
    if not idf:
        print("\nKhông thấy idf.py: mở terminal ESP-IDF v6.1 rồi chạy lại để build templates/ và firmware.")
        sys.exit(1)
    run("Build templates/", [idf, "-C", "templates", "build"], env)
    run("Build firmware", [idf, "build"], env)
    run("Build firmware BB1", [idf, "-B", "build-bb1", "-D", "SDKCONFIG=build-bb1/sdkconfig",
                               "-D", "SDKCONFIG_DEFAULTS=sdkconfig.defaults;sdkconfig.bb1", "build"], env)
    run("Stack frame", [sys.executable, "tools/gate.py", "stack"])
    run("DIRAM", [sys.executable, "tools/gate.py", "diram"])
    print("\nTất cả đều qua.")


if __name__ == "__main__":
    main()
