#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run the 3DS program on a console from a PC, and get back its log, frames and sound
(docs/port-plan.md task D5).

    hwrun.py [--build] [--update] [--scenario FIXTURE | --replay FILE] [--frames N] [--frame VBLANK[:NAME]]...
             [--pad VBLANK:BUTTONS]... [--wav FILE] [--continue-missing] [--port 5008] [--hang SECONDS]
             [--seconds N] [--out DIR] [--program build/port/3ds/ff8.3dsx]
    hwrun.py --list FILE [--update] [--port 5008] [--out DIR]
    hwrun.py --quit [--port 5008]

The console needs ff8.3dsx, the disc and an agent.txt in its data folder (port/README.md, "Running
it on a console"). Started once, the program connects to this PC, takes a run, sends the results
and, under Luma3DS, starts itself again for the next one. --quit sends it back to the launcher.

The options mean what they do for azahar.py. --update sends the program and its psxrel.bin first;
the console starts again with them. Without it, the console runs the build it has.

--out gets NAME.ppm and NAME.png for each --frame, and the program's log as game.log. Without it they go to a new
folder for each run, build/port/hw/001, 002 and so on, and the run says which. Each run ends as one of these, and only the first exits with 0:

    ok          the program reached --frames, and every frame came back
    incomplete  it did, but a frame or the sound is missing
    stopped     on an error of its own
    hang        no frame for --hang seconds (default 30). Its log and the frames up to there came back
    crashed     the console restarted, and came back with the log
    closed      from the HOME Menu
    no answer   the console said nothing for --seconds (default 600)

After three runs in a row that hang or crash the console gives up, on purpose: ff8 ends in the launcher, and has to be
started there again. Each such run says how many that makes.

--list does the runs in FILE one after another, and goes on after one that fails. Each line has a run's
options, written as above, but for --update, --port, --list and --quit. Empty lines and those that start with # are
left out. The results go to 01, 02 and so on in --out, or in the list's new folder, unless the line has an --out of its own.

--cause hang|stuck|abort|fatal[:VBLANK] has the program do that at that vblank (default 60), to test the above: stop
giving frames, the same with no way to end cleanly, crash, or stop on an error. --restart apt|ns|ptm chooses how
the program restarts the console first; the others follow when it is still there 10 seconds later.

Everything in --out comes from the game: keep it in build/.

The other end is port/runtime/3ds/agent.c, which describes what the two say to each other.
"""
import argparse
import os
import re
import shlex
import socket
import sys

import azahar


MAX_FAILURES = 3  # as in port/runtime/3ds/agent.c


class GaveUp(Exception):
    """The console has ended the program in its launcher."""


class Console:
    """One connection from the console, and the values of the line it begins with."""

    def __init__(self, server):
        self.sock, address = server.accept()
        self.sock.settimeout(server.gettimeout())
        self.file = self.sock.makefile("rb")
        self.address = address[0]
        self.says = self.line()
        self.values = dict(re.findall(r"(\w+)=(\S+)", self.says))
        self.ready = self.says.startswith("READY ")
        if self.values.get("restarts", "0") != "0":
            print("the console has restarted and come back by itself", flush=True)

    def line(self):
        line = self.file.readline()
        if not line.endswith(b"\n"):
            raise ConnectionError("the console hung up")
        return line.decode(errors="replace").rstrip("\n")

    def put(self, name, data):
        self.sock.sendall(b"PUT %s %d\n" % (name.encode(), len(data)) + data)

    def command(self, words):
        self.sock.sendall(words.encode() + b"\n")
        self.close()

    def close(self):
        self.file.close()
        self.sock.close()


def receive_results(console, out):
    """Everything after a DONE line, written to out. Returns its status."""
    if not console.says.startswith("DONE "):
        raise ConnectionError("the console said %r" % console.says)
    while True:
        line = console.line()
        if line == "END":
            break
        m = re.match(r"FILE ([\w.-]+) (\d+)$", line)
        if not m or m.group(1).startswith("."):
            raise ConnectionError("the console said %r" % line)
        data = console.file.read(int(m.group(2)))
        if len(data) != int(m.group(2)):
            raise ConnectionError("%s was cut short" % m.group(1))
        name = "game.log" if m.group(1) == "ff8.log" else m.group(1)
        with open(os.path.join(out, name), "wb") as f:
            f.write(data)
    console.close()
    return console.values.get("status")


def new_folder():
    """The next number in build/port/hw."""
    top = os.path.join(azahar.ROOT, "build", "port", "hw")
    os.makedirs(top, exist_ok=True)
    number = max([int(name) for name in os.listdir(top) if re.fullmatch(r"\d{3,}", name)], default=0) + 1
    return os.path.join(top, "%03d" % number)


def tell_failures(console):
    """How many runs in a row have hung or crashed, by the console's count."""
    count = int(console.values.get("failures", "0"))
    if console.values.get("gave_up") == "1":
        print("that makes %d hangs or crashes in a row, so the console has stopped on purpose: ff8 has ended in the "
              "Homebrew Launcher. Start it there again" % count, flush=True)
    elif count:
        print("hangs and crashes in a row: %d. After %d the console stops on purpose, in the Homebrew Launcher"
              % (count, MAX_FAILURES), flush=True)


def wait_until_ready(server, out):
    """The next console that is ready for a run. The results of an earlier run that nobody took, a crashed one's
    too, come first: they are kept beside this one's."""
    while True:
        console = Console(server)
        if console.ready:
            return console
        earlier = os.path.join(out, "earlier")
        os.makedirs(earlier, exist_ok=True)
        status = receive_results(console, earlier)
        print("an earlier run's results (status %s) are in %s" % (status, os.path.relpath(earlier)), flush=True)
        tell_failures(console)


def update(program, server, out):
    console = wait_until_ready(server, out)
    folder = os.path.dirname(program)
    # Beside a program that was built here is what psxrel.bin is made from. A kit (console_kit.py) has it ready.
    built = os.path.exists(os.path.join(folder, "gen", "linkinfo.json"))
    psxrel = azahar.make_psxrel(program) if built else os.path.join(folder, "psxrel.bin")
    for name, path in (("psxrel.bin", psxrel), (console.values["self"], program)):
        with open(path, "rb") as f:
            console.put(name, f.read())
    console.command("RESTART")
    if console.values.get("relaunch") != "1":
        sys.exit("updated. This console can't start the program again by itself: do it by hand")
    print("updated, starting again", flush=True)


def explain(out):
    """The lines of the log that say what went wrong."""
    path = os.path.join(out, "game.log")
    if os.path.exists(path):
        with open(path, errors="replace") as f:
            for line in f:
                if line.startswith(("fatal: ", "hang: ", "agent: ")) and not re.match(r"fatal: r\d", line):
                    print("    " + line.rstrip())


def run(args, server):
    """One run. Returns how it ended, as the text at the top has it."""
    console = wait_until_ready(server, args.out)
    print("%s: %s 3DS" % (console.address, console.values.get("model")), flush=True)
    if args.scenario:
        with open(args.scenario, "rb") as f:
            console.put("agent/scenario.txt", f.read())
    if args.replay:
        with open(args.replay, "rb") as f:
            console.put("agent/frame.gpu", f.read())
    console.put("agent/run.txt", azahar.run_script(args, "agent/out/", "agent/frame.gpu").encode())
    words = ["RUN", "hang=%d" % args.hang]
    if args.restart:
        words.append("restart=" + args.restart)
    if args.cause:
        words.append("cause=" + args.cause)
    console.command(" ".join(words))

    console = Console(server)
    if console.ready:
        # Nothing takes this one, so it hangs up and the program calls again.
        console.close()
        print("the program started again without finishing the run")
        return "crashed"
    status = receive_results(console, args.out)
    whole = azahar.report_frames(args, args.out)
    if status == "0":
        print("ran %d vblanks" % args.frames)
        return "ok" if whole else "incomplete"
    result = "stopped" if status.isdigit() else status
    print("%s: see %s" % (result, os.path.relpath(os.path.join(args.out, "game.log"))))
    explain(args.out)
    tell_failures(console)
    if console.values.get("gave_up") == "1":
        raise GaveUp(result)
    return result


def one_run(args, server):
    try:
        return run(args, server)
    except socket.timeout:
        print("the console said nothing for %d seconds" % args.seconds)
        return "no answer"
    except ConnectionError as e:
        print(e)
        return "cut off"


def cause(value):
    m = re.match(r"(hang|stuck|abort|fatal)(?::(\d+))?$", value)
    if not m:
        raise argparse.ArgumentTypeError("%s isn't hang, stuck, abort or fatal, with :VBLANK or without" % value)
    return "%s:%s" % (m.group(1), m.group(2) or "60")


def parser():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    azahar.add_run_options(ap)
    ap.add_argument("--update", action="store_true")
    ap.add_argument("--list", help="a file with the options of one run on each line")
    ap.add_argument("--quit", action="store_true")
    ap.add_argument("--port", type=int, default=5008)
    ap.add_argument("--seconds", type=int, default=600)
    ap.add_argument("--hang", type=int, default=30, help="seconds without a frame that end a run")
    ap.add_argument("--cause", type=cause, help="hang, stuck, abort or fatal, with :VBLANK or without")
    ap.add_argument("--restart", choices=("apt", "ns", "ptm"))
    ap.add_argument("--out")
    return ap


def read_list(path, out):
    """The runs in the file: each line's text and its options."""
    runs = []
    with open(path) as f:
        for number, line in enumerate(f, 1):
            words = shlex.split(line, comments=True)
            if not words:
                continue
            ap = parser()
            ap.prog = "%s line %d" % (path, number)
            ap.set_defaults(out=os.path.join(out, "%02d" % (len(runs) + 1)))
            args = ap.parse_args(words)
            if args.update or args.list or args.quit or args.build:
                ap.error("--build, --update, --list and --quit go on the command line")
            check(ap, args)
            runs.append((" ".join(words), args))
    if not runs:
        sys.exit("%s has no runs" % path)
    return runs


def check(ap, args):
    if args.cause and not args.frames and not args.frame:
        args.frames = 600
    azahar.check_run_options(ap, args)
    if args.hang < 5:
        ap.error("--hang is at least 5 seconds")


def do_list(runs, server):
    results = []
    for number, (text, args) in enumerate(runs, 1):
        print("\nrun %d of %d: %s" % (number, len(runs), text), flush=True)
        server.settimeout(args.seconds)
        azahar.prepare_out(args)
        try:
            results.append(one_run(args, server))
        except GaveUp as e:
            results.append("%s, and the console gave up" % e)
            break
        if results[-1] == "no answer":
            break
    results += ["not run"] * (len(runs) - len(results))
    print("")
    for number, ((text, _), result) in enumerate(zip(runs, results), 1):
        print("%02d %-10s %s" % (number, result, text))
    return 0 if set(results) == {"ok"} else 1


def main():
    ap = parser()
    args = ap.parse_args()
    if not args.quit and not args.list:
        check(ap, args)
    kept = not args.out and not args.quit
    args.out, args.program = os.path.abspath(args.out or new_folder()), os.path.abspath(args.program)
    runs = read_list(args.list, args.out) if args.list else []
    if not args.quit:
        azahar.prepare_out(args)
    if kept:
        print("this run's results go to %s" % os.path.relpath(args.out), flush=True)

    with socket.create_server(("", args.port)) as server:
        server.settimeout(args.seconds)
        print("waiting for the console on port %d" % args.port, flush=True)
        try:
            if args.quit:
                wait_until_ready(server, args.out).command("QUIT")
                return 0
            if args.update:
                update(args.program, server, args.out)
        except socket.timeout:
            sys.exit("the console said nothing for %d seconds" % args.seconds)
        except ConnectionError as e:
            sys.exit(str(e))
        if runs:
            return do_list(runs, server)
        try:
            return 0 if one_run(args, server) == "ok" else 1
        except GaveUp:
            return 1


if __name__ == "__main__":
    sys.exit(main())
