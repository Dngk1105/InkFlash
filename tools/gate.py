# Thiết kế: docs/design/code-structure.md
"""Các cổng chất lượng. Bình thường gọi qua `pre-commit run --all-files` và `python tools/build_all.py`; chạy lẻ:

    python tools/gate.py tidy            # clang-tidy cho main/ và components/, luật ở .clang-tidy
    python tools/gate.py host            # host test, GCC
    python tools/gate.py host-asan       # host test, Clang với AddressSanitizer + UBSan
    python tools/gate.py stack           # stack frame của ink_*, sau khi build firmware
    python tools/gate.py diram           # DIRAM so với mốc, sau khi build firmware (terminal ESP-IDF)
    python tools/gate.py tidy --shrink   # xoá nợ đã trả, hạ số của nợ đã giảm (dùng được với stack)
    python tools/gate.py diram --accept  # ghi số DIRAM hiện tại làm mốc mới
    python tools/gate.py stop-hook <lệnh>  # bọc một lệnh cho Stop hook của Claude Code

Nợ có sẵn nằm trong tools/gate_debt.json và chỉ được giảm: lỗi mới, nợ tăng, nợ đã trả mà chưa xoá đều bị chặn.
Khoá nợ gồm file và tên hàm, nên đổi tên thì người làm sửa khoá bằng tay rồi commit với SKIP=tidy.
Số job song song lấy từ biến môi trường CMAKE_BUILD_PARALLEL_LEVEL, mặc định là số CPU.
"""
import glob
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DEBT_FILE = "tools/gate_debt.json"
IDF_PROFILE = r"C:\Espressif\tools\Microsoft.v6.1.PowerShell_profile.ps1"
CLANG64_BIN = r"C:\msys64\clang64\bin"
TIDY_DB = "build-tidy/compile_commands.json"
TIDY_SKIP = re.compile(r"\.gen\.c$|/fonts/|/ink_u8g2/|/test/")
STACK_LIMIT = 1536
DIRAM_SLACK = 2048
JOBS = int(os.environ.get("CMAKE_BUILD_PARALLEL_LEVEL") or os.cpu_count())

SHOW_WHY = {
    "readability-function-size": (
        "hàm dài hơn 60 dòng khó đọc và khó review.", "tách từng bước thành hàm static có tên nói rõ việc."),
    "readability-function-cognitive-complexity": (
        "nhiều nhánh lồng nhau (điểm trên 15) khó đọc và dễ sót trường hợp khi sửa.",
        "return sớm, tách thân vòng lặp hoặc nhánh lồng sâu thành hàm riêng."),
    "cppcoreguidelines-narrowing-conversions": (
        "gán số lớn vào kiểu nhỏ hơn có thể mất giá trị mà không báo gì.",
        "dùng đúng kiểu từ đầu, hoặc kiểm tra khoảng giá trị rồi static_cast."),
    "cppcoreguidelines-init-variables": (
        "biến chưa gán giá trị chứa rác trên stack.", "gán giá trị ngay khi khai báo."),
    "stack": (
        f"frame trên {STACK_LIMIT} byte dễ làm tràn stack của task: máy reset khi đang chạy.",
        "chuyển mảng lớn sang static hoặc buffer của caller, hoặc tách hàm."),
}


def fail(what, why, fix):
    print(f"\nLỖI: {what}\n  Vì sao: {why}\n  Cách sửa: {fix}")
    return 1


def tool_env(first=None):
    """Môi trường cho cmake/ctest: IDF_PATH (Unity), ninja và GCC khi terminal chưa có sẵn."""
    env = dict(os.environ)
    env.setdefault("IDF_PATH", r"C:\esp\v6.1\esp-idf")
    fallback = [r"C:\Espressif\tools\ninja\1.12.1", r"C:\msys64\mingw64\bin"]
    env["PATH"] = os.pathsep.join(([first] if first else []) + [env.get("PATH", "")] + fallback)
    return env


# ---- Danh sách nợ ----

def load_debt():
    with open(os.path.join(ROOT, DEBT_FILE), encoding="utf-8") as f:
        return json.load(f)


def save_debt(data):
    with open(os.path.join(ROOT, DEBT_FILE), "w", encoding="utf-8", newline="\n") as f:
        json.dump(data, f, indent=2, sort_keys=True)
        f.write("\n")


def committed_debt(section):
    """Danh sách nợ ở HEAD, None nếu chưa từng commit."""
    r = subprocess.run(["git", "show", f"HEAD:{DEBT_FILE}"], cwd=ROOT, capture_output=True, text=True, encoding="utf-8")
    return json.loads(r.stdout).get(section, {}) if r.returncode == 0 else None


def check_debt(section, found, shrink):
    """So found {khoá: (số, [vị trí])} với danh sách nợ. Khoá: '<file>[:<hàm>] <check>', với stack là '<file>:<hàm>'."""
    data = load_debt()
    debt = data[section]
    if shrink:
        debt = data[section] = {k: min(v, found[k][0]) for k, v in debt.items() if k in found}
        save_debt(data)

    code = 0
    old = committed_debt(section)
    for key, value in debt.items():
        if old is not None and value > old.get(key, 0):
            code = fail(f"{DEBT_FILE} tăng nợ: '{key}' từ {old.get(key, 0)} lên {value}",
                        "danh sách nợ chỉ được giảm, nếu không thì cổng này vô nghĩa.",
                        "trả lại số cũ (hoặc xoá dòng mới thêm) và sửa code.")
    for key, (value, places) in sorted(found.items()):
        if value <= debt.get(key, 0):
            if value < debt[key]:
                print(f"Nợ giảm: '{key}' {debt[key]} -> {value}. Hạ số: python tools/gate.py {section} --shrink")
            continue
        check = key.split(" ")[-1]
        group = re.match(r"(clang-analyzer|[a-z]+)-(.+)", check)
        why, fix = SHOW_WHY.get(check) or SHOW_WHY.get(section) or (
            "clang-tidy coi đây là lỗi tiềm ẩn.",
            f"xem https://clang.llvm.org/extra/clang-tidy/checks/{group[1]}/{group[2]}.html")
        state = f"tăng từ {debt[key]} lên {value}" if key in debt else f"lỗi mới ({value})"
        code = fail(f"{key}: {state}\n    " + "\n    ".join(places), why, fix)
    for key in sorted(debt.keys() - found.keys()):
        code = fail(f"'{key}' đã sửa xong nhưng còn trong {DEBT_FILE}",
                    "để lại thì lỗi cũ quay về mà không ai biết.", f"python tools/gate.py {section} --shrink")
    print(f"{section}: {len(found)} mục, {len(debt)} nợ cho phép.")
    return code


# ---- clang-tidy ----

def refresh_tidy_db():
    """Tạo lại build-tidy/ khi chưa có hoặc cũ hơn file cấu hình build. Chỉ configure bằng clang của ESP-IDF."""
    db = os.path.join(ROOT, TIDY_DB)
    inputs = ["CMakeLists.txt", "sdkconfig.defaults", "cmake/*.cmake", "main/CMakeLists.txt",
              "components/**/CMakeLists.txt", "components/**/Kconfig", "components/**/idf_component.yml"]
    files = [f for pattern in inputs for f in glob.glob(os.path.join(ROOT, pattern), recursive=True)]
    if os.path.isfile(db) and os.path.getmtime(db) >= max(map(os.path.getmtime, files)):
        return True
    print("Đang tạo database build-tidy/ (khoảng 1 phút)...", flush=True)
    env = dict(os.environ, IDF_TOOLCHAIN="clang")
    env.pop("MSYSTEM", None)  # idf.py từ chối chạy khi thấy biến này của Git Bash
    r = subprocess.run(
        ["pwsh", "-NoProfile", "-Command",
         f". '{IDF_PROFILE}'; idf.py -B build-tidy -D SDKCONFIG=build-tidy/sdkconfig reconfigure; exit $LASTEXITCODE"],
        cwd=ROOT, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode != 0:
        print((r.stdout + r.stderr)[-3000:])
        return False
    os.utime(db)
    return True


def gate_tidy(shrink):
    exes = sorted(glob.glob(r"C:\Espressif\tools\esp-clang\*\esp-clang\bin\clang-tidy.exe"))
    if not exes:
        return fail("không thấy clang-tidy trong C:\\Espressif\\tools\\esp-clang", "không kiểm tra được code.",
                    "cài bằng: python %IDF_PATH%\\tools\\idf_tools.py install esp-clang")
    if not refresh_tidy_db():
        return fail("không tạo được build-tidy/", "clang-tidy cần biết cờ build của từng file.",
                    "đọc log idf.py ở trên; nếu cấu hình cũ bị hỏng thì xoá thư mục build-tidy/ rồi chạy lại.")
    root = ROOT.replace("\\", "/") + "/"
    with open(os.path.join(ROOT, TIDY_DB), encoding="utf-8") as f:
        sources = {e["file"].replace("\\", "/") for e in json.load(f)}
    sources = sorted(s for s in sources if s.startswith((root + "main/", root + "components/")) and not TIDY_SKIP.search(s))

    def tidy(path):
        return subprocess.run([exes[-1], "-p", "build-tidy", "--quiet", path], cwd=ROOT, capture_output=True, text=True,
                              encoding="utf-8", errors="replace")

    with ThreadPoolExecutor(JOBS) as pool:
        results = list(pool.map(tidy, sources))
    broken = [r.stdout + r.stderr for r in results if r.returncode != 0]
    if broken or not sources:
        print("\n".join(broken)[:3000])
        return fail("clang không đọc được code", "file không biên dịch được thì các cảnh báo khác không đáng tin.",
                    "sửa lỗi 'error:' ở trên; nếu báo thiếu header thì xoá thư mục build-tidy/ rồi chạy lại.")
    return check_debt("tidy", parse_tidy("\n".join(r.stdout for r in results), root), shrink)


def parse_tidy(output, root):
    """Hàm quá dài / quá phức tạp: số là số dòng / số điểm. Check khác: số là số lần gặp trong file."""
    found, seen, size_key = {}, set(), None
    for line in output.replace("\\", "/").splitlines():
        m = re.match(r"(.+?):(\d+):\d+: warning: (.+) \[([\w.,-]+)\]$", line)
        lines = re.search(r"note: (\d+) lines including", line)
        if m and line not in seen:  # một header được nhiều file include nên bị báo lặp
            seen.add(line)
            path, lineno, message, check = m.groups()
            path = path.removeprefix(root)
            place = f"{path}:{lineno}: {message}"
            name = re.search(r"function '([^']+)'", message)
            score = re.search(r"cognitive complexity of (\d+)", message)
            if check == "readability-function-size":
                size_key = (f"{path}:{name[1]} {check}", place)
            elif score:
                key = f"{path}:{name[1]} {check}"
                found[key] = max(found.get(key, (0, [])), (int(score[1]), [place]))
            else:
                count, places = found.get(f"{path} {check}", (0, []))
                found[f"{path} {check}"] = (count + 1, places + [place])
        elif lines and size_key:
            key, place = size_key
            found[key] = max(found.get(key, (0, [])), (int(lines[1]), [place]))
            size_key = None
    return found


# ---- Host test ----

def gate_host(sanitize):
    build, compiler, env = "build-host", ("gcc", "g++"), tool_env()
    if sanitize and os.path.isfile(os.path.join(CLANG64_BIN, "clang.exe")):
        build, env = "build-host-asan", tool_env(CLANG64_BIN)  # DLL của ASan nằm ở đây
        compiler = [os.path.join(CLANG64_BIN, exe).replace("\\", "/") for exe in ("clang.exe", "clang++.exe")]
    elif sanitize:
        build = "build-host-ubsan"
        print(f"CẢNH BÁO: không có {CLANG64_BIN}\\clang.exe, dùng GCC và chỉ bắt undefined behavior.\n"
              "  Vì sao: GCC của MinGW không có AddressSanitizer, nên đọc/ghi ngoài mảng sẽ KHÔNG bị bắt.\n"
              "  Cách sửa: trong MSYS2 chạy pacman -S mingw-w64-clang-x86_64-clang mingw-w64-clang-x86_64-compiler-rt")
    steps = [
        ["cmake", "-S", "test/host", "-B", build, "-G", "Ninja", f"-DCMAKE_C_COMPILER={compiler[0]}",
         f"-DCMAKE_CXX_COMPILER={compiler[1]}", f"-DINK_SANITIZE={'ON' if sanitize else 'OFF'}"],
        ["cmake", "--build", build, "-j", str(JOBS)],
        ["ctest", "--test-dir", build, "-j", str(JOBS), "--output-on-failure"],
    ]
    for cmd in steps:
        r = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace")
        if r.returncode != 0:
            print(r.stdout[-6000:] + r.stderr[-3000:])
            return fail(f"host test ({build}) dừng ở: {' '.join(cmd[:2])}",
                        "logic trong components/core/ sai, hoặc đọc/ghi sai bộ nhớ." if sanitize else
                        "logic trong components/core/ không còn đúng với test.",
                        "tìm dòng 'ERROR: AddressSanitizer', 'runtime error:' hoặc ':FAIL:' ở trên, sửa code tại file:dòng đó."
                        " Test chết mà không in gì là UBSan trap của GCC: chạy lại test đó trong gdb.")
    print(re.search(r".*tests passed.*", r.stdout)[0])
    return 0


# ---- Sau khi build firmware ----

def gate_stack(shrink):
    """Đọc file .su do -fstack-usage sinh cạnh mỗi .obj (ink_stack_usage() trong cmake/ink.cmake)."""
    root = ROOT.replace("\\", "/") + "/"
    reports = glob.glob(os.path.join(ROOT, "build/esp-idf/ink_*/**/*.su"), recursive=True)
    if not reports:
        return fail("không có file .su trong build/", "không biết stack frame của hàm nào.",
                    "build firmware trước: python tools/build_all.py")
    found = {}
    for report in reports:
        with open(report, encoding="utf-8") as f:
            for line in f:
                m = re.match(r"(.+?):(\d+):\d+:(.+)\t(\d+)\t", line.replace("\\", "/"))
                if not m or int(m[4]) <= STACK_LIMIT or "/third_party/" in m[1] or not os.path.isfile(m[1]):
                    continue
                path, size = m[1].removeprefix(root), int(m[4])
                found[f"{path}:{m[3]}"] = (size, [f"{path}:{m[2]}: frame {size} byte (giới hạn {STACK_LIMIT})"])
    return check_debt("stack", found, shrink)


def gate_diram(accept):
    r = subprocess.run([sys.executable, "-m", "esp_idf_size", "--format", "json2", "build/inkflash.map"], cwd=ROOT,
                       capture_output=True, text=True, encoding="utf-8")
    if r.returncode != 0:
        print(r.stderr[-2000:])
        return fail("không đọc được build/inkflash.map", "không biết firmware dùng bao nhiêu DIRAM.",
                    "build firmware trước, và chạy trong terminal ESP-IDF (module esp_idf_size nằm trong venv của nó).")
    used = next(region["used"] for region in json.loads(r.stdout)["layout"] if region["name"] == "DIRAM")
    data = load_debt()
    base = data["diram_bytes"]
    if accept:
        data["diram_bytes"] = used
        save_debt(data)
    elif used > base + DIRAM_SLACK:
        return fail(f"DIRAM dùng {used} byte, tăng {used - base} so với mốc {base} (cho phép {DIRAM_SLACK})",
                    "DIRAM là RAM trong chip, chung cho biến tĩnh, stack và heap; hết thì cấp phát lỗi lúc chạy.",
                    "xem khối nào tăng bằng `idf.py size-components`; nếu tăng có chủ ý thì người làm chạy "
                    "python tools/gate.py diram --accept")
    print(f"diram: {used} byte, mốc {base}{' -> ' + str(used) if accept else ''}.")
    return 0


# ---- Stop hook của Claude Code ----

def stop_hook(command):
    """Claude Code chỉ chặn khi hook thoát với mã 2, và đưa stderr cho Claude đọc. stop_hook_active nghĩa là Claude đang
    sửa theo lần chặn trước: cho dừng, nếu không sẽ lặp mãi."""
    if json.load(sys.stdin).get("stop_hook_active"):
        return 0
    r = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
    if r.returncode == 0:
        return 0
    print(r.stdout + r.stderr, file=sys.stderr)
    return 2


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stderr.reconfigure(encoding="utf-8")
    gate, args = (sys.argv[1:2] or [""])[0], sys.argv[2:]
    gates = {
        "tidy": lambda: gate_tidy("--shrink" in args),
        "host": lambda: gate_host(sanitize=False),
        "host-asan": lambda: gate_host(sanitize=True),
        "stack": lambda: gate_stack("--shrink" in args),
        "diram": lambda: gate_diram("--accept" in args),
        "stop-hook": lambda: stop_hook(args),
    }
    if gate not in gates:
        print(__doc__)
        return 2
    return gates[gate]()


if __name__ == "__main__":
    sys.exit(main())
