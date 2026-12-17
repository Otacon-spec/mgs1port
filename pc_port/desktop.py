#!/usr/bin/env python3
"""
desktop.py - Standalone Desktop App Launcher for mgs1port (macOS, Linux, Windows).

Launches Metal Gear Solid: Integral in a dedicated frameless/standalone desktop
window (--app mode, no browser address bar or tabs) backed by a dedicated user
profile so Memory Card saves (gamedata/save/*.MCD in IndexedDB) and Quick Options
persist permanently across launches, with zero external runtime dependencies.

Usage:
  python3 pc_port/desktop.py [--disc /path/to/mgs1.bin] [--disc2 /path/to/mgs2.bin]
                             [--port 8767] [--browser-only] [-- game args...]

Examples:
  python3 pc_port/desktop.py
  python3 pc_port/desktop.py -- -post 1 -dither 1
  python3 pc_port/desktop.py --disc ~/Games/MGS_Disc1.bin -- -warp s01a
"""
import argparse
import functools
import http.server
import os
import platform
import shutil
import socket
import subprocess
import sys
import urllib.parse
import webbrowser


def find_free_port(preferred: int) -> int:
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        if s.connect_ex(("127.0.0.1", preferred)) != 0:
            return preferred
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        s.bind(("127.0.0.1", 0))
        return s.getsockname()[1]


def find_desktop_app_host() -> str | None:
    system = platform.system()
    candidates = []
    if system == "Darwin":
        candidates = [
            "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome",
            "/Applications/Google Chrome 2.app/Contents/MacOS/Google Chrome",
            "/Applications/Microsoft Edge.app/Contents/MacOS/Microsoft Edge",
            "/Applications/Brave Browser.app/Contents/MacOS/Brave Browser",
            "/Applications/Chromium.app/Contents/MacOS/Chromium",
            os.path.expanduser("~/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"),
        ]
    elif system == "Windows":
        pf = os.environ.get("PROGRAMFILES", r"C:\Program Files")
        pfx86 = os.environ.get("PROGRAMFILES(X86)", r"C:\Program Files (x86)")
        local = os.environ.get("LOCALAPPDATA", "")
        for root in (pf, pfx86, local):
            if not root:
                continue
            candidates.extend([
                os.path.join(root, "Microsoft", "Edge", "Application", "msedge.exe"),
                os.path.join(root, "Google", "Chrome", "Application", "chrome.exe"),
                os.path.join(root, "BraveSoftware", "Brave-Browser", "Application", "brave.exe"),
            ])
    else:
        for cmd in (
            "google-chrome",
            "google-chrome-stable",
            "chromium",
            "chromium-browser",
            "microsoft-edge",
            "brave-browser",
        ):
            found = shutil.which(cmd)
            if found:
                candidates.append(found)

    env_host = os.environ.get("MGS_APP_BROWSER")
    if env_host and os.path.exists(env_host):
        return env_host
    for c in candidates:
        if c and os.path.exists(c):
            return c
    return None


def default_profile_dir() -> str:
    system = platform.system()
    if system == "Darwin":
        base = os.path.expanduser("~/Library/Application Support/mgs1port")
    elif system == "Windows":
        base = os.path.join(os.environ.get("LOCALAPPDATA", os.path.expanduser("~")), "mgs1port")
    else:
        base = os.path.join(os.environ.get("XDG_DATA_HOME", os.path.expanduser("~/.local/share")), "mgs1port")
    path = os.path.join(base, "desktop-profile")
    os.makedirs(path, exist_ok=True)
    return path


def link_or_check_disc(src: str | None, dst: str) -> None:
    if not src:
        return
    src = os.path.abspath(os.path.expanduser(src))
    if not os.path.isfile(src):
        print(f"[mgs1port] warning: disc image not found: {src}", file=sys.stderr)
        return
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.lexists(dst):
        if os.path.realpath(dst) == os.path.realpath(src):
            return
        os.remove(dst)
    try:
        os.symlink(src, dst)
    except OSError:
        print(f"[mgs1port] copying {src} -> {dst} ...")
        shutil.copy2(src, dst)


class NoCacheHandler(http.server.SimpleHTTPRequestHandler):
    def end_headers(self) -> None:
        self.send_header("Cache-Control", "no-store, must-revalidate")
        super().end_headers()

    def log_message(self, fmt: str, *args) -> None:
        pass


def main() -> int:
    argv = sys.argv[1:]
    game_args = []
    if "--" in argv:
        idx = argv.index("--")
        game_args = argv[idx + 1:]
        argv = argv[:idx]

    parser = argparse.ArgumentParser(description="mgs1port Standalone Desktop Launcher")
    parser.add_argument("--disc", help="Path to Disc 1 .bin image (SLPM-86247)")
    parser.add_argument("--disc2", help="Optional path to Disc 2 .bin image")
    parser.add_argument("--port", type=int, default=8767, help="Local server port (default: 8767)")
    parser.add_argument("--width", type=int, default=1280, help="Window width (default: 1280)")
    parser.add_argument("--height", type=int, default=800, help="Window height (default: 800)")
    parser.add_argument("--browser-only", action="store_true", help="Open in default browser tab instead of standalone app window")
    parser.add_argument("--no-launcher", action="store_true", help="Skip the Launcher UI when disc/mgs1.bin is already present")
    opts = parser.parse_args(argv)

    if getattr(sys, "frozen", False):
        exe_dir = os.path.dirname(os.path.abspath(sys.executable))
        bundle_dir = getattr(sys, "_MEIPASS", exe_dir)
        build_dir = os.path.join(bundle_dir, "web")
        if not os.path.isfile(os.path.join(build_dir, "mgs.html")):
            build_dir = os.path.join(exe_dir, "web")
    else:
        pc_port_dir = os.path.dirname(os.path.abspath(__file__))
        build_dir = os.path.join(pc_port_dir, "build-wasm")
    html_path = os.path.join(build_dir, "mgs.html")
    if not os.path.isfile(html_path):
        print(
            f"[mgs1port] build output missing: {html_path}\n"
            "Build first with:\n"
            "  emcmake cmake -S pc_port -B pc_port/build-wasm -G Ninja\n"
            "  ninja -C pc_port/build-wasm mgs",
            file=sys.stderr,
        )
        return 1

    link_or_check_disc(opts.disc, os.path.join(build_dir, "disc", "mgs1.bin"))
    link_or_check_disc(opts.disc2, os.path.join(build_dir, "disc", "mgs2.bin"))

    port = find_free_port(opts.port)
    params = []
    if not opts.no_launcher:
        params.append("launcher=1")
    if game_args:
        params.append("args=" + urllib.parse.quote(" ".join(game_args)))
    url = f"http://127.0.0.1:{port}/mgs.html"
    if params:
        url += "?" + "&".join(params)

    handler = functools.partial(NoCacheHandler, directory=build_dir)
    httpd = http.server.ThreadingHTTPServer(("127.0.0.1", port), handler)

    import threading
    t = threading.Thread(target=httpd.serve_forever, daemon=True)
    t.start()

    host_bin = None if opts.browser_only else find_desktop_app_host()
    if host_bin:
        profile = default_profile_dir()
        cmd = [
            host_bin,
            f"--app={url}",
            f"--user-data-dir={profile}",
            f"--window-size={opts.width},{opts.height}",
            "--autoplay-policy=no-user-gesture-required",
            "--no-first-run",
            "--no-default-browser-check",
        ]
        print(f"[mgs1port] Launching standalone desktop window ({os.path.basename(host_bin)})")
        print(f"[mgs1port] Profile & persistent Memory Cards: {profile}")
        print(f"[mgs1port] URL: {url}")
        proc = subprocess.Popen(cmd)
        try:
            proc.wait()
        except KeyboardInterrupt:
            proc.terminate()
        httpd.shutdown()
        return 0

    print(f"[mgs1port] Desktop window host not found; opening default browser: {url}")
    print("[mgs1port] Press Ctrl+C to stop the server.")
    webbrowser.open(url)
    try:
        t.join()
    except KeyboardInterrupt:
        pass
    httpd.shutdown()
    return 0


if __name__ == "__main__":
    sys.exit(main())
