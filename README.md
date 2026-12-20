<p align="center">
  <a href="https://github.com/roengstrom/ff8-decomp">
    <img src="images/logo.png" alt="Final Fantasy VIII Decompilation Project" width="700">
  </a>
</p>

## About
[![Markdown Logo](https://img.shields.io/discord/1499425449984393438?style=plastic&logo=discord&label=Discord)](https://discord.gg/6KQ6nkuzn6)
[![decomp.me](https://decomp.dev/roengstrom/ff8-decomp.svg?mode=shield&label=Code+Match&color=%233828f7&measure=matched_code_percent)](https://decomp.dev/roengstrom/ff8-decomp)
[![decomp.me](https://decomp.dev/roengstrom/ff8-decomp.svg?mode=shield&label=Data+Match&color=%233828f7&measure=matched_data_percent)](https://decomp.dev/roengstrom/ff8-decomp)


This is a work-in-progress decompilation project of Final Fantasy VIII (PS1, USA `SLUS_008.92`).

## This fork

This fork is an experiment in doing the decompilation and a native port with AI agents doing
most of the work. An unattended loop matches functions, writes the `NON_MATCHING` C and works
on the port, and other agents review each change before it is merged. A person sets the rules,
checks the results and makes the decisions, but has not read every line of the code. The
upstream project, [roengstrom/ff8-decomp](https://github.com/roengstrom/ff8-decomp), is written
by people, and this fork's agent-driven work is not part of it.

This fork works towards a native port of the game, starting with the New Nintendo 3DS. It
keeps the matching build: every binary still has to rebuild byte for byte. On top of that, a
function that won't match can get complete C behind a `NON_MATCHING` guard, so the port has
C for everything while the normal build keeps using the original asm.

The port will replace the Psy-Q SDK, so game code reaches the hardware only through the SDK
and uses symbols, never raw PSX addresses. `python3 tools/progress.py` counts matched
functions, NON_MATCHING ones and lines with raw addresses for each binary, and
`tools/emu/nonmatching.py` checks a NON_MATCHING function against the original in the
emulator. [AGENTS.md](AGENTS.md) has the rules.

## Development

Any help is greatly appreciated! Before opening a pull request, please read the
[contribution guidelines](CONTRIBUTING.md).

Below are some basic steps to get started and building the project.

The following distributions have been tested:

|    Distro    | Can build? |
|:------------:|:----------:|
| Debian 12    |     ✅     |
| Ubuntu-22.04 |     ✅     |
| Ubuntu-24.04 |     ✅     |
| Ubuntu-26.04 |     ❌     |

1. **Prerequisites**. This "guide" is for devs using debian/ubuntu on Windows using **WSL 2**
   ```bash
   sudo apt update
   sudo apt install git make cpp gcc-mipsel-linux-gnu binutils-mipsel-linux-gnu binutils-mips-linux-gnu python3 python3-venv cmake g++
   ```


2. **Clone the repo with submodules**:
   ```bash
   git clone --recursive https://github.com/roengstrom/ff8-decomp.git
   cd ff8-decomp
   git submodule update --init --recursive
   ```

3. **Provide your own disc image:** You need a BIN file of FF8 Disc 1 (USA, SLUS-00892). Once extracted from the disk, place it inside the "rom" folder. 

4. **Run the setup**:
   ```bash
   make setup
   ```
   running this command creates a Python venv, install dependencies (such as splat), extract the bin disc and verify its SHA1, then extracts `SLUS_008.92`,    all executables and overlays. 
   At the end it will run a full rebuild by doing 

   ```bash
   make full
   ```

   This runs `clean`, `split` (runs splat on the executable + overlays),
   `build-assets` (converts binary assets to C source), and `verify`
   (assembles, links, and checks that each output matches the original SHA1).
   
   At the end of the command, you should see a list of overlays all with the State `Match`.
   
   For incremental work, the individual targets are also available:
   ```bash
   make split          # re-run splat
   make build-assets   # regenerate asset C source
   make verify         # build and compare SHA1s
   make verify EFFECTS=all   # ... including all 343 battle effect overlays
   ```

6. **objdiff GUI** (optional). To diff against the original in
   [objdiff](https://github.com/encounter/objdiff):
   ```bash
   make expected       # builds the target objects, on a verified tree
   ```
   then open the repository in objdiff. Re-run after `make split`.

## References
This project stands on the shoulders of giants. A lot of work has already been put into figuring out the inner workings of FF8 which I have liberally used when starting with this project. A shoutout to the decomp community as well, this project wouldn't be possible without all the work that has been put in and the tools that have developed.

This fork is built on [ff8-decomp](https://github.com/roengstrom/ff8-decomp) by roengstrom and
its contributors. Everything up to the fork, and everything brought in from upstream since, is
their work.

- [deling](https://github.com/myst6re/deling)
- [hyne](https://github.com/myst6re/hyne)
- [FF8UltimateEditor](https://github.com/HobbitDur/FF8UltimateEditor)
- [OpenVIII](https://github.com/MaKiPL/OpenVIII-monogame)
- [FF8 Modding Wiki](https://hobbitdur.github.io/FF8ModdingWiki/)
- [Qhimm Wiki](https://qhimm-modding.fandom.com/wiki/FF8)
- [maspsx](https://github.com/mkst/maspsx)
- [splat](https://github.com/ethteck/splat)
- [decomp.me](https://decomp.me/)

## License

The decompilation (`src/`, `include/`, `config/`) and the tools are released under CC0 1.0
([LICENSE](LICENSE)). The native port in `port/` is GPL-3.0-or-later ([port/LICENSE](port/LICENSE));
`port/README.md` explains the split.

This project does not contain any game assets or copyrighted material. It is a clean-room decompilation for educational and preservation purposes. You must provide your own copy of the game to build.
