#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Run the 3DS program on a console from a PC, and get back its log, frames and sound
(docs/port-plan.md task D5).

    hwrun.py [--build] [--update] [--scenario FIXTURE | --replay FILE] [--frames N] [--frame VBLANK[:NAME]]...
             [--pad VBLANK:BUTTONS]... [--wav FILE] [--continue-missing] [--port 5008]
             [--seconds N] [--out DIR] [--program build/port/3ds/ff8.3dsx]
    hwrun.py --quit [--port 5008]

The console needs ff8.3dsx, the disc and an agent.txt in its data folder (port/README.md, "Running
it on a console"). Started once, the program connects to this PC, takes a run, sends the results
and, under Luma3DS, starts itself again for the next one. --quit sends it back to the launcher.

The options mean what they do for azahar.py. --update sends the program and its psxrel.bin first;
the console starts again with them. Without it, the console runs the build it has.

--out (default build/port/hw) gets NAME.ppm and NAME.png for each --frame, and the program's log as
game.log. Exits 0 when the program reached --frames and every frame came back; 1 when it stopped on
an error or crashed, a frame is missing, or the console said nothing for --seconds (default 600).
Everything in --out comes from the game: keep it in build/.

The other end is port/runtime/3ds/agent.c, which describes what the two say to each other.
"""
import argparse
import os
import re
import socket
import sys

import azahar


class Console:
    """One connection from the console."""

    def __init__(self, server):
        self.sock, address = server.accept()
        self.sock.settimeout(server.gettimeout())
        self.file = self.sock.makefile("rb")
        self.address = address[0]

    def line(self):
        line = self.file.readline()
        if not line.endswith(b"\n"):
            raise ConnectionError("the console hung up")
        return line.decode(errors="replace").rstrip("\n")

    def put(self, name, data):
        self.sock.sendall(b"PUT %s %d\n" % (name.encode(), len(data)) + data)

    def command(self, word):
        self.sock.sendall(word + b"\n")
        self.close()

    def close(self):
        self.file.close()
        self.sock.close()


def receive_results(console, out):
    """Everything after a DONE line, written to out."""
    while True:
        line = console.line()
        if line == "END":
            return
        m = re.match(r"FILE ([\w.-]+) (\d+)$", line)
        if not m or m.group(1).startswith("."):
            raise ConnectionError("the console said %r" % line)
        data = console.file.read(int(m.group(2)))
        if len(data) != int(m.group(2)):
            raise ConnectionError("%s was cut short" % m.group(1))
        name = "game.log" if m.group(1) == "ff8.log" else m.group(1)
        with open(os.path.join(out, name), "wb") as f:
            f.write(data)


def wait_until_ready(server, out):
    """The next console that is ready for a run, and its READY line's values. The results of an earlier
    run that nobody took, a crashed one's too, come first: they are kept beside this one's."""
    while True:
        console = Console(server)
        line = console.line()
        values = dict(re.findall(r"(\w+)=(\S+)", line))
        if line.startswith("READY "):
            return console, values
        earlier = os.path.join(out, "earlier")
        os.makedirs(earlier, exist_ok=True)
        receive_results(console, earlier)
        console.close()
        print("an earlier run's results (status %s) are in %s" % (values.get("status"), os.path.relpath(earlier)))


def run(args, server):
    console, values = wait_until_ready(server, args.out)
    print("%s: %s 3DS" % (console.address, values.get("model")), flush=True)
    if args.update:
        for name, path in (("psxrel.bin", azahar.make_psxrel(args.program)), (values["self"], args.program)):
            console.put(name, open(path, "rb").read())
        console.command(b"RESTART")
        if values.get("relaunch") != "1":
            sys.exit("updated. This console can't start the program again by itself: do it by hand")
        print("updated, starting again", flush=True)
        console, values = wait_until_ready(server, args.out)
    if args.scenario:
        console.put("agent/scenario.txt", open(args.scenario, "rb").read())
    if args.replay:
        console.put("agent/frame.gpu", open(args.replay, "rb").read())
    console.put("agent/run.txt", azahar.run_script(args, "agent/out/", "agent/frame.gpu").encode())
    console.command(b"RUN")

    console = Console(server)
    line = console.line()
    if not line.startswith("DONE "):
        sys.exit("the program started again without finishing the run")
    receive_results(console, args.out)
    console.close()
    status = line.split("status=")[-1]
    print("ran %d vblanks" % args.frames if status == "0" else "stopped with status %s: see game.log" % status)
    whole = azahar.report_frames(args, args.out)
    return 0 if whole and status == "0" else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    azahar.add_run_options(ap)
    ap.add_argument("--update", action="store_true")
    ap.add_argument("--quit", action="store_true")
    ap.add_argument("--port", type=int, default=5008)
    ap.add_argument("--seconds", type=int, default=600)
    ap.add_argument("--out", default=os.path.join(azahar.ROOT, "build", "port", "hw"))
    args = ap.parse_args()
    if not args.quit:
        azahar.check_run_options(ap, args)
        azahar.prepare_out(args)

    with socket.create_server(("", args.port)) as server:
        server.settimeout(args.seconds)
        print("waiting for the console on port %d" % args.port, flush=True)
        try:
            if args.quit:
                wait_until_ready(server, args.out)[0].command(b"QUIT")
                return 0
            return run(args, server)
        except socket.timeout:
            sys.exit("the console said nothing for %d seconds" % args.seconds)
        except ConnectionError as e:
            sys.exit(str(e))


if __name__ == "__main__":
    sys.exit(main())
