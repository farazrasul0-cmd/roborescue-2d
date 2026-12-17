"""Windows CI only. Exercise the packaged game's native title-bar commands."""
import ctypes as ct
from ctypes import wintypes as win
import os
import subprocess
import sys
import time


def wait_for(predicate, description):
    deadline = time.monotonic() + 20
    while time.monotonic() < deadline:
        result = predicate()
        if result:
            return result
        time.sleep(0.1)
    raise RuntimeError("Timed out waiting for " + description)


def verify(game):
    user = ct.WinDLL("user32", use_last_error=True)
    user.FindWindowW.restype = win.HWND
    user.FindWindowW.argtypes = (win.LPCWSTR, win.LPCWSTR)

    def find_game():
        if game.poll() is not None:
            raise RuntimeError("Game exited before window check")
        hwnd = win.HWND(user.FindWindowW(None, "RoboRescue"))
        pid = win.DWORD()
        user.GetWindowThreadProcessId(hwnd, ct.byref(pid))
        if pid.value == game.pid and user.IsWindowVisible(hwnd):
            return hwnd

    hwnd = wait_for(find_game, "RoboRescue window")
    style = user.GetWindowLongW(hwnd, -16)
    if not (style & 0x00010000 and style & 0x00040000):
        raise RuntimeError("Missing WS_MAXIMIZEBOX or WS_THICKFRAME")

    def size():
        rect = win.RECT()
        if not user.GetClientRect(hwnd, ct.byref(rect)):
            raise ct.WinError(ct.get_last_error())
        return rect.right, rect.bottom

    def command(code):
        if not user.PostMessageW(hwnd, 0x0112, code, 0):  # WM_SYSCOMMAND
            raise ct.WinError(ct.get_last_error())

    original = size()
    command(0xF030)  # SC_MAXIMIZE
    wait_for(lambda: user.IsZoomed(hwnd) and size() != original, "maximize")
    maximized = size()
    command(0xF120)  # SC_RESTORE
    wait_for(lambda: not user.IsZoomed(hwnd) and size() == original, "restore")
    print("Native window check", original, maximized, size(), flush=True)
    # Change the outer dimensions independently of the title-bar commands.
    outer = win.RECT()
    if not user.GetWindowRect(hwnd, ct.byref(outer)):
        raise ct.WinError(ct.get_last_error())
    width = outer.right - outer.left
    height = outer.bottom - outer.top
    for reduction in (80, 0):
        if not user.MoveWindow(hwnd, outer.left, outer.top, width-reduction, height, True):
            raise ct.WinError(ct.get_last_error())
        wait_for(lambda: size() == (original[0]-reduction, original[1]), "client resize")
        print("Resize check", size(), flush=True)
    command(0xF060)  # SC_CLOSE
    if game.wait(timeout=15):
        raise RuntimeError("Game did not exit cleanly")


if __name__ == "__main__":
    process = subprocess.Popen([sys.argv[1]], env=dict(os.environ, ALSOFT_DRIVERS="null"))
    try:
        verify(process)
    finally:
        if process.poll() is None:
            process.kill()
            process.wait()
