#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""The install page as one HTML file, for one build of the program (port/install/).

    build_page.py [--dir build/port/3ds] [--cia FILE] [--out build/port/install.html]

The file has the program, the recipe for psxrel.bin (port/tools/gen_recipe.py) and the credits and licences (notices.py) in it, and
nothing from the disc. It needs no server
and loads nothing. Run make port-3ds first.
"""
import argparse
import base64
import gzip
import json
import os
import subprocess
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PAGE = os.path.join(ROOT, "port", "install")
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import notices  # noqa: E402

VERSION = b"ff8-3ds version:"  # port/runtime/version.c


def commit(folder):
    run = lambda *args: subprocess.run(["git", "-C", folder] + list(args), check=True, capture_output=True, text=True).stdout.strip()
    changed = run("status", "--porcelain", "--untracked-files=no", "--ignore-submodules=dirty")
    return run("rev-parse", "--short=12", "HEAD") + (" with changes" if changed else "")


def script(attributes, text):
    if "</script" in text.lower():
        sys.exit("build_page.py: a script can't hold its own end tag")
    return "<script%s>%s</script>\n" % (attributes, text)


def carried(name, path):
    packed = gzip.compress(open(path, "rb").read(), 9, mtime=0)
    return script(' type="text/plain" id="%s"' % name, base64.b64encode(packed).decode())


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--dir", default=os.path.join(ROOT, "build", "port", "3ds"))
    ap.add_argument("--cia")
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "install.html"))
    args = ap.parse_args()
    recipe, linkinfo = os.path.join(args.dir, "recipe.json"), os.path.join(args.dir, "gen", "linkinfo.json")
    subprocess.run([sys.executable, os.path.join(ROOT, "port", "tools", "gen_recipe.py"), linkinfo, recipe], check=True)
    program = os.path.join(args.dir, "ff8.3dsx")
    # The program and the recipe have to be of one link: it carries its id (port/tools/gen_link.py).
    link = json.load(open(recipe))["link"]
    data = open(program, "rb").read()
    if b"ff8 link id:" + link.to_bytes(4, "little") not in data:
        sys.exit("build_page.py: %s isn't from the link of %s: run make port-3ds" % (program, linkinfo))
    build = "ff8-decomp %s and psyz %s" % (commit(ROOT), commit(os.path.join(ROOT, "port", "psyz")))
    version = data[data.index(VERSION) + len(VERSION):].split(b"\0")[0].decode()
    if version.rstrip("+") != build.split()[1][:7]:
        sys.exit("build_page.py: the program is version %s, and this is %s: run make port-3ds" % (version, build))
    day = subprocess.run(["git", "-C", ROOT, "log", "-1", "--format=%cd", "--date=format:%-d %B %Y"], check=True, capture_output=True,
                         text=True).stdout.strip()
    credits = os.path.join(args.dir, "notices.txt")
    sources = notices.source(notices.OURS), notices.source(notices.PSYZ, "port", "psyz")
    if any(link not in open(credits, encoding="utf-8").read() for link in sources):
        sys.exit("build_page.py: %s is of another commit: run make port-3ds" % credits)
    read = lambda name: open(os.path.join(PAGE, name)).read()
    scripts = script(' type="application/json" id="info"', json.dumps({"build": build, "version": version, "day": day, "cia": bool(args.cia),
                                                                         "source": sources[0], "sourcePsyz": sources[1]}))
    scripts += carried("recipe", recipe) + carried("program", program) + carried("notices", credits)
    if args.cia:
        scripts += carried("cia", args.cia)
    scripts += script(' type="text/plain" id="worker"', read("disc.js") + read("psxrel.js") + read("worker.js"))
    scripts += script("", read("zip.js")) + script("", read("page.js"))
    page = read("page.html")
    if page.count("<!--SCRIPTS-->") != 1:
        sys.exit("build_page.py: page.html has no place for the scripts")
    with open(args.out, "w") as f:
        f.write(page.replace("<!--SCRIPTS-->", scripts))
    print("build_page: %s, %.1f MB, %s" % (args.out, os.path.getsize(args.out) / 1e6, build))


if __name__ == "__main__":
    main()
