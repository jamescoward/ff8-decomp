# ff8-decomp

## About

This is a detached fork of [ff8-decomp](https://github.com/roengstrom/ff8-decomp), and a
work-in-progress decompilation and native port experiment for Final Fantasy VIII (PS1, USA
`SLUS_008.92`).

## This fork

This fork is an experiment in doing the decompilation and a native port with AI agents doing
most of the work. An unattended loop matches functions, writes the `NON_MATCHING` C and works
on the port, and other agents review each change before it is merged. A person sets the rules,
checks the results and makes the decisions, but has not read every line of the code.
Unreviewed agent output from this fork is not submitted upstream as pull requests or counted
as upstream progress. Anything offered upstream will be reviewed by a person first.

This fork works towards a native port of the game, starting with the New Nintendo 3DS. It
keeps the matching build: every binary still has to rebuild byte for byte. On top of that, a
function that won't match can get complete C behind a `NON_MATCHING` guard, so the port has
C for everything while the normal build keeps using the original asm.

The port will replace the Psy-Q SDK, so game code reaches the hardware only through the SDK
and uses symbols, never raw PSX addresses. `python3 tools/progress.py` counts matched
functions, NON_MATCHING ones and lines with raw addresses for each binary, and
`tools/emu/nonmatching.py` checks a NON_MATCHING function against the original in the
emulator. [AGENTS.md](AGENTS.md) has the rules.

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

The native port owes a great deal to three projects:

- [ff9-3ds](https://github.com/maurizi/ff9-3ds) by maurizi, a native 3DS port of Final Fantasy IX.
  The port's memory design, sound, movie decoding and several of its tools are adapted from it.
- [ff9-decomp](https://github.com/maurizi/ff9-decomp) by maurizi, where several of the portability
  tools come from.
- [PSY-Z](https://github.com/Xeeynamo/psyz) by Xeeynamo and its contributors, which stands in for
  Sony's SDK. The port's 3DS renderer is built on it.

[port/README.md](port/README.md) lists the code taken from other projects, file by file.

## License

The decompilation (`src/`, `include/`, `config/`) and the tools are released under CC0 1.0
([LICENSE](LICENSE)). The native port in `port/` is GPL-3.0-or-later ([port/LICENSE](port/LICENSE));
`port/README.md` explains the split.

There are no files of the game in this repository. You need your own copy of the game to build it or to play the port.

This is a project by fans. It isn't affiliated with, or endorsed by, Square Enix, Sony or Nintendo. Final Fantasy is a
trademark of Square Enix.
