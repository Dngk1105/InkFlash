# Design: docs/design/code-structure.md
"""Kiểm tra code có khớp quy ước và docs không. Chạy trước mỗi commit:

    python tools/check.py

Lệch ở đâu thì báo lỗi kèm template đúng; code phải viết lại cho khớp (docs/design/code-structure.md).
"""
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCAN_DIRS = ["main", "components", "templates", "cmake", "tools", "test/host"]
SKIP_DIRS = {"build", "managed_components", ".git", "__pycache__"}
CODE_EXT = (".c", ".cpp", ".h", ".hpp")
DESIGN_EXT = (".c", ".cpp", ".h", ".hpp", ".cmake", ".py")
# "Design:" là mẫu mới (comment tiếng Anh); "Thiết kế:" còn ở các khối chưa chuyển.
DESIGN_RE = re.compile(r"(?:Design|Thiết kế): (docs/[\w/.-]+\.md)")

# API cấm (docs/design/esp-idf-api.md): (regex, gợi ý)
BANNED = [
    (r'#\s*include\s*[<"]driver/i2c\.h[>"]', "driver/i2c_master.h"),
    (r'#\s*include\s*[<"]driver/adc\.h[>"]', "esp_adc/adc_oneshot.h"),
    (r'#\s*include\s*[<"]esp_adc_cal\.h[>"]', "esp_adc/adc_cali_scheme.h"),
    (r'#\s*include\s*[<"]driver/i2s\.h[>"]', "driver/i2s_std.h"),
    (r'#\s*include\s*[<"]driver/timer\.h[>"]', "driver/gptimer.h"),
    (r'#\s*include\s*[<"]driver/(rmt|pcnt|mcpwm|sigmadelta)\.h[>"]', "driver mới tương ứng trong esp_driver_*"),
    (r"\besp_sleep_enable_ext1_wakeup\s*\(", "esp_sleep_enable_ext1_wakeup_io()"),
    (r"\besp_sleep_get_wakeup_cause\s*\(", "esp_sleep_get_wakeup_causes()"),
    (r'#\s*include\s*[<"]Arduino\.h[>"]', "API ESP-IDF"),
    (r"\b(digitalRead|digitalWrite|pinMode|analogRead)\s*\(", "driver/gpio.h hoặc esp_adc"),
    (r"\bmillis\s*\(\s*\)", "esp_timer_get_time()"),
    (r"(?<![\w.])delay\s*\(", "vTaskDelay(pdMS_TO_TICKS(ms))"),
    (r"\bSerial\.", "ESP_LOGx"),
]

C_STD_HEADERS = {
    "assert.h", "ctype.h", "errno.h", "float.h", "inttypes.h", "limits.h", "math.h", "stdalign.h", "stdarg.h",
    "stdatomic.h", "stdbool.h", "stddef.h", "stdint.h", "stdio.h", "stdlib.h", "string.h", "time.h",
}

CPP_STD_HEADERS = C_STD_HEADERS | {
    "cassert", "cctype", "cerrno", "cfloat", "cinttypes", "climits", "cmath", "cstdarg", "cstddef", "cstdint",
    "cstdio", "cstdlib", "cstring", "ctime",
    "array", "expected", "optional", "span", "string_view", "type_traits", "utility", "algorithm", "bit", "limits",
    "variant", "concepts", "compare", "tuple", "numeric", "iterator", "initializer_list",
}

BANNED_CPP_HEAP_HEADERS = {
    "vector", "string", "map", "unordered_map", "set", "unordered_set", "list", "deque", "memory",
    "iostream", "stdexcept", "sstream",
}

HEAP_ALLOC_RES = (
    (re.compile(r"\b(malloc|calloc|realloc|free)\s*\("), "malloc/calloc/realloc/free"),
    (re.compile(r"\bnew(?:\s|\(|\[)"), "new"),
    (re.compile(r"\bdelete(?:\s+[^\s;]|(?:\s*\[))"), "delete"),
)

TEMPLATE_HINT = {
    "core": "templates/components/ink_example",
    "shell": "templates/components/ink_example_shell",
    "driver": "templates/components/ink_drv_example",
    "app": "templates/components/ink_app_example",
}

errors = []


def err(path, line, msg):
    rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
    errors.append(f"{rel}:{line}: {msg}" if line else f"{rel}: {msg}")


def walk_files():
    for top in SCAN_DIRS:
        base = os.path.join(ROOT, top)
        if not os.path.isdir(base):
            continue
        for dirpath, dirnames, files in os.walk(base):
            # tools/: chỉ script của firmware nằm ngay trong tools/, không quét công cụ riêng ở thư mục con
            dirnames[:] = [] if top == "tools" else [d for d in dirnames if d not in SKIP_DIRS]
            for fname in files:
                yield os.path.join(dirpath, fname)


def read(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def check_design_line(path, text):
    if not (path.endswith(DESIGN_EXT) or os.path.basename(path) == "CMakeLists.txt"):
        return
    head = "\n".join(text.splitlines()[:3])
    m = DESIGN_RE.search(head)
    if not m:
        err(path, 1, "thiếu dòng 'Design: docs/design/<file>.md' ở đầu file")
    elif not os.path.isfile(os.path.join(ROOT, m.group(1))):
        err(path, 1, f"dòng Design trỏ tới {m.group(1)} không tồn tại")


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def check_banned(path, text):
    code = strip_comments(text)
    for lineno, line in enumerate(code.splitlines(), 1):
        for pattern, hint in BANNED:
            if re.search(pattern, line):
                err(path, lineno, f"API cấm, dùng {hint} (docs/design/esp-idf-api.md)")


def check_board_if(path, text):
    rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
    if "/ink_bsp/" in rel:
        return
    for lineno, line in enumerate(text.splitlines(), 1):
        if re.match(r"\s*#\s*(if|ifdef|ifndef|elif)\b.*BOARD", line):
            err(path, lineno, "#if BOARD chỉ được viết trong components/ink_bsp/ (docs/design/hardware-variants.md)")


PRIV_RE = re.compile(r"(\.|->)\s*priv\b")


def check_priv(path, text, core_dirs):
    """Trường `priv` của khối lõi chỉ được truy cập trong thư mục khối lõi. Chưa phân biệt khối lõi này đụng `priv`
    của khối lõi khác."""
    if any(os.path.normpath(path).startswith(d + os.sep) for d in core_dirs):
        return
    for lineno, line in enumerate(strip_comments(text).splitlines(), 1):
        if PRIV_RE.search(line):
            err(path, lineno, "chỉ khối lõi được đụng trường priv của nó; dùng hàm của khối "
                "(docs/design/code-structure.md)")


VIEW_RE = re.compile(r"/ink_app_(\w+)/views/(\w+)\.gen\.[ch]$")


def check_view(path, text):
    """View sinh từ Figma (docs/design/figma-to-code.md): không sửa tay (hash dòng 1), tên view có tiền tố app."""
    rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
    if not rel.endswith((".gen.c", ".gen.h")):
        return
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import figma2ink
    msg = figma2ink.check_generated(path, text)
    if msg:
        err(path, 1, msg)
    m = VIEW_RE.search("/" + rel)
    if m and not m.group(2).startswith(m.group(1) + "_"):
        err(path, 0, f"tên view phải bắt đầu bằng tên app '{m.group(1)}_' để không trùng symbol khi link")


def component_dirs():
    for base in ("components", "templates/components"):
        top = os.path.join(ROOT, base)
        if not os.path.isdir(top):
            continue
        for dirpath, dirnames, files in os.walk(top):
            dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
            if "CMakeLists.txt" in files:
                yield dirpath
                dirnames[:] = []


def check_component(comp):
    name = os.path.basename(comp)
    cmake = read(os.path.join(comp, "CMakeLists.txt"))
    is_core = "ink_core_component(" in cmake
    kind = "core" if is_core else ("driver" if name.startswith("ink_drv_") else ("app" if name.startswith("ink_app_") else "shell"))
    hint = TEMPLATE_HINT[kind]

    if not name.startswith("ink_"):
        err(comp, 0, f"tên component phải có tiền tố ink_ (mẫu: {hint})")
    has_h = os.path.isfile(os.path.join(comp, "include", name + ".h"))
    has_hpp = os.path.isfile(os.path.join(comp, "include", name + ".hpp"))
    if not has_h and not has_hpp:
        err(comp, 0, f"thiếu header công khai include/{name}.h hoặc .hpp (mẫu: {hint})")
    test_dir = os.path.join(comp, "test")
    if is_core and not (os.path.isdir(test_dir) and any(f.endswith((".c", ".cpp")) for f in os.listdir(test_dir))):
        err(comp, 0, f"khối core phải có host test trong test/*.c hoặc test/*.cpp (mẫu: {TEMPLATE_HINT['core']}/test)")

    inc_dir = os.path.join(comp, "include")
    if os.path.isdir(inc_dir):
        for fname in os.listdir(inc_dir):
            if fname.endswith((".h", ".hpp")):
                check_public_names(os.path.join(inc_dir, fname), name, hint)

    if is_core:
        for dirpath, _, files in os.walk(comp):
            for fname in files:
                if fname.endswith(CODE_EXT):
                    check_core_includes(os.path.join(dirpath, fname), hint)


def check_public_names(path, comp, hint):
    base = os.path.basename(path)
    is_cpp = base.endswith(".hpp")
    types_suffix = "_types.hpp" if is_cpp else "_types.h"
    # Header chỉ có kiểu dùng chung giữa nhiều tầng: <tiền tố>_types.h, tiền tố là phần đầu tên component
    # (ink_display_types.h trong ink_display_policy). Tên bên trong theo tiền tố đó (docs/design/code-structure.md).
    if base.endswith(types_suffix) and comp.startswith(base[: -len(types_suffix)]):
        comp = base[: -len(types_suffix)]
    elif not base.startswith(comp):
        err(path, 0, f"tên header phải bắt đầu bằng {comp} (mẫu: {hint})")
    code = strip_comments(read(path))
    upper = comp.upper()
    for lineno, line in enumerate(code.splitlines(), 1):
        if line[:1].isspace():
            continue
        if not is_cpp:
            m = re.match(r"[A-Za-z_][\w\s\*]*?\b(\w+)\s*\(", line)
            if m and not line.startswith(("#", "typedef")) and not m.group(1).startswith(comp + "_"):
                err(path, lineno, f"hàm public '{m.group(1)}' phải bắt đầu bằng {comp}_ (mẫu: {hint})")
            t = re.match(r"}\s*(\w+)\s*;", line)
            if t and not (t.group(1).startswith(comp + "_") and t.group(1).endswith("_t")):
                err(path, lineno, f"kiểu '{t.group(1)}' phải có dạng {comp}_<tên>_t (mẫu: {hint})")
        d = re.match(r"#\s*define\s+(\w+)", line)
        if d and not d.group(1).startswith(upper + "_"):
            err(path, lineno, f"macro '{d.group(1)}' phải bắt đầu bằng {upper}_ (mẫu: {hint})")
    if not is_cpp:
        for lineno, line in enumerate(code.splitlines(), 1):
            for value in re.findall(r"^\s+([A-Z][A-Z0-9_]+)\s*(?:=[^,]*)?,", line):
                if not value.startswith(upper + "_"):
                    err(path, lineno, f"giá trị enum '{value}' phải bắt đầu bằng {upper}_ (mẫu: {hint})")


def check_core_includes(path, hint):
    is_cpp = path.endswith((".cpp", ".hpp"))
    allowed = CPP_STD_HEADERS if is_cpp else C_STD_HEADERS
    for lineno, line in enumerate(read(path).splitlines(), 1):
        m = re.match(r'\s*#\s*include\s*[<"]([^>"]+)[>"]', line)
        if not m:
            continue
        inc = m.group(1)
        if inc in allowed or inc.startswith("ink_") or inc == "unity.h":
            continue
        if is_cpp and inc in BANNED_CPP_HEAP_HEADERS:
            err(path, lineno, f"cấm include STL cấp phát heap '<{inc}>' trong core/ (dùng std::array, std::span, std::string_view...)")
        else:
            err(path, lineno, f"khối core không được include '{inc}' (chỉ thư viện chuẩn không heap và khối ink_*; mẫu: {hint})")


def check_cpp_syntax(path, text):
    """Array designators ([X] = ...) are C99, not C++23; gnu++23 accepts them silently."""
    if not path.endswith((".cpp", ".hpp")):
        return
    for lineno, line in enumerate(strip_comments(text).splitlines(), 1):
        if re.match(r"\s*\[\s*\w[\w:]*\s*\]\s*=", line):
            err(path, lineno, "array designator '[X] =' là C99, không thuộc C++23 (dùng std::array theo thứ tự)")


def check_no_heap(path, text, core_dirs):
    """Ban dynamic allocation and heap-allocating STL headers in core/ and apps/ C++23 files."""
    if not path.endswith((".cpp", ".hpp")):
        return
    rel = "/" + os.path.relpath(path, ROOT).replace(os.sep, "/")
    in_core = "/core/" in rel or any(os.path.normpath(path).startswith(d + os.sep) for d in core_dirs)
    in_app = "/apps/" in rel or "/ink_app_" in rel
    if not (in_core or in_app):
        return
    code = strip_comments(text)
    for lineno, line in enumerate(code.splitlines(), 1):
        if in_app:
            inc = re.match(r'\s*#\s*include\s*[<"]([^>"]+)[>"]', line)
            if inc and inc.group(1) in BANNED_CPP_HEAP_HEADERS:
                err(path, lineno, f"cấm include STL cấp phát heap '<{inc.group(1)}>' trong apps/ (0 heap allocation sau boot)")
        cleaned = re.sub(r'"(?:\\.|[^"\\])*"', '""', line)
        for rx, label in HEAP_ALLOC_RES:
            if rx.search(cleaned):
                err(path, lineno, f"cấm cấp phát heap ({label}) trong core/ và apps/ (0 heap allocation sau boot)")


def find_clang_format():
    exe = shutil.which("clang-format")
    if exe:
        return exe
    base = r"C:\Espressif\tools\esp-clang"
    if os.path.isdir(base):
        for ver in sorted(os.listdir(base), reverse=True):
            cand = os.path.join(base, ver, "esp-clang", "bin", "clang-format.exe")
            if os.path.isfile(cand):
                return cand
    return None


def check_format(files):
    exe = find_clang_format()
    if not exe:
        errors.append("không tìm thấy clang-format (có sẵn trong C:\\Espressif\\tools\\esp-clang)")
        return
    for path in files:
        r = subprocess.run([exe, "--dry-run", "-Werror", f"--style=file:{os.path.join(ROOT, '.clang-format')}", path],
                           capture_output=True, text=True)
        if r.returncode != 0:
            err(path, 0, f"sai định dạng; sửa bằng: clang-format -i {os.path.relpath(path, ROOT)}")


def check_terms():
    """Thuật ngữ, comment tiếng Anh, tag, Doxygen trong scope của docs/glossary.yaml (tools/terms.py)."""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    try:
        import terms
        errors.extend(terms.run_check())
    except SystemExit as e:  # thiếu PyYAML hoặc glossary hỏng
        errors.append(f"tools/terms.py: {e}")


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stderr.reconfigure(encoding="utf-8")
    core_dirs = [os.path.normpath(c) for c in component_dirs()
                 if "ink_core_component(" in read(os.path.join(c, "CMakeLists.txt"))]
    code_files = []
    for path in walk_files():
        text = read(path) if path.endswith((".c", ".cpp", ".h", ".hpp", ".cmake", ".py", ".txt")) else ""
        check_design_line(path, text)
        if path.endswith(CODE_EXT):
            code_files.append(path)
            check_banned(path, text)
            check_board_if(path, text)
            check_priv(path, text, core_dirs)
            check_view(path, text)
            check_no_heap(path, text, core_dirs)
            check_cpp_syntax(path, text)
    for comp in component_dirs():
        check_component(comp)
    check_format(code_files)
    check_terms()

    if errors:
        print("\n".join(errors))
        print(f"\n{len(errors)} lỗi. Viết lại code cho khớp template và docs.")
        sys.exit(1)
    print(f"OK: {len(code_files)} file C/C++, không có lỗi.")


if __name__ == "__main__":
    main()
