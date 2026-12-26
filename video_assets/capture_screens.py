import ctypes
from ctypes import wintypes
import subprocess
import time
import os
from PIL import Image, ImageGrab

user32 = ctypes.windll.user32
gdi32 = ctypes.windll.gdi32
try:
    ctypes.windll.shcore.SetProcessDpiAwareness(2)
except Exception:
    user32.SetProcessDPIAware()

EnumWindowsProc = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)

def find_window_by_pid(pid, title_substr=""):
    result = []
    def cb(hwnd, lparam):
        if not user32.IsWindowVisible(hwnd):
            return True
        lpdw_pid = wintypes.DWORD()
        user32.GetWindowThreadProcessId(hwnd, ctypes.byref(lpdw_pid))
        if lpdw_pid.value == pid:
            length = user32.GetWindowTextLengthW(hwnd)
            buf = ctypes.create_unicode_buffer(length + 1)
            user32.GetWindowTextW(hwnd, buf, length + 1)
            if not title_substr or title_substr in buf.value:
                result.append((hwnd, buf.value))
        return True
    user32.EnumWindows(EnumWindowsProc(cb), 0)
    return result

def capture_hwnd(hwnd, out_path):
    user32.SetForegroundWindow(hwnd)
    time.sleep(0.35)
    rect = wintypes.RECT()
    user32.GetWindowRect(hwnd, ctypes.byref(rect))
    w = rect.right - rect.left
    h = rect.bottom - rect.top
    if w <= 0 or h <= 0:
        return False
    # Try PrintWindow first (captures even if occluded)
    hwndDC = user32.GetWindowDC(hwnd)
    mfcDC = gdi32.CreateCompatibleDC(hwndDC)
    saveBitMap = gdi32.CreateCompatibleBitmap(hwndDC, w, h)
    gdi32.SelectObject(mfcDC, saveBitMap)
    # PW_RENDERFULLCONTENT = 2
    ok = user32.PrintWindow(hwnd, mfcDC, 2)
    if not ok:
        ok = user32.PrintWindow(hwnd, mfcDC, 0)

    class BITMAPINFOHEADER(ctypes.Structure):
        _fields_ = [
            ("biSize", wintypes.DWORD),
            ("biWidth", wintypes.LONG),
            ("biHeight", wintypes.LONG),
            ("biPlanes", wintypes.WORD),
            ("biBitCount", wintypes.WORD),
            ("biCompression", wintypes.DWORD),
            ("biSizeImage", wintypes.DWORD),
            ("biXPelsPerMeter", wintypes.LONG),
            ("biYPelsPerMeter", wintypes.LONG),
            ("biClrUsed", wintypes.DWORD),
            ("biClrImportant", wintypes.DWORD),
        ]

    bmi = BITMAPINFOHEADER()
    bmi.biSize = ctypes.sizeof(BITMAPINFOHEADER)
    bmi.biWidth = w
    bmi.biHeight = -h
    bmi.biPlanes = 1
    bmi.biBitCount = 32
    bmi.biCompression = 0

    buf = ctypes.create_string_buffer(w * h * 4)
    gdi32.GetDIBits(mfcDC, saveBitMap, 0, h, buf, ctypes.byref(bmi), 0)

    gdi32.DeleteObject(saveBitMap)
    gdi32.DeleteDC(mfcDC)
    user32.ReleaseDC(hwnd, hwndDC)

    img = Image.frombuffer("RGBA", (w, h), buf, "raw", "BGRA", 0, 1).convert("RGB")
    img.save(out_path)
    return True

def click_rel(hwnd, rx, ry):
    # Map logical 980x660 client coordinates to actual physical client coordinates
    rect = wintypes.RECT()
    user32.GetClientRect(hwnd, ctypes.byref(rect))
    pt = wintypes.POINT(0, 0)
    user32.ClientToScreen(hwnd, ctypes.byref(pt))
    scale_x = rect.right / 980.0 if rect.right > 600 else rect.right / 400.0
    scale_y = rect.bottom / 660.0 if rect.bottom > 400 else rect.bottom / 240.0
    x = pt.x + int(rx * scale_x)
    y = pt.y + int(ry * scale_y)
    user32.SetCursorPos(x, y)
    time.sleep(0.05)
    user32.mouse_event(0x0002, 0, 0, 0, 0) # LEFTDOWN
    time.sleep(0.05)
    user32.mouse_event(0x0004, 0, 0, 0, 0) # LEFTUP
    time.sleep(0.2)

def type_text(text):
    VK_SHIFT = 0x10
    for ch in text:
        vk = user32.VkKeyScanW(ord(ch))
        code = vk & 0xFF
        shift = (vk >> 8) & 1
        if shift:
            user32.keybd_event(VK_SHIFT, 0, 0, 0)
        user32.keybd_event(code, 0, 0, 0)
        user32.keybd_event(code, 0, 2, 0)
        if shift:
            user32.keybd_event(VK_SHIFT, 0, 2, 0)
        time.sleep(0.02)

os.makedirs("video_assets/screens", exist_ok=True)
proc = subprocess.Popen(["build/AccMgmtSystem.exe"])
try:
    hwnd = None
    for _ in range(30):
        wins = find_window_by_pid(proc.pid, "Account Management System")
        if wins:
            hwnd = wins[0][0]
            break
        time.sleep(0.2)
    if not hwnd:
        raise RuntimeError("Could not find AccMgmtSystem window")

    time.sleep(0.5)
    # 1. Main dashboard (default selected account ACC-1001)
    capture_hwnd(hwnd, "video_assets/screens/01_dashboard.png")

    # 2. Click $500 preset (x=722+30=752, y=218+16=234), type note (x=500, y=278), click Deposit (x=870, y=235)
    click_rel(hwnd, 752, 234)
    click_rel(hwnd, 500, 278)
    type_text("Client retainer")
    click_rel(hwnd, 870, 235)
    time.sleep(0.2)
    capture_hwnd(hwnd, "video_assets/screens/02_deposit.png")

    # 3. Click Transfer Funds tab (around x=535, y=189)
    click_rel(hwnd, 535, 189)
    time.sleep(0.2)
    # Enter transfer amount (x=500, y=278) and note (x=700, y=278)
    click_rel(hwnd, 500, 278)
    type_text("250.00")
    click_rel(hwnd, 700, 278)
    type_text("Savings allocation")
    capture_hwnd(hwnd, "video_assets/screens/03_transfer_ready.png")

    # Click Transfer Funds button (x=873, y=256)
    click_rel(hwnd, 873, 256)
    time.sleep(0.2)
    capture_hwnd(hwnd, "video_assets/screens/04_transfer_done.png")

    # 4. Open + New Account dialog (x=88, y=588)
    click_rel(hwnd, 88, 588)
    time.sleep(0.4)
    dlg_wins = find_window_by_pid(proc.pid, "Create New Account")
    if dlg_wins:
        dlg_hwnd = dlg_wins[0][0]
        click_rel(dlg_hwnd, 200, 39)
        type_text("Elena Rostova")
        click_rel(dlg_hwnd, 200, 127)
        # Select all and type 1500.00
        user32.keybd_event(0x11, 0, 0, 0) # Ctrl
        user32.keybd_event(0x41, 0, 0, 0) # A
        user32.keybd_event(0x41, 0, 2, 0)
        user32.keybd_event(0x11, 0, 2, 0)
        type_text("1500.00")
        capture_hwnd(dlg_hwnd, "video_assets/screens/05_new_account_dialog.png")
        # Also capture full main window with dialog or close dialog
        click_rel(dlg_hwnd, 196, 191) # Create button
        time.sleep(0.3)
        capture_hwnd(hwnd, "video_assets/screens/06_account_created.png")

    # 5. Demonstrate overdraft error on Deposit/Withdraw tab
    click_rel(hwnd, 410, 189) # Deposit/Withdraw tab
    time.sleep(0.2)
    click_rel(hwnd, 500, 234) # Amount input
    type_text("99999.00")
    click_rel(hwnd, 870, 277) # Withdraw button
    time.sleep(0.2)
    capture_hwnd(hwnd, "video_assets/screens/07_overdraft_error.png")

    print("Captured all screenshots successfully!")
finally:
    proc.terminate()
