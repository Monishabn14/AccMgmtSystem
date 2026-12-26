import math
import os
import subprocess
from PIL import Image, ImageDraw, ImageFont

W, H = 1280, 720
FPS = 15
AUDIO_PATH = "ElevenLabs_2026-12-26T11_21_10_Bella - Professional, Bright, Warm_pre_s50_sim75_v4.mp3"
OUT_PATH = "AccMgmtSystem_explainer.mp4"
TOTAL_DUR = 165.2

# Colors matching meetingmind_explainer.mp4 dark tech style
BG = (11, 17, 32)
GRID = (20, 30, 51)
CARD_BG = (17, 25, 45)
CARD_DIM = (14, 20, 36)
BORDER_DIM = (35, 49, 78)
BORDER_HI = (56, 139, 253)
ACCENT_BLUE = (59, 130, 246)
ACCENT_CYAN = (34, 211, 238)
ACCENT_GREEN = (16, 185, 129)
ACCENT_RED = (239, 68, 68)
TEXT_WHITE = (241, 245, 249)
TEXT_MUTED = (148, 163, 184)
TEXT_DIM = (82, 96, 122)

def load_font(names, size):
    for name in names:
        try:
            return ImageFont.truetype(name, size)
        except Exception:
            pass
    return ImageFont.load_default()

F_HERO = load_font(["C:/Windows/Fonts/segoeuib.ttf", "C:/Windows/Fonts/arialbd.ttf"], 48)
F_H1 = load_font(["C:/Windows/Fonts/segoeuib.ttf", "C:/Windows/Fonts/arialbd.ttf"], 30)
F_H2 = load_font(["C:/Windows/Fonts/segoeuib.ttf", "C:/Windows/Fonts/arialbd.ttf"], 20)
F_BODY = load_font(["C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf"], 17)
F_SMALL = load_font(["C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf"], 14)
F_BADGE = load_font(["C:/Windows/Fonts/segoeuib.ttf", "C:/Windows/Fonts/arialbd.ttf"], 13)
F_CODE = load_font(["C:/Windows/Fonts/consola.ttf", "C:/Windows/Fonts/cour.ttf"], 15)
F_CAP = load_font(["C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf"], 18)

# Preload screenshots
SCREENS = {}
for fname in [
    "01_dashboard.png",
    "02_deposit.png",
    "03_transfer_ready.png",
    "04_transfer_done.png",
    "05_new_account_dialog.png",
    "06_account_created.png",
    "07_overdraft_error.png",
]:
    p = os.path.join("video_assets", "screens", fname)
    SCREENS[fname] = Image.open(p).convert("RGB")

# Captions synced to the ElevenLabs MP3
CAPTIONS = [
    (0.0, 6.0, "Meet Account Management System, a native desktop banking app built with C++17 and FLTK 1.4"),
    (6.0, 13.5, "that delivers exact financial logic and a clean, user-friendly interface."),
    (13.5, 22.0, "First, it manages the full account lifecycle: create Checking or Savings accounts with opening deposits,"),
    (22.0, 29.0, "filter accounts live by number, name, or type, and safely close zero-balance accounts."),
    (29.0, 36.5, "Second, it handles deposits and withdrawals with strict currency validation,"),
    (36.5, 44.0, "quick-amount presets for $50, $100, and $500, custom notes, and overdraft protection."),
    (44.0, 54.5, "Third, it performs atomic fund transfers, updating both balances with Transfer Out and Transfer In entries."),
    (54.5, 63.0, "Fourth, it maintains a newest-first transaction history and automatically persists all state to disk."),
    (63.0, 72.0, "Under the hood, MainWindow.cpp dispatches user actions to BankManager.cpp,"),
    (72.0, 80.5, "which coordinates account state, logging, and pipe-delimited persistence in bank_data.db,"),
    (80.5, 88.0, "while Account.cpp handles exact integer-cent arithmetic, currency parsing, and timestamps."),
    (88.0, 96.5, "The core engine relies on deterministic rules: 64-bit integer cents eliminate rounding errors,"),
    (96.5, 105.0, "parseCurrencyInput rejects negatives, extra decimals, and amounts above $1 billion,"),
    (105.0, 114.0, "withdrawals and transfers block overdrafts, and closeAccount enforces a zero-balance guard."),
    (114.0, 121.0, "Getting started takes just two commands with g++ to run the unit test suite in test_bank.exe"),
    (121.0, 128.0, "and build the standalone AccMgmtSystem.exe desktop binary."),
    (128.0, 136.5, "In the live app, the workspace shows total holdings, a searchable directory, and a real-time balance card."),
    (136.5, 143.5, "Users can open the modal New Account dialog to onboard a customer,"),
    (143.5, 151.0, "use Deposit & Withdraw with preset buttons and instant green or red status-bar feedback,"),
    (151.0, 159.0, "switch to Transfer Funds to move money, and inspect every entry in Transaction History—"),
    (159.0, 165.2, "all backed by automated unit tests and persistent local storage."),
]

def create_base_canvas():
    img = Image.new("RGB", (W, H), BG)
    draw = ImageDraw.Draw(img)
    for x in range(0, W, 40):
        draw.line([(x, 0), (x, H)], fill=GRID, width=1)
    for y in range(0, H, 40):
        draw.line([(0, y), (W, y)], fill=GRID, width=1)
    return img

BASE_CANVAS = create_base_canvas()

def wrap_text(draw, text, font, max_w):
    words = text.split()
    lines, cur = [], ""
    for w in words:
        test = (cur + " " + w).strip()
        if draw.textlength(test, font=font) <= max_w:
            cur = test
        else:
            if cur:
                lines.append(cur)
            cur = w
    if cur:
        lines.append(cur)
    return lines

def draw_rounded_card(draw, box, fill, outline, radius=12, width=2):
    draw.rounded_rectangle(box, radius=radius, fill=fill, outline=outline, width=width)

def draw_section_header(draw, title, subtitle):
    draw.rectangle([48, 36, 53, 72], fill=ACCENT_BLUE)
    draw.text((66, 34), title, font=F_H1, fill=TEXT_WHITE)
    draw.text((66, 72), subtitle, font=F_BODY, fill=TEXT_MUTED)

def draw_caption(draw, t):
    cap = ""
    for s, e, txt in CAPTIONS:
        if s <= t < e:
            cap = txt
            break
    if not cap:
        return
    lines = wrap_text(draw, cap, F_CAP, 960)
    lh = 24
    box_h = 20 + len(lines) * lh
    max_lw = max(draw.textlength(l, font=F_CAP) for l in lines)
    box_w = int(max_lw + 48)
    x0 = (W - box_w) // 2
    y0 = H - box_h - 22
    draw_rounded_card(draw, [x0, y0, x0 + box_w, y0 + box_h], fill=(15, 23, 42), outline=(51, 65, 85), radius=10, width=1)
    for i, l in enumerate(lines):
        lw = draw.textlength(l, font=F_CAP)
        draw.text(((W - lw) // 2, y0 + 10 + i * lh), l, font=F_CAP, fill=TEXT_WHITE)

def draw_bank_icon(draw, cx, cy, r=36):
    draw.ellipse([cx - r, cy - r, cx + r, cy + r], fill=(23, 37, 84), outline=ACCENT_BLUE, width=2)
    # Simple bank pillars icon
    draw.polygon([(cx, cy - 18), (cx - 20, cy - 6), (cx + 20, cy - 6)], fill=ACCENT_CYAN)
    for px in (-12, 0, 12):
        draw.rectangle([cx + px - 3, cy - 4, cx + px + 3, cy + 12], fill=TEXT_WHITE)
    draw.rectangle([cx - 20, cy + 13, cx + 20, cy + 17], fill=ACCENT_CYAN)

def render_hero(img, draw, t, is_outro=False):
    draw_bank_icon(draw, W // 2, 185, 42)
    title = "Account Management System"
    tw = draw.textlength(title, font=F_HERO)
    draw.text(((W - tw) // 2, 248), title, font=F_HERO, fill=TEXT_WHITE)

    sub = "Native Desktop Banking Application • C++17 & FLTK 1.4"
    sw = draw.textlength(sub, font=F_H2)
    draw.text(((W - sw) // 2, 314), sub, font=F_H2, fill=TEXT_MUTED)

    pills = ["C++17", "FLTK 1.4", "64-Bit Integer Cents", "File Persistence", "Unit Tested"]
    if not is_outro:
        visible_n = min(len(pills), max(0, int((t - 1.5) / 1.4) + 1))
    else:
        visible_n = len(pills)

    pill_widths = [int(draw.textlength(p, font=F_SMALL) + 32) for p in pills[:visible_n]]
    total_w = sum(pill_widths) + max(0, len(pill_widths) - 1) * 14
    px = (W - total_w) // 2
    py = 376
    for p, pw in zip(pills[:visible_n], pill_widths):
        draw_rounded_card(draw, [px, py, px + pw, py + 34], fill=CARD_BG, outline=BORDER_HI, radius=17, width=1)
        draw.text((px + 16, py + 8), p, font=F_SMALL, fill=ACCENT_CYAN)
        px += pw + 14

    if is_outro:
        cmd = "build\\AccMgmtSystem.exe  •  data\\bank_data.db"
        cw = draw.textlength(cmd, font=F_CODE)
        draw_rounded_card(draw, [(W - cw) // 2 - 20, 444, (W + cw) // 2 + 20, 480], fill=CARD_BG, outline=BORDER_DIM, radius=8, width=1)
        draw.text(((W - cw) // 2, 453), cmd, font=F_CODE, fill=ACCENT_GREEN)

def render_what_it_does(draw, t):
    draw_section_header(draw, "What it does", "Four core capabilities powering desktop account & ledger management.")
    cards = [
        ("01", "Account Lifecycle", "Create Checking or Savings accounts with opening deposits, filter live by number, name, or type, and safely close zero-balance accounts.", 13.5, 29.0),
        ("02", "Deposit & Withdrawal", "Validated currency input, one-click $50 / $100 / $500 presets, custom notes, and built-in overdraft protection.", 29.0, 44.0),
        ("03", "Atomic Fund Transfers", "Move funds between accounts atomically, updating both balances while logging paired Transfer Out and Transfer In entries.", 44.0, 54.5),
        ("04", "Ledger & Persistence", "Newest-first transaction history per account with automatic pipe-delimited persistence to data/bank_data.db.", 54.5, 63.0),
    ]
    coords = [(64, 130, 624, 345), (656, 130, 1216, 345), (64, 370, 624, 585), (656, 370, 1216, 585)]
    for (num, title, desc, s, e), (x0, y0, x1, y1) in zip(cards, coords):
        active = s <= t < e
        unlocked = t >= s
        fill = CARD_BG if active else (CARD_DIM if unlocked else (12, 18, 32))
        outline = BORDER_HI if active else (BORDER_DIM if unlocked else (24, 34, 56))
        draw_rounded_card(draw, [x0, y0, x1, y1], fill=fill, outline=outline, radius=14, width=2 if active else 1)

        badge_col = ACCENT_BLUE if active else (51, 65, 85)
        draw_rounded_card(draw, [x0 + 24, y0 + 24, x0 + 60, y0 + 50], fill=badge_col, outline=badge_col, radius=6, width=1)
        draw.text((x0 + 33, y0 + 29), num, font=F_BADGE, fill=TEXT_WHITE if unlocked else TEXT_DIM)
        draw.text((x0 + 74, y0 + 24), title, font=F_H2, fill=TEXT_WHITE if unlocked else TEXT_DIM)

        lines = wrap_text(draw, desc, F_BODY, (x1 - x0) - 48)
        for i, line in enumerate(lines):
            draw.text((x0 + 24, y0 + 72 + i * 26), line, font=F_BODY, fill=TEXT_MUTED if unlocked else TEXT_DIM)

def render_architecture(draw, t):
    draw_section_header(draw, "Architecture", "Modular C++17 architecture separating FLTK GUI, banking logic, and storage.")
    nodes = [
        ("MainWindow.cpp", "FLTK 1.4 Desktop UI\nSearch, Tabs, Modal Dialog", 64, 170, 320, 330, 63.0),
        ("BankManager.cpp", "Core Banking Engine\nAccounts, Transfers, Guards", 365, 170, 625, 330, 70.0),
        ("Account.cpp", "Currency & Time Utils\n64-bit Cents, Parser", 670, 170, 925, 330, 78.0),
        ("data/bank_data.db", "Local Persistence\nAMS_V1 Escaped Records", 970, 170, 1216, 330, 74.0),
    ]
    for i, (title, sub, x0, y0, x1, y1, start_t) in enumerate(nodes):
        active = t >= start_t
        draw_rounded_card(draw, [x0, y0, x1, y1], fill=CARD_BG if active else CARD_DIM,
                          outline=BORDER_HI if active else BORDER_DIM, radius=12, width=2 if active else 1)
        draw.text((x0 + 18, y0 + 24), title, font=F_CODE, fill=ACCENT_CYAN if active else TEXT_DIM)
        for j, line in enumerate(sub.split("\n")):
            draw.text((x0 + 18, y0 + 62 + j * 24), line, font=F_SMALL, fill=TEXT_MUTED if active else TEXT_DIM)
        if i < len(nodes) - 1:
            ax0, ax1, ay = x1 + 4, nodes[i + 1][2] - 4, (y0 + y1) // 2
            col = ACCENT_BLUE if t >= nodes[i + 1][6] else BORDER_DIM
            draw.line([(ax0, ay), (ax1, ay)], fill=col, width=3)
            draw.polygon([(ax1, ay), (ax1 - 9, ay - 6), (ax1 - 9, ay + 6)], fill=col)

    # Bottom unit test bar
    test_active = t >= 82.0
    draw_rounded_card(draw, [64, 385, 1216, 515], fill=CARD_BG if test_active else CARD_DIM,
                      outline=ACCENT_GREEN if test_active else BORDER_DIM, radius=12, width=2 if test_active else 1)
    draw.text((88, 405), "tests/test_bank.cpp  —  Automated Verification Suite", font=F_H2, fill=ACCENT_GREEN if test_active else TEXT_DIM)
    draw.text((88, 442), "Verifies parseCurrencyInput(), formatCurrency(), account lifecycle, overdraft & closure guards, atomic transfers, and file round-trips.", font=F_BODY, fill=TEXT_MUTED if test_active else TEXT_DIM)

def render_rules(draw, t):
    draw_section_header(draw, "Core Logic & Validation Rules", "Deterministic safeguards protecting every balance mutation.")
    rules = [
        ("64-BIT CENTS", "long long balanceCents", "Stores all balances in integer cents to eliminate floating-point rounding drift.", 88.0, 96.5),
        ("INPUT PARSER", "parseCurrencyInput(str, outCents)", "Rejects negative values, >2 decimal places, and amounts above $1,000,000,000.00.", 96.5, 105.0),
        ("OVERDRAFT GUARD", "if (amountCents > acc->balanceCents) return false;", "Withdrawals and transfers validate available funds before mutating any state.", 105.0, 110.0),
        ("CLOSURE GUARD", "if (acc.balanceCents != 0) return false;", "Prevents closing an account until its remaining balance is withdrawn or transferred.", 110.0, 114.0),
    ]
    for i, (tag, code, desc, s, e) in enumerate(rules):
        y0 = 132 + i * 116
        y1 = y0 + 96
        active = s <= t < e
        unlocked = t >= s
        draw_rounded_card(draw, [64, y0, 1216, y1], fill=CARD_BG if active else CARD_DIM,
                          outline=BORDER_HI if active else BORDER_DIM, radius=12, width=2 if active else 1)
        draw_rounded_card(draw, [84, y0 + 28, 250, y0 + 62], fill=(23, 37, 84) if active else (24, 34, 56),
                          outline=BORDER_HI if active else BORDER_DIM, radius=8, width=1)
        draw.text((98, y0 + 36), tag, font=F_BADGE, fill=ACCENT_CYAN if unlocked else TEXT_DIM)
        draw.text((274, y0 + 18), code, font=F_CODE, fill=TEXT_WHITE if unlocked else TEXT_DIM)
        draw.text((274, y0 + 48), desc, font=F_BODY, fill=TEXT_MUTED if unlocked else TEXT_DIM)

def render_getting_started(draw, t):
    draw_section_header(draw, "Getting Started", "Compile the unit tests and standalone FLTK desktop binary with g++.")
    draw_rounded_card(draw, [64, 130, 1216, 560], fill=(13, 19, 33), outline=BORDER_DIM, radius=12, width=1)
    draw.rectangle([64, 130, 1216, 168], fill=(21, 30, 50))
    for cx, col in [(90, (239, 68, 68)), (112, (245, 158, 11)), (134, (16, 185, 129))]:
        draw.ellipse([cx - 6, 143, cx + 6, 155], fill=col)
    draw.text((160, 140), "powershell — AccMgmtSystem", font=F_SMALL, fill=TEXT_MUTED)

    lines = [
        (114.5, "# 1. Compile and run the unit test suite", TEXT_MUTED),
        (115.5, "g++ -std=c++17 -O2 -Iinclude src/Account.cpp src/BankManager.cpp tests/test_bank.cpp -o build/test_bank.exe", ACCENT_CYAN),
        (117.5, ".\\build\\test_bank.exe", TEXT_WHITE),
        (119.0, "All BankManager unit tests passed successfully!", ACCENT_GREEN),
        (121.0, "", TEXT_WHITE),
        (121.5, "# 2. Compile and launch the standalone FLTK desktop GUI", TEXT_MUTED),
        (122.5, "g++ -std=c++17 -O2 -Iinclude -Ithird_party/fltk/ucrt64/include src/*.cpp -o build/AccMgmtSystem.exe -lfltk -mwindows", ACCENT_CYAN),
        (125.0, ".\\build\\AccMgmtSystem.exe", TEXT_WHITE),
    ]
    y = 196
    for show_t, txt, col in lines:
        if t >= show_t:
            draw.text((92, y), txt, font=F_CODE, fill=col)
        y += 38

def paste_screen(img, draw, key, box, label, border_col=BORDER_HI):
    x0, y0, x1, y1 = box
    draw_rounded_card(draw, [x0 - 4, y0 - 30, x1 + 4, y1 + 4], fill=CARD_BG, outline=border_col, radius=10, width=2)
    draw.text((x0 + 8, y0 - 24), label, font=F_BADGE, fill=ACCENT_CYAN)
    sc = SCREENS[key]
    bw, bh = x1 - x0, y1 - y0
    sw, sh = sc.size
    scale = min(bw / sw, bh / sh)
    nw, nh = int(sw * scale), int(sh * scale)
    resized = sc.resize((nw, nh), Image.Resampling.LANCZOS)
    ox = x0 + (bw - nw) // 2
    oy = y0 + (bh - nh) // 2
    img.paste(resized, (ox, oy))

def render_live_ui(img, draw, t):
    if t < 136.5:
        draw_section_header(draw, "Live Desktop Interface — Main Workspace", "Real-time account directory, balance card, and total bank holdings.")
        paste_screen(img, draw, "01_dashboard.png", (160, 145, 1120, 610), "AccMgmtSystem.exe — Main Dashboard")
    elif t < 143.5:
        draw_section_header(draw, "Live Desktop Interface — New Account Onboarding", "Modal dialog creates Checking or Savings accounts with opening deposits.")
        paste_screen(img, draw, "05_new_account_dialog.png", (70, 210, 480, 520), "Modal: Create New Account")
        paste_screen(img, draw, "06_account_created.png", (510, 145, 1215, 610), "ACC-1004 Added & Persisted")
    elif t < 151.0:
        draw_section_header(draw, "Live Desktop Interface — Deposit, Withdraw & Guards", "Quick presets ($50, $100, $500) and instant status-bar feedback.")
        paste_screen(img, draw, "02_deposit.png", (60, 155, 625, 590), "Deposit +$500.00 (Green Status)")
        paste_screen(img, draw, "07_overdraft_error.png", (655, 155, 1220, 590), "Overdraft Blocked (Red Status)", border_col=ACCENT_RED)
    else:
        draw_section_header(draw, "Live Desktop Interface — Transfers & Ledger", "Atomic fund transfers with newest-first Transaction History.")
        paste_screen(img, draw, "03_transfer_ready.png", (60, 155, 625, 590), "Transfer Funds Tab ($250.00)")
        paste_screen(img, draw, "04_transfer_done.png", (655, 155, 1220, 590), "Atomic Update + Ledger Entry")

def render_frame(t):
    img = BASE_CANVAS.copy()
    draw = ImageDraw.Draw(img)
    if t < 13.5:
        render_hero(img, draw, t, is_outro=False)
    elif t < 63.0:
        render_what_it_does(draw, t)
    elif t < 88.0:
        render_architecture(draw, t)
    elif t < 114.0:
        render_rules(draw, t)
    elif t < 128.0:
        render_getting_started(draw, t)
    elif t < 161.0:
        render_live_ui(img, draw, t)
    else:
        render_hero(img, draw, t, is_outro=True)
    draw_caption(draw, t)
    return img

def main():
    total_frames = int(math.ceil(TOTAL_DUR * FPS))
    cmd = [
        "ffmpeg", "-y",
        "-f", "rawvideo",
        "-vcodec", "rawvideo",
        "-s", f"{W}x{H}",
        "-pix_fmt", "rgb24",
        "-r", str(FPS),
        "-i", "-",
        "-i", AUDIO_PATH,
        "-c:v", "libx264",
        "-preset", "slow",
        "-crf", "24",
        "-pix_fmt", "yuv420p",
        "-c:a", "aac",
        "-b:a", "128k",
        "-shortest",
        "-movflags", "+faststart",
        OUT_PATH,
    ]
    proc = subprocess.Popen(cmd, stdin=subprocess.PIPE)
    for i in range(total_frames):
        t = i / FPS
        frame = render_frame(t)
        proc.stdin.write(frame.tobytes())
    proc.stdin.close()
    ret = proc.wait()
    if ret != 0:
        raise RuntimeError(f"ffmpeg exited with code {ret}")
    size_mb = os.path.getsize(OUT_PATH) / (1024 * 1024)
    print(f"Generated {OUT_PATH} ({size_mb:.2f} MB)")

if __name__ == "__main__":
    main()
