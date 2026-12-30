#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Test on this computer what "Update from a phone" does with what comes over the network ("A new kit from a phone" in
port/README.md): port/runtime/3ds/kit.c and phone.c, built with gcc's sanitizers around a small program of their own.

    phone_check.py [--kit build/port/kit/ff8-console-kit.zip] [--random 300] [--seed 1]

It sends whole, broken, cut short, huge and hostile zips and requests, and ends the program at each step of putting a kit
in place. Each time the card has to have the old program whole or the new one. --kit takes a real kit too.
"""
import argparse
import io
import os
import random
import re
import shutil
import socket
import struct
import subprocess
import sys
import tempfile
import time
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SOURCES = os.path.join(ROOT, "port", "runtime", "3ds")
CODE = "0472"
SAVE = "bu10/BASLUSP00892042600"

DRIVER = r"""
#include <arpa/inet.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include "kit.h"
size_t port_strlen(const char *s) { return strlen(s); }
int port_memcmp(const void *a, const void *b, size_t n) { return memcmp(a, b, n); }
int port_strcmp(const char *a, const char *b) { return strcmp(a, b); }
int port_strncmp(const char *a, const char *b, size_t n) { return strncmp(a, b, n); }
char *port_strchr(const char *s, int c) { return strchr(s, c); }
char *port_strrchr(const char *s, int c) { return strrchr(s, c); }
static int left(const char *name) { return getenv(name) ? atoi(getenv(name)) : -1; }
/* The card's file system doesn't put a file in another's place, and the console may go off before any of these. */
static void step(void) {
    static int n;
    if (n++ == left("OFF_AT")) _exit(9);
}
int test_rename(const char *a, const char *b) {
    step();
    return access(b, F_OK) == 0 ? -1 : rename(a, b);
}
int test_remove(const char *a) { step(); return remove(a); }
int test_statvfs(const char *path, struct statvfs *st) {
    int result = statvfs(path, st);
    if (left("ROOM") >= 0) { st->f_bsize = 1; st->f_bavail = (fsblkcnt_t)left("ROOM"); }
    return result;
}
static int tick(Phone *phone) {
    static int ticks;
    (void)phone;
    return left("STOP_AT") >= 0 && ticks++ >= left("STOP_AT");
}
int main(int argc, char **argv) {
    Phone phone = {.tries = 5, .tick = tick};
    int result = 0;
    if (argc < 3 || chdir(argv[1]) != 0) return 2;
    if (left("LARGEST") >= 0) {
        struct rlimit limit = {(rlim_t)left("LARGEST"), (rlim_t)left("LARGEST")};
        signal(SIGXFSZ, SIG_IGN);
        setrlimit(RLIMIT_FSIZE, &limit);
    }
    if (strcmp(argv[2], "finish") == 0) return kit_finish() < 0;
    if (strcmp(argv[2], "install") == 0) {
        result = kit_install(&phone);
    } else {
        struct sockaddr_in at = {.sin_family = AF_INET, .sin_addr.s_addr = htonl(INADDR_LOOPBACK)};
        socklen_t size = sizeof at;
        int fd = socket(AF_INET, SOCK_STREAM, 0);
        snprintf(phone.code, sizeof phone.code, "%s", argv[2]);
        phone.patience = left("PATIENCE") > 0 ? left("PATIENCE") : 0;
        phone_say(&phone, 0, 0, "Waiting for the phone.");
        fcntl(fd, F_SETFL, O_NONBLOCK);
        if (bind(fd, (struct sockaddr *)&at, sizeof at) || listen(fd, 5) || getsockname(fd, (struct sockaddr *)&at, &size)) return 2;
        printf("%d\n", ntohs(at.sin_port));
        fflush(stdout);
        phone_serve(&phone, fd);
        if (phone.idle) puts("idle");
    }
    puts(phone.text);
    return result != 0;
}
"""

failures = 0


def expect(right, what):
    global failures
    if not right:
        failures += 1
        print("WRONG: " + what)


def program(link_id, size=70000, seed=1):
    body = bytearray(random.Random(seed).randbytes(size // 2) + bytes(size - size // 2))
    body[1000:1016] = b"ff8 link id:" + struct.pack("<I", link_id)
    return struct.pack("<4sHHIIIIII", b"3DSX", 32, 8, 0, 0, size, 0, 0, 0) + bytes(body)


def kit_files(link_id=7, seed=1):
    tests = {"3ds/ff8/tests/" + name: b"kind=field\n" for name in os.listdir(os.path.join(ROOT, "port", "scenarios", "console"))}
    return {"3ds/ff8/ff8.3dsx": program(link_id, seed=seed),
            "3ds/ff8/READ ME.txt": b"read this " * 300,
            "3ds/ff8/psxrel.bin": b"FF8R" + struct.pack("<III", 3, link_id, 0) + bytes(5000),
            "3ds/ff8/build.txt": b"ff8.3dsx %d\n" % link_id,
            "3ds/ff8/PUT DISC 1 HERE.txt": b"disc\n",
            **tests, "3ds/ff8/" + SAVE: b"SC" + bytes([link_id]) * 8190,
            "mac/port/tools/hwrun.py": b"print()\n"}


def pack(files, method=zipfile.ZIP_DEFLATED, attr=None):
    out = io.BytesIO()
    with zipfile.ZipFile(out, "w", method) as z:
        for name, data in files.items() if isinstance(files, dict) else files:
            info = zipfile.ZipInfo(name)
            info.compress_type = method
            info.external_attr = (attr or {}).get(name, 0o600) << 16
            z.writestr(info, data)
    return out.getvalue()


OLD = {"ff8.3dsx": program(3), "psxrel.bin": b"FF8R" + struct.pack("<III", 3, 3, 0), "build.txt": b"old\n",
       "tests/1 A field (doors).txt": b"old\n", SAVE: b"SC" + b"m" * 8190, "bu00/BASLUSP00892042600": b"the player's",
       "extras.txt": b"extras", "exam.txt": b"exam", "autosave/1.sav": b"auto", "disc1.bin": b"disc", "agent.txt": b"pc",
       "logs/002 The game.log": b"perf: 2\n" * 9000, "logs/010 1 A field.log": b"perf: 10\n", "ff8.log": b""}


class Card:
    """A data folder with an old kit in it, in a folder that has to stay empty but for it."""
    def __init__(self, tool):
        self.tool = tool
        self.top = tempfile.mkdtemp(prefix="phone_check.")
        self.folder = os.path.join(self.top, "ff8")
        for name, data in OLD.items():
            os.makedirs(os.path.dirname(os.path.join(self.folder, name)), exist_ok=True)
            open(os.path.join(self.folder, name), "wb").write(data)

    def files(self):
        found = {}
        for folder, _, names in os.walk(self.top):
            for name in names:
                path = os.path.join(folder, name)
                found[os.path.relpath(path, self.folder)] = open(path, "rb").read()
        return found

    def put_zip(self, data):
        os.makedirs(os.path.join(self.folder, "update"), exist_ok=True)
        open(os.path.join(self.folder, "update", "kit.zip"), "wb").write(data)

    def run(self, what, **env):
        ran = subprocess.run([self.tool, self.folder, what], env=dict(os.environ, **{k: str(v) for k, v in env.items()}),
                             capture_output=True, text=True, timeout=60)
        expect(ran.returncode in (0, 1, 9) and not ran.stderr, "%s ended with %d: %s" % (what, ran.returncode, ran.stderr[:1500]))
        return ran.returncode, ran.stdout.strip()

    def close(self):
        shutil.rmtree(self.top)


def updated(files, kept="001"):
    """What the data folder has to hold once the kit is in place."""
    new = {name[8:]: data for name, data in files.items() if name.startswith("3ds/ff8/")}
    whole = dict(OLD, **new)
    if SAVE in new and new[SAVE] != OLD[SAVE]:
        whole["bu10 kept/%s/%s" % (kept, SAVE[5:])] = OLD[SAVE]
    return whole


def hostile():
    """Zips that have to be refused, with a name for each."""
    good = kit_files()
    whole = pack(good)
    listed, end = whole.index(b"PK\1\2"), whole.rindex(b"PK\5\6")
    yield "nothing", b""
    yield "no zip", os.urandom(5000)
    for part in (0.1, 0.5, 0.9, 0.999):
        yield "cut short at %s" % part, whole[:int(len(whole) * part)]
    for name in ("../ff8.3dsx", "3ds/ff8/../../x.txt", "3ds/ff8/tests/../../../x.txt", "/3ds/ff8/ff8.3dsx", "3ds/ff8/tests/1/../x.txt",
                 "sdmc:/boot.3dsx", "3ds\\ff8\\x.txt", "3ds/ff8/disc1.bin", "3ds/ff8/extras.txt", "3ds/ff8/exam.txt", "3ds/ff8/agent.txt",
                 "3ds/ff8/autosave/1.sav", "3ds/ff8/bu00/BASLUSP00892042600", "3ds/ff8/bu10/BASLUSP00892042615",
                 "3ds/ff8/bu10/BASLUSP0089204260", "3ds/ff8/bu10/x", "3ds/ff8/tests/x.txt", "3ds/ff8/tests/1.3dsx", "3ds/ff8/tests/1 .. x.txt",
                 "3ds/other/x.txt", "boot.3dsx", "mac/../boot.3dsx", "3ds/ff8/tests/1" + "x" * 90 + ".txt", "3ds/ff8/update/ready",
                 "3ds/ff8/FF8.3dsx", "3ds/ff8/tests/1 a FIELD (doors).txt", "3ds/ff8/tests/1\n0 x.txt", "a" * 3000):
        yield "with " + name[:40], pack(dict(good, **{name: b"x" * (8192 if "bu10" in name else 5)}))
    yield "a file twice", pack(list(good.items()) + [("3ds/ff8/build.txt", b"again")])
    yield "a link", pack(good, attr={"3ds/ff8/build.txt": 0o120777})
    yield "a folder for a file", pack(good, attr={"3ds/ff8/build.txt": 0o040777})
    yield "a small save", pack(dict(good, **{"3ds/ff8/" + SAVE: b"SC"}))
    yield "an empty file", pack(dict(good, **{"3ds/ff8/build.txt": b""}))
    yield "a large text", pack(dict(good, **{"3ds/ff8/build.txt": bytes(1 << 20)}))
    yield "a bomb", pack(dict(good, **{"3ds/ff8/ff8.3dsx": good["3ds/ff8/ff8.3dsx"] + bytes(40 << 20)}))
    yield "too many files", pack(dict(good, **{"mac/%d" % i: b"" for i in range(200)}))
    yield "bzip2", pack(good, zipfile.ZIP_BZIP2)
    for name in ("ff8.3dsx", "psxrel.bin", "build.txt"):
        yield "without " + name, pack({n: d for n, d in good.items() if not n.endswith("/" + name)})
    yield "another psxrel.bin", pack(dict(good, **{"3ds/ff8/psxrel.bin": kit_files(8)["3ds/ff8/psxrel.bin"]}))
    yield "a psxrel.bin that isn't one", pack(dict(good, **{"3ds/ff8/psxrel.bin": b"no"}))
    yield "a program that isn't one", pack(dict(good, **{"3ds/ff8/ff8.3dsx": b"x" + good["3ds/ff8/ff8.3dsx"][1:]}))
    yield "a program cut short", pack(dict(good, **{"3ds/ff8/ff8.3dsx": good["3ds/ff8/ff8.3dsx"][:-999]}))

    def change(at, data):
        return whole[:at] + data + whole[at + len(data):]
    yield "a wrong sum", change(listed + 16, b"\0\0\0\0")
    yield "a larger size", change(listed + 24, struct.pack("<I", len(good["3ds/ff8/ff8.3dsx"]) + 1))
    yield "a smaller size", change(listed + 24, struct.pack("<I", len(good["3ds/ff8/ff8.3dsx"]) - 1))
    yield "a huge size", change(listed + 24, b"\xff\xff\xff\xff")
    yield "a huge packed size", change(listed + 20, b"\xff\xff\xff\xff")
    yield "a place far away", change(listed + 42, b"\xf0\xff\xff\xff")
    yield "encrypted", change(listed + 8, b"\1\0")
    yield "a long name", change(listed + 28, b"\xff\xff")
    yield "no name", change(listed + 28, b"\0\0")
    yield "another name in front", change(whole.index(b"3ds/ff8/ff8"), b"3ds/ff8/ff9")
    yield "a name cut by a zero", change(listed + 46 + 11, b"\0")
    yield "a list far away", change(end + 16, b"\xff\xff\xff\xff")
    yield "a huge list", change(end + 12, b"\xff\xff\xff\xff")
    yield "more files than there are", change(end + 8, b"\x20\0\x20\0")
    yield "fewer files than there are", change(end + 8, b"\2\0\2\0")
    yield "something behind it", whole + b"x"


def check_kits(tool, args):
    files = kit_files()
    card = Card(tool)
    for method in (zipfile.ZIP_DEFLATED, zipfile.ZIP_STORED):
        card.put_zip(pack(files, method))
        code, text = card.run("install")
        expect(code == 0 and card.files() == updated(files), "a kit isn't put in place: " + text)
    card.close()
    count = 0
    card = Card(tool)
    for name, data in hostile():
        card.put_zip(data)
        code, text = card.run("install")
        expect(code == 1 and text and card.files() == OLD, "%s: ended with %d, %r" % (name, code, text))
        if args.verbose:
            print("%s: %s" % (name, text))
        count += 1
    print("%d hostile zips refused, with nothing changed" % count)
    for env in ({"ROOM": 1000}, {"ROOM": 1200000}, {"LARGEST": 30000}, {"STOP_AT": 0}, {"STOP_AT": 3}):
        card.put_zip(pack(files))
        code, text = card.run("install", **env)
        expect(code == 1 and card.files() == OLD and ("full" in text) == ("ROOM" in env), "%s: %r" % (env, text))
    card.close()

    rand = random.Random(args.seed)
    accepted = 0
    whole = pack(files)
    for _ in range(args.random):
        data = bytearray(whole)
        for _ in range(rand.choice((1, 1, 2, 8))):
            low = rand.choice((0, whole.index(b"PK\1\2"), whole.rindex(b"PK\5\6"), whole.index(b"3ds/ff8/READ")))
            data[rand.randrange(low, len(data))] = rand.randrange(256)
        card = Card(tool)
        card.put_zip(bytes(data))
        code, _ = card.run("install")
        expect(card.files() == (OLD if code else updated(files)), "a changed zip was half taken (%d)" % code)
        accepted += code == 0
        card.close()
    print("%d zips with random changes: %d refused, %d without harm" % (args.random, args.random - accepted, accepted))


def check_power(tool):
    """The console goes off at each step, and once more while the next start makes the rest."""
    files = kit_files()
    new = updated(files)
    step = again = 0
    while True:
        card = Card(tool)
        card.put_zip(pack(files))
        code, _ = card.run("install", OFF_AT=step)
        there = card.files()
        ready = "update/ready" in there
        whole = [{"ff8.3dsx": kit["ff8.3dsx"], "psxrel.bin": kit["psxrel.bin"]} for kit in (OLD, new)]
        starts = there.get("ff8.3dsx") or there.get("ff8-old.3dsx")
        expect(starts in (whole[0]["ff8.3dsx"], whole[1]["ff8.3dsx"]), "off at step %d: no program to start" % step)
        if not ready:
            expect({name: there.get(name) for name in whole[0]} in whole, "off at step %d: a mixture" % step)
        if code != 9:
            card.close()
            break
        if ready:
            card.run("finish", OFF_AT=step % 5)
            card.run("finish")
            again += 1
            now = card.files()
            left = {name for name in now if name.startswith("update/")}
            kept = [name for name in now if name.startswith("bu10 kept/")]
            expect(len(kept) == 1 and now[kept[0]] == OLD[SAVE], "off at step %d: the save isn't kept" % step)
            expect({n: d for n, d in now.items() if n not in left and n not in kept} ==
                   {n: d for n, d in new.items() if not n.startswith("bu10 kept/")}, "off at step %d: not all in place" % step)
        card.close()
        step += 1
    print("off at each of %d steps: the old program or the new one is whole; the next start made the rest %d times" % (step, again))
    expect(again > 5, "too few steps")


class Server:
    def __init__(self, card, **env):
        self.process = subprocess.Popen([card.tool, card.folder, CODE], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                                        env=dict(os.environ, **{k: str(v) for k, v in env.items()}))
        self.port = int(self.process.stdout.readline())

    def connect(self):
        s = socket.create_connection(("127.0.0.1", self.port), 30)
        return s

    def ask(self, request, body=b"", cut=False):
        s = self.connect()
        try:
            s.sendall(request + body)
            if cut:
                s.close()
                return 0, b""
        except (ConnectionResetError, BrokenPipeError):
            pass
        answer = b""
        try:
            while True:
                data = s.recv(65536)
                if not data:
                    break
                answer += data
        except ConnectionResetError:
            pass
        s.close()
        head, _, rest = answer.partition(b"\r\n\r\n")
        m = re.match(rb"HTTP/1\.1 (\d+)", head)
        size = re.search(rb"Content-Length: (\d+)", head)
        expect(not m or int(size.group(1)) == len(rest), "an answer has another length than it says")
        return int(m.group(1)) if m else 0, rest

    def get(self, path):
        return self.ask(b"GET %s HTTP/1.1\r\nHost: x\r\n\r\n" % path.encode())

    def post(self, body, code=CODE, size=None, cut=False, more=b""):
        size = len(body) if size is None else size
        return self.ask(b"POST /kit?code=%s HTTP/1.1\r\nHost: x\r\nContent-Length: %s\r\n%s\r\n" %
                        (code.encode(), str(size).encode(), more), body, cut)

    def close(self):
        ended = self.process.poll()
        self.process.kill()
        _, errors = self.process.communicate()
        expect(ended in (None, 0) and not errors, "the server ended with %s: %s" % (ended, errors[:1500]))


def check_server(tool, args):
    card = Card(tool)
    server = Server(card)
    good = pack(kit_files())
    status, page = server.get("/")
    expect(status == 200 and b"</html>" in page, "no page")
    for path, wanted in (("/favicon.ico", 404), ("/../build.txt", 404), ("/build.txt", 404), ("/kit?code=" + CODE, 404), ("/state", 403),
                         ("/logs", 403), ("/state?code=" + CODE, 200), ("/state?x=1&code=" + CODE, 403), ("/" + "a" * 100, 400)):
        expect(server.get(path)[0] == wanted, "GET %s isn't %d" % (path[:30], wanted))
    expect(b"old" in server.get("/state?code=" + CODE)[1], "the page doesn't say which build it is")
    for request in (b"\r\n\r\n", b"\0" * 5000, b"A" * 5000, b"GET /\r\n\r\n", b"PUT / HTTP/1.1\r\n\r\n", b"GET / FTP\r\n\r\n", os.urandom(9000)):
        expect(server.ask(request)[0] in (0, 400, 405, 431), "%r is answered as if it were right" % request[:20])
    for size in ("", "-1", "0", "99999999999999999999", "12x", 65 << 20, " ", "+5", "4294967297"):
        expect(server.post(good[:2000], size=size)[0] in (411, 413), "a Content-Length of %r is taken" % size)
    expect(server.post(good, more=b"Transfer-Encoding: chunked\r\n")[0] == 411, "chunks are taken")
    expect(server.post(good, more=b"Content-Length: 5\r\n")[0] == 411, "two lengths are taken")
    expect(server.post(good, code="")[0] == 403, "no code is needed")
    server.post(good[:20000], size=len(good), cut=True)
    time.sleep(0.3)
    expect(b"lost" in server.get("/state?code=" + CODE)[1] and card.files() == OLD, "a kit cut short left something")
    expect(server.post(good, size=len(good) - 100)[0] == 422 and card.files() == OLD, "a kit sent shorter than it is was taken")
    for name, data in list(hostile())[1::9]:
        expect(server.post(data)[0] == 422 and card.files() == OLD, name + " was taken")
    # Connections that say nothing, and one that is slow, don't keep others away.
    idle = [server.connect() for _ in range(12)]
    slow = server.connect()
    slow.sendall(b"GET /st")
    started = time.monotonic()
    expect(server.get("/")[0] == 200 and time.monotonic() - started < 2, "idle connections keep others away")
    slow.sendall(b"ate?code=%s HTTP/1.1\r\n\r\n" % CODE.encode())
    expect(b"200 OK" in slow.recv(100), "a slow request isn't answered")
    status, logs = server.get("/logs?code=" + CODE)
    with zipfile.ZipFile(io.BytesIO(logs)) as z:
        expect(z.testzip() is None and {n: z.read(n) for n in z.namelist()} ==
               {n: d for n, d in OLD.items() if n.endswith(".log") or n == "build.txt"}, "the logs aren't whole")
    if args.verbose and shutil.which("unzip"):
        path = os.path.join(card.top, "logs.zip")
        open(path, "wb").write(logs)
        subprocess.run(["unzip", "-t", path])
        os.remove(path)
    for s in idle + [slow]:
        s.close()
    # The right code doesn't help any more after too many wrong ones.
    server.close()
    server = Server(card)
    for n in range(5):
        expect(server.post(good, code="%d" % n)[0] == 403, "a wrong code is taken")
    expect(server.get("/state?code=" + CODE)[0] == 403 and server.post(good)[0] == 403 and card.files() == OLD, "no limit on wrong codes")
    server.close()
    server = Server(card, ROOM=2000000)
    status, text = server.post(good + bytes(3 << 20))
    expect(status == 422 and b"full" in text and card.files() == OLD, "a full card: %d %r" % (status, text))
    server.close()
    server = Server(card)
    status, text = server.post(good)
    expect(status == 200 and card.files() == updated(kit_files()), "a kit that was sent isn't in place: %d %r" % (status, text))
    server.process.wait(10)
    server.close()
    card.close()
    print("the server: requests that are wrong are refused, and a kit is taken")


def check_quiet(tool):
    """The console's Wi-Fi goes off when no phone asks for anything, and never while something is sent."""
    card = Card(tool)
    server = Server(card, PATIENCE=2)
    good = pack(kit_files())
    started = time.monotonic()
    while time.monotonic() - started < 4:
        expect(server.get("/state?code=" + CODE)[0] == 200, "it stopped though a phone was there")
        time.sleep(0.5)
    s = server.connect()
    s.sendall(b"POST /kit?code=%s HTTP/1.1\r\nHost: x\r\nContent-Length: %d\r\n\r\n" % (CODE.encode(), len(good)))
    pieces = [good[i:i + len(good) // 8 + 1] for i in range(0, len(good), len(good) // 8 + 1)]
    for piece in pieces:
        s.sendall(piece)
        time.sleep(0.6)
    expect(b"200 OK" in s.recv(100), "it stopped in the middle of a kit that took longer than it waits")
    s.close()
    server.process.wait(10)
    server.close()
    card.close()
    card = Card(tool)
    server = Server(card, PATIENCE=2)
    started = time.monotonic()
    server.get("/state?code=0000")  # nobody we know: that doesn't keep it on
    said, _ = server.process.communicate(timeout=10)
    waited = time.monotonic() - started
    expect(server.process.returncode == 0 and "idle" in said and 1 <= waited < 4, "with nobody there it stopped after %.1f seconds" % waited)
    card.close()
    print("the server: it stops when no phone is there, and not in the middle of a kit")


def check_real(tool, path):
    card = Card(tool)
    server = Server(card)
    started = time.monotonic()
    status, text = server.post(open(path, "rb").read())
    with zipfile.ZipFile(path) as z:
        files = {name: z.read(name) for name in z.namelist()}
    expect(status == 200 and card.files() == updated(files), "%s isn't in place: %d %r" % (path, status, text))
    print("%s: %d files in place after %.1f seconds" % (path, len(files), time.monotonic() - started))
    server.process.wait(10)
    server.close()
    card.close()


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--kit")
    ap.add_argument("--random", type=int, default=300)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--verbose", action="store_true")
    args = ap.parse_args()
    with tempfile.TemporaryDirectory(prefix="phone_check.") as out:
        main_c, tool = os.path.join(out, "main.c"), os.path.join(out, "phone")
        open(main_c, "w").write(DRIVER)
        subprocess.run(["gcc", "-std=gnu99", "-O1", "-g", "-Wall", "-Wextra", "-fsanitize=address,undefined", "-fno-sanitize-recover",
                        "-Drename=test_rename", "-Dremove=test_remove", "-I" + SOURCES, "-I" + os.path.join(ROOT, "port", "include"),
                        "-include", "stdio.h", "-c", os.path.join(SOURCES, "kit.c"), "-o", os.path.join(out, "kit.o"),
                        "-Dstatvfs(path,st)=test_statvfs(path,st)"], check=True)
        subprocess.run(["gcc", "-std=gnu99", "-O1", "-g", "-Wall", "-Wextra", "-fsanitize=address,undefined", "-fno-sanitize-recover",
                        "-I" + SOURCES, "-I" + os.path.join(ROOT, "port", "include"), main_c, os.path.join(SOURCES, "phone.c"),
                        os.path.join(out, "kit.o"), "-o", tool], check=True)
        check_kits(tool, args)
        check_power(tool)
        check_server(tool, args)
        check_quiet(tool)
        if args.kit:
            check_real(tool, args.kit)
    print("%d wrong" % failures if failures else "all right")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
