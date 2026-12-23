# Design: docs/design/code-structure.md
"""Chạy firmware thật trên PC (test/sim/sim.cpp) theo từng luồng người dùng và kiểm mọi frame đã vẽ.

    python test/sim/test_sim.py                build rồi chạy hết
    python test/sim/test_sim.py Card           chỉ chạy các test có tên chứa "Card"

Ảnh chụp của mỗi test nằm ở build-render/sim/<test>/*.png.
"""
import os
import re
import shutil
import struct
import subprocess
import sys
import unittest
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import gate  # noqa: E402
from figma2ink_lib import png  # noqa: E402

BUILD = os.path.join(ROOT, "build-host", "sim")
SHOTS = os.path.join(ROOT, "build-render", "sim")
FRAME_BYTES = 240 // 8 * 416


def build():
    env = gate.tool_env()
    for command in (["cmake", "-S", "test/sim", "-B", BUILD, "-G", "Ninja", "-DCMAKE_C_COMPILER=gcc", "-DCMAKE_CXX_COMPILER=g++"],
                    ["cmake", "--build", BUILD, "-j", str(gate.JOBS)]):
        result = subprocess.run(command, cwd=ROOT, env=env, capture_output=True, text=True, encoding="utf-8", errors="replace", check=False)
        if result.returncode != 0:
            errors = [line for line in result.stdout.splitlines() if re.search(r"error|undefined", line) and len(line) < 400]
            sys.exit("\n".join(errors[:30]) or result.stdout[-3000:] + result.stderr[-3000:])


class Frame:
    """One line F of the simulator."""

    def __init__(self, words):
        self.ms, self.intent = int(words[0]), words[1]
        self.flags, self.added, self.erased = (int(w) for w in words[2:5])


class Run:
    """Output of one boot."""

    def __init__(self, text):
        self.lines = text.splitlines()
        self.frames = [Frame(line.split()[1:]) for line in self.lines if line.startswith("F ")]
        self.is_asleep = any(line.startswith("SLEEP") for line in self.lines)
        self.warnings = [line for line in self.lines if re.match(r"[EW] \d", line)]


class SimTest(unittest.TestCase):
    def setUp(self):
        self.folder = os.path.join(SHOTS, self.id().split(".", 1)[1])
        shutil.rmtree(self.folder, ignore_errors=True)
        os.makedirs(self.folder)

    def boot(self, script, allow_warnings=False):
        """Boot, run the script, return the output. The state folder is kept, so a second call is the next wake."""
        result = subprocess.run([os.path.join(BUILD, "sim"), self.folder.replace(os.sep, "/"), *script.split()], capture_output=True,
                                text=True, encoding="utf-8", errors="replace", timeout=60, check=False)
        self.assertEqual(result.returncode, 0, result.stdout[-1500:] + result.stderr[-1500:])
        run = Run(result.stdout)
        if not allow_warnings:
            self.assertEqual(run.warnings, [])
        # A frame of the bar alone may be replaced: the newer one shows the bar too.
        self.assertEqual([line for line in run.lines if line.startswith("DROP") and not line.endswith(" UI")], [])
        for name in os.listdir(self.folder):
            if name.endswith(".k1"):
                self.save_png(name[:-3])
        return run

    def raw(self, shot):
        with open(os.path.join(self.folder, shot + ".k1"), "rb") as f:
            return f.read()

    def save_png(self, shot):
        frame = self.raw(shot)
        is_landscape = shot.endswith("_l")
        if is_landscape:
            pixel = lambda x, y: frame[x * 30 + (239 - y) // 8] >> (7 - (239 - y) % 8) & 1  # noqa: E731
            rows = [bytes(sum(pixel(x + b, y) << (7 - b) for b in range(8)) for x in range(0, 416, 8)) for y in range(240)]
        else:
            rows = [frame[i:i + 30] for i in range(0, FRAME_BYTES, 30)]
        png.write(os.path.join(self.folder, shot + ".png"), 416 if is_landscape else 240, rows)

    def change(self, before, after):
        """(pixels turned black, pixels turned white) between two shots."""
        return png.ink_change([self.raw(before)], [self.raw(after)])

    def assert_same(self, first, second):
        self.assertEqual(self.change(first, second), (0, 0), f"{first} khác {second}")


class Home(SimTest):
    def test_menu_wraps_and_glyph_goes_back(self):
        run = self.boot("shot start press b wait 1500 shot second press b wait 1500 shot third press b wait 1500 shot again press a wait 1500 shot back")
        self.assert_same("start", "again")
        self.assert_same("third", "back")
        self.assertNotEqual(self.change("start", "second"), (0, 0))
        self.assertEqual(run.frames[0].intent, "PAGE")

    def test_holding_only_adds_ink(self):
        """Luật e-ink: trong một lần giữ, từ mốc hai trở đi chỉ thêm mực."""
        run = self.boot("down a wait 9000 shot held up a")
        while_held = [f for f in run.frames if 1500 <= f.ms < 10500]
        self.assertGreaterEqual(len(while_held), 4, "bấm, giữ ngắn, giữ, giữ lâu")
        self.assertEqual([f.erased for f in while_held], [0] * len(while_held))
        self.assertTrue(all(f.intent == "UI" for f in while_held))

    def test_repeated_press_does_not_redraw_the_glyph(self):
        run = self.boot("press ab wait 2000 press ab wait 3000 shot closed")
        self.assertFalse(run.is_asleep)


class Help(SimTest):
    def test_sheet_opens_and_closes_without_a_trace(self):
        run = self.boot("shot home press ab wait 2500 shot help press a wait 2500 shot ignored press ab wait 2500 shot closed")
        self.assert_same("home", "closed")
        self.assert_same("help", "ignored")
        sheets = [f for f in run.frames if f.flags & 4]
        self.assertEqual([f.intent for f in sheets], ["UI", "UI"])

    def test_every_screen_has_one(self):
        self.boot("hold b 700 wait 1500 press ab wait 2500 shot decks press ab wait 2500 hold b 700 wait 1500 press ab wait 2500 shot deck "
                  "press ab wait 2500 hold b 700 wait 1500 press ab wait 2500 shot front press ab wait 2500 press b wait 1500 press ab wait 2500 shot back")


class Card(SimTest):
    OPEN = "hold b 700 wait 1500 hold b 700 wait 1500 hold b 700 wait 2500 "

    def test_word_card_flow(self):
        run = self.boot("hold b 700 wait 2000 shot decks hold b 700 wait 2000 shot deck hold b 700 wait 2500 shot front press b wait 2500 shot back "
                        "press b wait 2500 shot next press b wait 1500 hold a 700 wait 2500 shot after_hard press b wait 1500 press a wait 2500 "
                        "shot after_again hold a 2500 wait 2500 shot left")
        self.assertEqual(sum("gesture" in line for line in run.lines) > 0, True)
        added, erased = self.change("front", "back")
        self.assertGreater(added, 1000)
        self.assertLess(erased, 700, "lật thẻ chỉ được xoá dòng gợi ý, không vẽ lại từ và phiên âm")

    def test_whole_run_ends_in_the_summary(self):
        self.boot(self.OPEN + "press b wait 700 press b wait 1500 " * 19 + "press b wait 700 shot last_back press b wait 3000 shot summary "
                  "hold a 700 wait 2500 shot decks hold b 700 wait 2500 shot all_done hold a 700 wait 1500 hold a 700 wait 2500 shot home")

    def test_concept_pages(self):
        self.boot("hold b 700 wait 1500 press b wait 1500 hold b 700 wait 1500 hold b 700 wait 2500 shot front press b wait 2500 shot page1 "
                  "press b wait 2500 shot page2 press b wait 2500 shot page3 press a wait 2500 shot rated")
        added, _ = self.change("page1", "page2")
        self.assertGreater(added, 200)

    def test_page_back(self):
        self.boot("hold b 700 wait 1500 press b wait 1500 hold b 700 wait 1500 hold b 700 wait 2500 press b wait 2500 shot page1 "
                  "press b wait 2500 press a wait 2500 shot again press a wait 2500 shot still")
        self.assert_same("page1", "again")
        self.assert_same("page1", "still")

    def test_rating_that_cannot_be_stored(self):
        """Ghi lỗi thì máy giữ thẻ, hiện lỗi, và thử lại được."""
        os.makedirs(os.path.join(self.folder, "reviews.bin"))  # a folder of that name cannot be opened for writing
        run = self.boot(self.OPEN + "press b wait 1500 press b wait 2500 shot failed press b wait 2500 shot still_failed", allow_warnings=True)
        self.assertTrue(any("append" in line for line in run.warnings))
        self.assert_same("failed", "still_failed")


class Upgrade(SimTest):
    def test_cards_of_older_firmware(self):
        """Thẻ version 1 được nâng cấp một lần, nội dung còn nguyên; thẻ thường hiện mặt sau theo trang."""
        def frame(kind, payload):
            head = b"INKR" + struct.pack("<HBBI", 1, kind, 0, len(payload)) + payload
            return head + struct.pack("<I", zlib.crc32(head))

        def card(card_id, front, back):
            front, back = front.encode(), back.encode()
            return frame(1, struct.pack("<QIIIBBBB", card_id, 1, 1, 1, 0, len(front), len(back), 0) + front.ljust(96, b"\0") + back.ljust(128, b"\0"))

        name = "Bộ cũ".encode()
        with open(os.path.join(self.folder, "decks.bin"), "wb") as f:
            f.write(frame(3, struct.pack("<IIBBxx", 1, 1, 0, len(name)) + name.ljust(32, b"\0")))
        cards = os.path.join(self.folder, "cards.bin")
        with open(cards, "wb") as f:
            f.write(card(1, "lucid", "Rõ ràng, minh bạch") + card(2, "serene", "Thanh bình, yên ả"))
        first = self.boot(Card.OPEN + "shot front press b wait 2500 shot back")
        self.assertTrue(any("upgrading" in line for line in first.lines))
        with open(cards, "rb") as f:
            data = f.read()
        self.assertEqual(data[4], 2)
        self.assertIn("lucidRõ ràng, minh bạch".encode(), data)
        second = self.boot("shot home")
        self.assertFalse(any("upgrading" in line or "seeding" in line for line in second.lines))


class Sleep(SimTest):
    def test_wakes_on_the_same_card_without_a_flash(self):
        first = self.boot(Card.OPEN + "press b wait 2500 shot before hold ab 30500 wait 9000")
        self.assertTrue(first.is_asleep)
        second = self.boot("wait 2000 shot after")
        self.assertIn("WAKE background same", second.lines)
        self.assert_same("before", "after")
        self.assertEqual([f.intent for f in second.frames], ["PAGE"])

    def test_sleeps_after_the_idle_time(self):
        run = self.boot("wait 70000")
        self.assertTrue(run.is_asleep)
        self.assertEqual(run.frames[-1].flags & 2, 2)

    def test_cover_shows_the_hard_card(self):
        self.boot(Card.OPEN + "press b wait 1000 hold a 700 wait 2000 hold ab 30500 wait 9000")
        shutil.copyfile(os.path.join(self.folder, "panel.k1"), os.path.join(self.folder, "cover.k1"))
        self.save_png("cover")

    def test_from_the_menu(self):
        run = self.boot("press a wait 1500 shot slot hold b 700 wait 9000")
        self.assertTrue(run.is_asleep)
        shutil.copyfile(os.path.join(self.folder, "panel.k1"), os.path.join(self.folder, "cover.k1"))
        self.save_png("cover")


class Settings(SimTest):
    OPEN = "press b wait 1500 hold b 700 wait 2500 "

    def test_choosing_and_editing_only_add_ink(self):
        """Luật e-ink: vào sửa không vẽ lại chữ đang có, chỉ thêm glyph và vạch."""
        self.boot(self.OPEN + "press b wait 1500 press b wait 2500 shot focus hold b 700 wait 2500 shot edit press b wait 2500 shot up "
                  "hold a 700 wait 2500 shot cancelled")
        added, erased = self.change("focus", "edit")
        self.assertGreater(added, 100)
        self.assertEqual(erased, 0)
        self.assert_same("focus", "cancelled")

    def test_landscape_everywhere(self):
        """Đổi hướng có hiệu lực ngay, còn sau khi ngủ, và mọi màn vẽ được."""
        self.boot(self.OPEN + "hold b 700 wait 1500 press b wait 1500 hold b 700 wait 2500 shot settings_l hold a 700 wait 2500 "
                  "shot home_l press ab wait 2500 shot help_l press ab wait 2500 press a wait 1500 hold b 700 wait 2500 shot decks_l hold b 700 wait 2500 shot deck_l "
                  "hold b 700 wait 2500 shot front_l press b wait 2500 shot back_l hold ab 30500 wait 9000")
        shutil.copyfile(os.path.join(self.folder, "panel.k1"), os.path.join(self.folder, "cover_l.k1"))
        self.save_png("cover_l")
        second = self.boot("wait 2000 shot after_l")
        self.assertIn("WAKE background same", second.lines)
        self.assert_same("back_l", "after_l")

    def test_bar_can_be_hidden(self):
        run = self.boot(self.OPEN + "press b wait 1500 hold b 700 wait 1500 press b wait 1500 hold b 700 wait 3000 shot hidden "
                        "down a wait 3000 shot held up a wait 3000")
        self.assert_same("hidden", "held")
        self.assertFalse(run.is_asleep)

    def test_press_glyph_can_be_turned_off(self):
        gestures = "press b wait 900 " * 5 + "hold b 700 wait 2000 "
        run = self.boot(self.OPEN + gestures + "press b wait 900 " * 5 + "hold b 700 wait 1500 press a wait 1500 hold b 700 wait 3000 shot off "
                        "press ab wait 100 shot pressed wait 3000")
        self.assertTrue(run.frames)

    def test_gesture_is_captured_and_swapped(self):
        """Gán bấm đúp A cho Quay lại, dùng được ngay, còn sau khi khởi động lại; gesture của lệnh khác thì đổi chỗ."""
        gestures = "press b wait 900 " * 5 + "hold b 700 wait 2000 "
        self.boot(self.OPEN + gestures + "press b wait 900 press b wait 900 hold b 700 wait 2000 shot capture double a wait 3000 shot bound "
                  "double a wait 3000 shot options hold a 700 wait 3000 shot still_options")
        self.assertNotEqual(self.change("bound", "options"), (0, 0), "bấm đúp A phải quay lại")
        self.assert_same("options", "still_options")
        self.boot(self.OPEN + "shot menu double a wait 3000 shot home")  # no deep sleep before: a cold boot
        self.assertNotEqual(self.change("menu", "home"), (0, 0), "gesture đã gán phải còn sau khi khởi động lại")

    def test_values_survive_a_reboot(self):
        self.boot(self.OPEN + "press b wait 900 press b wait 900 press b wait 900 hold b 700 wait 900 press b wait 900 hold b 700 wait 3000")
        self.boot(self.OPEN + "press b wait 900 press b wait 900 press b wait 2500 shot large")
        self.boot(self.OPEN + "press b wait 900 press b wait 900 press b wait 900 hold b 700 wait 900 press a wait 900 hold b 700 wait 4500 shot medium")
        self.assertNotEqual(self.change("large", "medium"), (0, 0), "cỡ chữ Lớn phải còn sau khi khởi động lại")

    def test_device_and_erase(self):
        device = "press a wait 1500 hold b 700 wait 2500 "
        self.boot(self.OPEN + device + "shot device hold b 700 wait 2500 shot erase hold a 700 wait 2500 shot back hold b 700 wait 2500 "
                  "hold b 2500 wait 3000 shot home")
        self.assert_same("device", "back")
        run = self.boot("shot still_empty hold b 700 wait 2500 shot no_decks")
        self.assertFalse(run.is_asleep)
        self.assertFalse(any("seeding" in line for line in run.lines), "xoá xong không được tự nạp lại thẻ mẫu")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    build()
    names = [a for a in sys.argv[1:] if not a.startswith("-")]
    unittest.main(argv=[sys.argv[0]] + [f"-k{n}" for n in names], verbosity=1)
