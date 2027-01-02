#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run the 3DS program in the Azahar emulator with no display, and save the frames it shows
(docs/port-plan.md task D5).

    azahar.py --disc DISC [--disc DISC]... [--build] [--scenario FIXTURE] [--frames N] [--frame VBLANK[:NAME]]...
              [--pad VBLANK:BUTTONS]... [--touch VBLANK:X,Y|off]... [--away VBLANK:home|sleep:SECONDS]... [--one-screen] [--extras WHICH] [--signs 3ds|ps1] [--continue-missing] [--seconds N] [--out DIR]
              [--wav FILE] [--disc-speed N] [--data FILE]... [--program build/port/3ds/ff8.3dsx] [--renderer vulkan] [--verbose]

Needs the 3DS build's tools and the emulator: bash port/tools/setup_3ds.sh.

--build runs make port-3ds first, and psxrel.bin is made again whenever the program's link
changed (make extract and make split first). The program and its data folder go on an SD card
under --out (default build/port/azahar): the disc as a link, psxrel.bin, the fixture, and a
run.txt with --frames, --frame, --pad, --touch, --away, --one-screen, --extras, --signs, --wav, --disc-speed and --continue-missing, which mean what they do for the
host program (port/runtime/script.c); --wav's file goes to FILE. --data puts another file in the data folder.

For each --frame, --out gets NAME.ppm, the PS1 frame the program read back from the GPU (what the
host's --frame writes, so the two can be compared), NAME.png, the same, and NAME.window.png, the
emulator's window just after: the top screen as presented, and the bottom screen under it. NAME is
the vblank when it isn't given. The program's log is --out/game.log, the emulator's azahar.log.

Exits 0 when the program reached --frames (default: 10 vblanks after the last --frame) with every frame written; 1
when it stopped on an error, was still running after --seconds (default 300), or a frame is
missing. Everything in --out comes from the game: keep it in build/.

The way of running Azahar (its own X display, a portable user directory, stopping it by its own
process) follows ff9-3ds tools/azahar.sh (https://github.com/maurizi/ff9-3ds, commit c38de6b).
"""
import argparse
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import time
import zlib

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
AZAHAR = os.path.join(ROOT, "emu", "azahar", "squashfs-root", "AppRun")
# Azahar gives a .3dsx no arguments, so PSY-Z's start-up uses this data folder (port/README.md).
DATA_FOLDER = os.path.join("sdmc", "3ds", "ff8")
# The two screens at 1:1: the top one at (0, 0), the bottom one at (40, 240).
WINDOW = (400, 480)

# A setting needs its \default=false line, or Azahar ignores it.
SETTINGS = {
    "Miscellaneous": {"log_filter": "*:Info Debug.Emulated:Debug", "check_for_update_on_start": "false"},
    "Debugging": {"instant_debug_log": "true"},
    "System": {"is_new_3ds": "true"},
    "UI": {"fullscreen": "true", "confirmClose": "false", "pauseWhenInBackground": "false"},
    "WebService": {"enable_telemetry": "false"},
}


# What draws the 3DS's GPU. Without a real GPU, Vulkan is Mesa's lavapipe, some ten times faster in the
# intro than OpenGL's llvmpipe; Azahar 2127.1's own software renderer crashes there.
RENDERERS = {"software": 0, "opengl": 1, "vulkan": 2}


def write_png(path, width, height, rgb):
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    rows = b"".join(b"\0" + rgb[y * width * 3:(y + 1) * width * 3] for y in range(height))
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)) +
                chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))


def read_ppm(path):
    data = open(path, "rb").read()
    m = re.match(rb"P6\s+(\d+)\s+(\d+)\s+255\s", data)
    if not m or len(data) - m.end() != int(m.group(1)) * int(m.group(2)) * 3:
        return None
    return int(m.group(1)), int(m.group(2)), data[m.end():]


def window_shot(screen, path):
    """The X display's screen, which Xvfb keeps in a file in XWD format (32 bits a pixel, BGRX)."""
    data = open(screen, "rb").read()
    head = struct.unpack(">25I", data[:100])
    size, width, height, stride, colours = head[0], head[4], head[5], head[12], head[19]
    start = size + colours * 12
    rgb = bytearray(width * height * 3)
    for y in range(height):
        row = data[start + y * stride:start + y * stride + width * 4]
        at = y * width * 3
        for c in range(3):
            rgb[at + c:at + width * 3:3] = row[2 - c::4]
    write_png(path, width, height, bytes(rgb))


def make_psxrel(program):
    """psxrel.bin for this link of the program, made again when the link changed."""
    folder = os.path.dirname(program)
    linkinfo, psxrel = os.path.join(folder, "gen", "linkinfo.json"), os.path.join(folder, "psxrel.bin")
    if not os.path.exists(psxrel) or os.path.getmtime(psxrel) < os.path.getmtime(linkinfo):
        subprocess.run([sys.executable, os.path.join(ROOT, "port", "tools", "gen_relocs.py"), linkinfo, psxrel,
                        os.path.join(folder, "relocs.txt")], cwd=ROOT, check=True)
    return psxrel


def run_script(args, folder="", replay="frame.gpu"):
    """The run's options as the program reads them from run.txt, with its frames and sound written to
    folder, and --replay's frame read from replay."""
    lines = ["--pad " + step for step in args.pad] + ["--touch " + step for step in args.touch]
    lines += ["--away " + step for step in getattr(args, "away", [])]
    lines += ["--one-screen"] * args.one_screen
    lines += ["--extras " + args.extras] if args.extras else []
    lines += ["--signs " + args.signs] if getattr(args, "signs", None) else []
    lines += ["--autosave"] * getattr(args, "autosave", False)
    lines += ["--frame %d:%s%s.ppm" % (vblank, folder, name) for vblank, name in args.frame]
    lines += ["--film %s:%sfilm.rgb" % (args.film, folder)] if args.film else []
    lines += ["--frames %d" % args.frames] + ["--continue-missing"] * args.continue_missing
    if args.wav:
        lines.append("--wav %ssound.wav" % folder)
    if args.disc_speed:
        lines.append("--disc-speed %d" % args.disc_speed)
    if args.replay:
        lines.append("--replay " + replay)
    return "".join(line + "\n" for line in lines)


def report_frames(args, folder):
    """Copy the sound the program wrote from folder to --wav and its frames to --out, make a PNG of each
    and describe it. Returns whether they are all there."""
    whole = True
    if args.wav:
        sound = os.path.join(folder, "sound.wav")
        if not os.path.exists(sound):
            print("no sound")
            whole = False
        elif os.path.abspath(sound) != os.path.abspath(args.wav):
            shutil.copy(sound, args.wav)
    if args.film:
        written = os.path.join(folder, "film.rgb")
        if os.path.exists(written):
            shutil.move(written, os.path.join(args.out, "film.rgb"))
        else:
            print("no film")
            whole = False
    for vblank, name in args.frame:
        written = os.path.join(folder, name + ".ppm")
        ppm = read_ppm(written) if os.path.exists(written) else None
        if not ppm:
            print("vblank %d: no frame" % vblank)
            whole = False
            continue
        if os.path.abspath(folder) != args.out:
            shutil.copy(written, args.out)
        png = os.path.join(args.out, name + ".png")
        write_png(png, *ppm)
        colours = len(set(ppm[2][i:i + 3] for i in range(0, len(ppm[2]), 3)))
        print("vblank %d: %s (%dx%d, %d colours)" % (vblank, os.path.relpath(png), ppm[0], ppm[1], colours))
    return whole


def link(path, folder, name=None):
    os.symlink(os.path.abspath(path), os.path.join(folder, name or os.path.basename(path)))


def make_sd_card(args, user):
    """Azahar's user directory: its settings, and the SD card with the program's data folder."""
    folder = os.path.join(user, DATA_FOLDER)
    if os.path.exists(user):
        shutil.rmtree(user)
    os.makedirs(folder)
    os.makedirs(os.path.join(user, "config"))
    # As fast as it can (0), since the program's times go by the emulated clock. film.py presses buttons by ours: 100%.
    renderer = {"graphics_api": RENDERERS[args.renderer], "frame_limit": 100 if getattr(args, "dump", None) else 0}
    with open(os.path.join(user, "config", "qt-config.ini"), "w") as f:
        for section, values in dict(SETTINGS, Renderer=renderer).items():
            f.write("[%s]\n" % section)
            for key, value in values.items():
                f.write("%s\\default=false\n%s=%s\n" % (key, key, value))
    for disc in args.disc:
        link(disc, folder)
        if disc.lower().endswith(".cue"):
            for name in re.findall(r'^\s*FILE\s+"([^"]+)"', open(disc, errors="replace").read(), re.M):
                link(os.path.join(os.path.dirname(disc), name), folder)
    link(make_psxrel(args.program), folder, "psxrel.bin")
    for path in args.data:
        shutil.copy(path, folder)
    # libctru's NDSP wants the DSP's firmware there, and Azahar has a DSP of its own: it never looks inside.
    os.makedirs(os.path.join(user, "sdmc", "3ds"), exist_ok=True)
    with open(os.path.join(user, "sdmc", "3ds", "dspfirm.cdc"), "wb") as f:
        f.write(bytes(0xC000))
    if args.scenario:
        shutil.copy(args.scenario, os.path.join(folder, "scenario.txt"))
    if args.replay:
        shutil.copy(args.replay, os.path.join(folder, "frame.gpu"))
    if args.frames:
        with open(os.path.join(folder, "run.txt"), "w") as f:
            f.write(run_script(args))
    return folder


def start_display(out):
    """A private X display. Returns its process, its name and the file with its picture."""
    read, write = os.pipe()
    display = subprocess.Popen(["Xvfb", "-displayfd", str(write), "-screen", "0", "%dx%dx24" % WINDOW,
                                "-nolisten", "tcp", "-nocursor", "-fbdir", out], pass_fds=[write],
                               stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    os.close(write)
    with os.fdopen(read) as f:
        number = f.readline().strip()
    if not number:
        sys.exit("Xvfb didn't start (bash port/tools/setup_3ds.sh installs it)")
    return display, ":" + number, os.path.join(out, "Xvfb_screen0")


def stop(process):
    """End a process this script started, and what it started."""
    for sig in (signal.SIGTERM, signal.SIGKILL):
        try:
            os.killpg(process.pid, sig)
        except ProcessLookupError:
            return
        try:
            process.wait(5)
            return
        except subprocess.TimeoutExpired:
            pass


def start_emulator(args, more=()):
    """Start the program on a display of its own, or do with Azahar what `more` says. Returns the processes, the emulator first, and the file with
    the display's picture."""
    display, name, screen = start_display(args.out)
    env = dict(os.environ, DISPLAY=name, QT_QPA_PLATFORM="xcb", LC_ALL="C.UTF-8")
    # Azahar only gets the whole screen, with the 3DS's two at 1:1, when a window manager gives it.
    manager = subprocess.Popen(["openbox"], env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    with open(os.path.join(args.out, "azahar.out"), "wb") as out:
        # Azahar uses the "user" directory of the folder it starts in, when there is one.
        dump = ["-d", args.dump] if getattr(args, "dump", None) else []  # film.py's
        azahar = subprocess.Popen([args.azahar] + (list(more) or dump + ["-f", args.program]), cwd=args.out, env=env, stdout=out,
                                  stderr=subprocess.STDOUT, start_new_session=True)
    return (azahar, manager, display), screen


def stop_emulator(processes, args, user, folder):
    """End it, and copy its log and the program's to --out."""
    azahar, manager, display = processes
    stop(azahar)
    for process in (manager, display):
        process.terminate()
        process.wait()
    for path, copy in ((os.path.join(user, "log", "azahar_log.txt"), "azahar.log"),
                       (os.path.join(folder, "ff8.log"), "game.log")):
        if os.path.exists(path):
            shutil.copy(path, os.path.join(args.out, copy))


def play(args, user, folder):
    """Run the program until it ends. Returns what happened, or None when it reached --frames."""
    log_path = os.path.join(user, "log", "azahar_log.txt")
    processes, screen = start_emulator(args)
    azahar = processes[0]
    happened = "still running after %d seconds" % args.seconds
    try:
        end = time.monotonic() + args.seconds
        log = None
        rest = ""
        done = False
        while time.monotonic() < end and not done:
            ended = azahar.poll() is not None
            if log is None and os.path.exists(log_path):
                log = open(log_path, errors="replace")
            text = rest + (log.read() if log else "")
            lines = text.split("\n")
            rest = lines.pop()
            for line in lines:
                m = re.search(r"OutputDebugString:\d+: (.*)", line)
                said = m.group(1) if m else ""
                if args.verbose and said:
                    print(said, flush=True)
                shot = re.match(r"frame: vblank \d+ .* written to (\S+)\.ppm", said)
                if shot:
                    time.sleep(0.02)  # the window shows a frame a little after the program does
                    window_shot(screen, os.path.join(args.out, shot.group(1) + ".window.png"))
                elif said.startswith("frames: stopping at vblank"):
                    happened, done = None, True
                elif said.startswith("page: "):  # it waits for a button (port/runtime/3ds/title.c)
                    time.sleep(0.5)
                    happened, done = said, True
                elif said.startswith("fatal: "):
                    happened, done = "stopped: " + said[7:], True
            if ended and not done:
                happened, done = "the emulator ended with status %d" % azahar.returncode, True
                with open(os.path.join(args.out, "azahar.out"), errors="replace") as out:
                    print("".join(out.readlines()[-5:]), end="")
            if not done:
                time.sleep(0.05)
        if happened:
            window_shot(screen, os.path.join(args.out, "end.window.png"))
    finally:
        signal.signal(signal.SIGTERM, signal.SIG_IGN)
        stop_emulator(processes, args, user, folder)
    return happened


def frame_arg(value):
    m = re.match(r"(\d+)(?::([\w.-]+))?$", value)
    if not m:
        raise argparse.ArgumentTypeError("%s isn't VBLANK or VBLANK:NAME" % value)
    return int(m.group(1)), m.group(2) or m.group(1)


def add_run_options(ap):
    """The options that say what to run, which hwrun.py has too."""
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--scenario")
    ap.add_argument("--replay", help="draw a frame captured by gpu_capture.py instead of running the game")
    ap.add_argument("--frames", type=int, default=0)
    ap.add_argument("--frame", type=frame_arg, action="append", default=[])
    ap.add_argument("--film", metavar="VBLANK:COUNT", help="every vblank's frame from that one on, in OUT/film.rgb (port/runtime/script.c)")
    ap.add_argument("--pad", action="append", default=[])
    ap.add_argument("--touch", action="append", default=[], help="VBLANK:X,Y or VBLANK:off, on the lower screen")
    ap.add_argument("--away", action="append", default=[], metavar="VBLANK:HOW:SECONDS",
                    help="as if the HOME Menu were opened (home) or the lid shut (sleep), for so long (port/runtime/3ds/rest.c)")
    ap.add_argument("--one-screen", action="store_true", help="the menu on the upper screen, without touch")
    ap.add_argument("--autosave", action="store_true", help="write autosaves, also in a fixture")
    ap.add_argument("--signs", choices=("3ds", "ps1"), help="the pictures of buttons the game draws (3ds)")
    ap.add_argument("--extras", help="what the port adds to the game: original (as without it), enhanced, or some of the switches")
    ap.add_argument("--wav", help="where to put the sound the program made")
    ap.add_argument("--continue-missing", action="store_true")
    ap.add_argument("--disc-speed", type=int, help="read in the background, at so many KB a second at most")
    ap.add_argument("--program", default=os.path.join(ROOT, "build", "port", "3ds", "ff8.3dsx"))


def check_run_options(ap, args):
    args.frame.sort()
    if not args.frames and args.frame:
        args.frames = args.frame[-1][0] + 10  # so that the window shows the last one before the end
    if not args.frames:
        ap.error("nothing to run for: give --frame or --frames")
    if args.frame and args.frame[-1][0] > args.frames:
        ap.error("--frame %d comes after --frames %d" % (args.frame[-1][0], args.frames))


def prepare_out(args):
    """Build if asked to, and empty --out of the run before's files."""
    args.program, args.out = os.path.abspath(args.program), os.path.abspath(args.out)
    if args.build:
        subprocess.run(["make", "-f", "port/Makefile", "-j%d" % os.cpu_count(), "port-3ds"], cwd=ROOT, check=True)
    os.makedirs(args.out, exist_ok=True)
    for name in os.listdir(args.out):
        if name.endswith((".ppm", ".png", ".log")):
            os.remove(os.path.join(args.out, name))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    add_run_options(ap)
    ap.add_argument("--disc", action="append", required=True, help="an image of a disc of the game; give several to change discs")
    ap.add_argument("--data", action="append", default=[])
    ap.add_argument("--seconds", type=int, default=300)
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "azahar"))
    ap.add_argument("--renderer", choices=sorted(RENDERERS), default="vulkan")
    ap.add_argument("--azahar", default=AZAHAR)
    ap.add_argument("--verbose", action="store_true", help="print the program's log as it runs")
    args = ap.parse_args()
    check_run_options(ap, args)
    if not os.path.exists(args.azahar):
        sys.exit("no emulator: bash port/tools/setup_3ds.sh")
    args.disc = [os.path.abspath(disc) for disc in args.disc]
    prepare_out(args)
    # A run ended from outside (timeout) stops the emulator and the display too.
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))
    user = os.path.join(args.out, "user")
    folder = make_sd_card(args, user)
    started = time.monotonic()
    happened = play(args, user, folder)
    print("%s after %.0f seconds" % (happened or "ran %d vblanks" % args.frames, time.monotonic() - started))
    whole = report_frames(args, folder)
    return 0 if whole and happened is None else 1


if __name__ == "__main__":
    sys.exit(main())
