set -e
cd /home/user/ff8-decomp
make mkpsxiso
ls .venv >/dev/null 2>&1 || python3 -m venv .venv
.venv/bin/pip install -q -r requirements.txt numpy pillow
make extract
make -j4 split EFFECTS=all
make build-assets
make -f port/Makefile -j4 port-host PYTHON=.venv/bin/python3
.venv/bin/python3 port/tools/gen_relocs.py --strict build/port/host/gen/linkinfo.json build/port/psxrel.bin build/port/relocs.txt
echo ALL-DONE
