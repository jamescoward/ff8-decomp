#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare the port's sound with the game's in PCSX-Redux (docs/port-plan.md task D3).

    audio_compare.py --disc DISC.cue [--out DIR]
    audio_compare.py --port PORT.wav --emu EMU.wav [--start SECONDS] [--seconds N]

With --disc it runs the host program and the emulator (bash tools/emu/setup.sh) side by side for
about half a minute, with no buttons pressed: the intro's music is the first sound the game makes.
The two recordings, in --out (default build/port/audio), come from the game: keep them in build/.

With --port and --emu it compares two recordings, 44.1 kHz stereo: one the port made (--wav), here
or on the 3DS, with one of the same scene in the emulator. --start says where in the emulator's
the scene starts.

It finds the port's sound in the emulator's and follows it two seconds at a time, since the two
drift apart: the port runs the sound driver's timer by the host's clock. For each piece it prints how
far apart they are, how the waveforms correlate and the difference in level, and then the difference
in each band of the spectrum. Exits 1 when a band differs by more than 1 dB, the middle one of the
correlations is under 0.7, or the port's sound isn't in the emulator's at all.

Needs numpy (.venv/bin/pip install numpy).
"""
import argparse
import os
import sys
from concurrent.futures import ThreadPoolExecutor

try:
    import numpy as np
except ImportError:
    sys.exit("audio_compare.py needs numpy: .venv/bin/pip install numpy")

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ram_compare import run  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
EMU = os.path.join(ROOT, "emu", "squashfs-root", "usr", "bin", "pcsx-redux")
RATE = 44100
PIECE = 2 * RATE
BANDS = (0, 150, 400, 1000, 2500, 6000, 12000, 20000)
HOST_VBLANKS = 1800
EMU_VSYNCS = 3300  # the BIOS and slower disc reads come first
PORT_SECONDS = 600
EMU_SECONDS = 180  # a whole recording takes about 45
EMU_ATTEMPTS = 3


def read_wav(path):
    """The samples after a plain 44-byte header, as wav.c and write_emu leave it."""
    data = open(path, "rb").read()
    if data[:4] != b"RIFF" or data[20:24] != b"\1\0\2\0" or int.from_bytes(data[24:28], "little") != RATE:
        sys.exit("%s isn't a 44.1 kHz stereo 16-bit WAV" % path)
    data = data[44:]
    return np.frombuffer(data[:len(data) // 4 * 4], "<i2").reshape(-1, 2).astype(np.float64)


def write_emu(raw, path):
    """SDL's disk driver writes the emulator's sound as it comes: 32-bit floats."""
    samples = np.clip(np.round(np.fromfile(raw, "<f4") * 32768), -32768, 32767).astype("<i2").tobytes()
    os.remove(raw)
    head = b"RIFF" + (36 + len(samples)).to_bytes(4, "little") + b"WAVEfmt " + (16).to_bytes(4, "little")
    head += b"\1\0\2\0" + RATE.to_bytes(4, "little") + (RATE * 4).to_bytes(4, "little") + b"\4\0\20\0data"
    with open(path, "wb") as f:
        f.write(head + len(samples).to_bytes(4, "little") + samples)


def record(disc, out):
    if not os.path.exists(EMU):
        sys.exit("no emulator: bash tools/emu/setup.sh")
    os.makedirs(out, exist_ok=True)
    port, emu, raw = (os.path.join(out, name) for name in ("port.wav", "emu.wav", "emu.raw"))
    schedule = os.path.join(out, "schedule.txt")
    with open(schedule, "w") as f:
        f.write("%d quit\n" % EMU_VSYNCS)
    env = dict(os.environ, EMU_OUT=out, EMU_SCHED=schedule, SDL_AUDIO_DRIVER="disk", SDL_AUDIO_DISK_OUTPUT_FILE=raw)
    port_command = [os.path.join(ROOT, "build", "port", "host", "ff8"), "--disc", disc, "--frames", str(HOST_VBLANKS),
                    "--wav", port]
    emu_command = [EMU, "-no-ui", "-safe", "-testmode", "-noupdate", "-softgpu", "-dynarec",
                   "-memcard1=" + os.path.join(out, "card.mcd"), "-iso", disc, "-run",
                   "-dofile", os.path.join(ROOT, "tools", "emu", "drive.lua")]
    with ThreadPoolExecutor(1) as beside:
        program = beside.submit(run, port_command, os.path.join(out, "port.log"), PORT_SECONDS)
        # Now and then PCSX-Redux stops for good on a read from the CD, before it has made its recording
        # (ram_compare.py). Such a run has nothing to compare, so it is ended and begun again.
        for attempt in range(EMU_ATTEMPTS):
            if os.path.exists(raw):
                os.remove(raw)
            status = run(emu_command, os.path.join(out, "emu.log"), EMU_SECONDS, env, out)
            if status is not None:
                break
            print("the emulator didn't finish (attempt %d of %d)" % (attempt + 1, EMU_ATTEMPTS), flush=True)
    for name, ended in (("port", program.result()), ("emu", status)):
        if ended != 0:
            sys.stdout.write(open(os.path.join(out, name + ".log"), errors="replace").read()[-2000:])
            sys.exit("%s.log: %s" % (name, "it didn't finish" if ended is None else "it ended with status %d" % ended))
    if not os.path.exists(raw):
        sys.exit("the emulator recorded no sound: see emu.log in %s" % out)
    write_emu(raw, emu)
    return read_wav(port), read_wav(emu)


def find(piece, within):
    """Where in `within` the piece fits best, and how well (1: the same waveform, whatever its level)."""
    a, b = piece.mean(1), within.mean(1)
    size = 1 << (len(a) + len(b)).bit_length()
    fit = np.fft.irfft(np.fft.rfft(b, size) * np.conj(np.fft.rfft(a, size)), size)[:len(b) - len(a) + 1]
    energy = np.concatenate([[0], np.cumsum(b * b)])
    energy = energy[len(a):] - energy[:-len(a)]
    fit = fit / np.sqrt((a @ a) * np.maximum(energy, 1) + 1)
    at = int(np.argmax(fit))
    return at, fit[at]


def spectrum(pieces):
    window = np.hanning(2048)[:, None]
    power = sum(np.abs(np.fft.rfft(p[i:i + 2048] * window, axis=0)) ** 2
                for p in pieces for i in range(0, len(p) - 2047, 1024))
    return np.fft.rfftfreq(2048, 1 / RATE), power


def loud(piece):
    return piece.std() > 30


def compare(port, emu, seconds):
    starts = [i for i in range(0, len(port) - PIECE, PIECE) if loud(port[i:i + PIECE])]
    if not starts:
        print("the port's recording is silent")
        return 1
    # the first piece can be anywhere; try a few, since one may be a sound the scene doesn't share
    at, offset, fit = max(((i,) + find(port[i:i + PIECE], emu) for i in starts[:6]), key=lambda x: x[2])
    if fit < 0.5:
        print("the port's sound isn't in the emulator's (best correlation %.2f)" % fit)
        return 1
    offset -= at
    first = offset
    print("  port s   emulator s   correlation   level")
    pairs, fits = [], []
    for i in starts:
        lo = max(0, i + offset - RATE // 4)
        near = emu[lo:i + offset + PIECE + RATE // 4]
        if i < at or len(near) < PIECE + RATE // 4 or len(pairs) * 2 >= seconds:
            continue
        where, fit = find(port[i:i + PIECE], near)
        if fit > 0.5:
            offset = lo + where - i
        a, b = port[i:i + PIECE], emu[i + offset:i + offset + PIECE]
        if len(b) < PIECE:
            break
        print("  %6.1f   %+8.1f ms     %.3f      %+.2f dB"
              % (i / RATE, (offset - first) * 1000 / RATE, fit, 20 * np.log10(a.std() / max(b.std(), 1))))
        pairs.append((a, b))
        fits.append(fit)
    freqs, a = spectrum([p[0] for p in pairs])
    b = spectrum([p[1] for p in pairs])[1]
    worst = 0
    for side in (0, 1):
        bands = []
        for low, high in zip(BANDS, BANDS[1:]):
            inside = (freqs >= low) & (freqs < high)
            level = 10 * np.log10(a[inside, side].sum() / max(b[inside, side].sum(), 1))
            worst = max(worst, abs(level))
            bands.append("%d-%d Hz %+.1f" % (low, high, level))
        print("  %s, dB: %s" % (("left", "right")[side], ", ".join(bands)))
    middle = float(np.median(fits))
    print("%d seconds: correlation %.2f, bands within %.1f dB" % (len(pairs) * 2, middle, worst))
    return 1 if worst > 1 or middle < 0.7 else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--disc")
    ap.add_argument("--port")
    ap.add_argument("--emu")
    ap.add_argument("--start", type=float, default=0)
    ap.add_argument("--seconds", type=float, default=1e9)
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "port", "audio"))
    args = ap.parse_args()
    if args.disc and not args.port and not args.emu:
        port, emu = record(os.path.abspath(args.disc), os.path.abspath(args.out))
    elif args.port and args.emu and not args.disc:
        port, emu = read_wav(args.port), read_wav(args.emu)
    else:
        ap.error("give --disc, or --port and --emu")
    return compare(port, emu[int(args.start * RATE):], args.seconds)


if __name__ == "__main__":
    sys.exit(main())
