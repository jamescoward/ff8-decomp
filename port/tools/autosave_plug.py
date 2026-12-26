#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Pull the plug while autosaves are written (docs/port-plan.md, "Autosave").

    autosave_plug.py [--kills N] [--out DIR]

Builds port/runtime/autosave.c for the host with a program around it that writes one autosave after another, without the game.
It is killed at a random moment, N times (default 2000), each time with the files that the last time left. After each, the
newest autosave that loads must be the last one that was finished, or the one that was being written, with the right
contents, and no more than one of the three may be missing. Then the same with a disk that is full after a random number of
bytes: nothing may be lost, and with the space back they are written again.
"""
import argparse
import os
import random
import resource
import shutil
import subprocess
import sys
import time

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
PROGRAM = r"""
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_autosave.h"
#include "runtime.h"
unsigned char psx_ram[4];
PortScenario port_scenario;
void port_log(const char *fmt, ...) { va_list a; va_start(a, fmt); vfprintf(stderr, fmt, a); va_end(a); }
void port_fatal(const char *fmt, ...) { (void)fmt; abort(); }
uint64_t plat_ticks(void) { return 0; }
unsigned int plat_ms(uint64_t ticks) { return (unsigned int)ticks; }
int plat_async(PortWorker w, void (*fn)(void *), void *arg) { (void)w; fn(arg); return 1; }
void plat_async_wait(PortWorker w) { (void)w; }
/* A kill waits until fsync is over. Half of the runs go without, so that it comes anywhere. */
int __real_fsync(int file);
int __wrap_fsync(int file) { return getenv("NO_FSYNC") ? 0 : __real_fsync(file); }
static int said;
void port_touch_say_failed(void) { said++; }

int main(int argc, char **argv) {
    int number = atoi(argv[2]), count = argc > 3 ? atoi(argv[3]) : -1, i, j;
    port_autosave_on = 1;
    signal(SIGXFSZ, SIG_IGN);
    if (argv[1][0] == 'l') { /* list: the number of each, or -1 when its contents are wrong */
        for (i = 0; i < port_autosave_list(); i++) {
            const PortAutosave *s = port_autosave_listed(i);
            int right = 1;
            for (j = 0; j < PORT_AUTOSAVE_GAME_SIZE; j++) {
                right &= s->game[j] == (unsigned char)(s->room * 7 + j * 13);
            }
            printf("%d ", right ? s->room : -1);
        }
        return 0;
    }
    for (; count; number++, count--) { /* write from this number on */
        PortAutosave *s = port_autosave_door(number, PORT_AUTOSAVE_THROUGH);
        for (j = 0; j < PORT_AUTOSAVE_GAME_SIZE; j++) {
            s->game[j] = (unsigned char)(number * 7 + j * 13);
        }
        while (!port_autosave_free(1)) {
        }
        port_autosave_write((unsigned int)number * 25); /* every third is kept, by the play time */
        printf("%d\n", number);
        fflush(stdout);
    }
    port_autosave_free(0);
    port_autosave_free(0);
    fprintf(stderr, "said %d\n", said);
    return 0;
}
"""


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--kills", type=int, default=2000)
    ap.add_argument("--out", default="build/port/plug")
    ap.add_argument("--seed", type=int, default=1)
    args = ap.parse_args()
    out = os.path.abspath(args.out)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    source, program = os.path.join(out, "plug.c"), os.path.join(out, "plug")
    with open(source, "w") as f:
        f.write(PROGRAM)
    subprocess.run(["gcc", "-std=gnu99", "-O2", "-Wall", "-I" + os.path.join(ROOT, "port", "include"),
                    "-I" + os.path.join(ROOT, "port", "runtime"), "-Wl,--wrap=fsync", "-o", program, source,
                    os.path.join(ROOT, "port", "runtime", "autosave.c")], check=True)
    rand = random.Random(args.seed)

    def listed():
        run = subprocess.run([program, "list", "0"], cwd=out, stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True,
                             check=True)
        return [int(n) for n in run.stdout.split()], run.stderr

    def fail(text):
        print("autosave_plug: %s. The files are in %s" % (text, out))
        sys.exit(1)

    last, unfinished, between, damaged = 0, 0, 0, 0
    for kill in range(args.kills):
        child = subprocess.Popen([program, "write", str(last + 1)], cwd=out, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
                                 universal_newlines=True, env=dict(os.environ, **({"NO_FSYNC": "1"} if kill % 2 else {})))
        done = last
        if rand.random() < 0.9:
            line = child.stdout.readline()  # it has started
            done = int(line) if line else done
        time.sleep(rand.random() * (0.0005 if kill % 2 else 0.002))
        child.kill()
        for line in child.stdout:
            done = int(line) if line.endswith("\n") else done
        child.wait()
        between += os.path.exists(os.path.join(out, "autosave", "new.sav"))
        found, log = listed()
        damaged += "damaged" in log
        if done and (not found or found[0] not in (done, done + 1) or -1 in found or sorted(found, reverse=True) != found):
            fail("kill %d: %d was finished, and these load: %s" % (kill, done, found))
        if done > 10 and len(found) < 2:
            fail("kill %d: only %s are left" % (kill, found))
        unfinished += found[:1] == [done + 1]
        last = max([done] + found)
    print("autosave_plug: killed %d times over %d autosaves: %d left the new file, %d of them damaged, %d times it was whole and "
          "loaded" % (args.kills, last, between, damaged, unfinished))

    size = os.path.getsize(os.path.join(out, "autosave", "1.sav"))
    for _ in range(50):
        limit = rand.randrange(size)
        before, _ = listed()
        run = subprocess.run([program, "write", str(last + 1), "3"], cwd=out, stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                             universal_newlines=True, preexec_fn=lambda: resource.setrlimit(resource.RLIMIT_FSIZE, (limit, limit)))
        if listed()[0] != before or "said 1" not in run.stderr:
            fail("no room after %d bytes: %s became %s, %s" % (limit, before, listed()[0], run.stderr[-200:]))
    subprocess.run([program, "write", str(last + 1), "1"], cwd=out, check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if listed()[0][0] != last + 1:
        fail("with room again, none was written")
    print("autosave_plug: 50 times without room, and nothing was lost")


if __name__ == "__main__":
    main()
