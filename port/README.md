# Native port

This directory holds the native port of the game (New 3DS first). It builds the C under `src/`
for another CPU and replaces the Psy-Q SDK. The work order is in
[docs/port-plan.md](../docs/port-plan.md), and the SDK choice is explained in
[docs/sdk-replacement.md](../docs/sdk-replacement.md).

## Licence

Everything in `port/` is GPL-3.0-or-later ([LICENSE](LICENSE)), except the submodules and
third-party code inside it, which keep their own licences:

- `port/psyz/`: PSY-Z. MPL 2.0 for `psyz/src/psyz/` and `psyz/src/platform/`, MIT for the rest.
  Its files keep their own licence when the port links them, and changes to its MPL files are
  published under MPL 2.0.

The rest of the repository (the decompilation in `src/`, `include/` and `config/`, and the
tools) stays CC0, so matched code can still go upstream. Code may move from the CC0 side into
`port/`, never the other way.

The port is GPL so that it can reuse code from
[ff9-3ds](https://github.com/maurizi/ff9-3ds) (GPL-3.0-or-later, with some GPL-2.0-or-later
code from Mednafen). When you copy or adapt a file from another project:

- keep its copyright and licence header, and add one saying it was changed and where it came
  from (repository and commit);
- check its licence fits GPL-3.0 before you copy it (MIT, BSD, CC0, MPL 2.0 and
  GPL-2.0-or-later do; GPL-2.0-only and AGPL do not);
- note it in the list below.

### Code taken from other projects

None yet.

Anyone given a build of the port must be able to get its full source, including this
directory and the PSY-Z commit it was built with. No build may contain game data.
