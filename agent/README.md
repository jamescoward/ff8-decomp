# Agent loop

A scheduled task runs `agent/orchestrator.md` in a cloud container, once per lane. The orchestrator picks
functions with `tools/agent/pick.py` and hands each one to `tools/agent/pi_pilot.py`, which runs
a worker on a cheap model through pi (`agent/worker.md` is its instructions), checks the result
with `tools/agent/lint.py` and `make verify`, and has Opus review it against `agent/review.md`.
The driver commits what passes, in batches, on a branch of its own for the run,
`agent-run-<lane>-<date>`, and the orchestrator checks those commits and gives hints. At the end of the run it opens a pull request that explains
each change in plain English, and squash-merges it once `make full` reports Match.

The scheduled task wakes a relay session, which starts the run in a fresh session on the
ff8-decomp environment with the repository checked out. A scheduled task can't pick the
repository itself, which is why the relay is there.

| File | Purpose |
|------|---------|
| `agent/orchestrator.md` | What one scheduled run does |
| `agent/worker.md` | How a worker matches one function |
| `tools/agent/pi_pilot.py` | Runs workers through pi, one function or a batch; checks, reviews, commits and records |
| `agent/review.md` | What a match must pass before it's committed |
| `agent/state/<binary>.json` | Attempts and results per function, one file per binary |
| `agent/runs/<branch>.md` | Each run's log: a row per function and the run summary. `before-lanes.md` holds every run before lanes |
| `tools/agent/pick.py` | Picks the next function; records results; `stats` for progress |
| `tools/agent/lint.py` | Mechanical checks on the diff |
| `port/tools/host_trace.py` | Runs the host port and writes the functions with no C it reached to `agent/traces/host_boot.txt` |
| `tools/agent/setup-cloud.sh` | Container setup: toolchain, pi, disc from R2, verified build |
| `tools/fetch_disc.sh` | Copies the disc from R2; CI uses it too |
| `tools/dedup/fingerprint.py` | Groups byte-identical functions across binaries, so a run matches one of each |
| `tools/dedup/propagate.py` | Gives a new match's identical copies in effect overlays the same C |

## Lanes

Each lane owns a set of binaries (`LANES` in `tools/agent/pick.py`): `core` (main, field,
battle and everything no other lane owns), `world`, `menu` and `effects`. A run works in one
lane, so runs in different lanes can go at the same time without picking the same function.
Each lane has its own branches, pull requests and run logs, and records go into one state
file per binary, so lanes rarely edit the same file. Only `core` runs the port's trace and
answers port requests. Lanes merge into `main` on their own; a run merges `main` in again
before its final check, and reverts its own commits that conflict with another lane's.

To run more lanes, give each its own scheduled task whose relay names the lane and the hours
between its runs (see the orchestrator's "Lanes").

Since 23 December 2026 only `effects` is scheduled: `core`, `world` and `menu` have no
functions left that a run can take. Start one of them by hand if the port, a config split or a
new kind of match gives it work again. Two effects runs can go at once when each one's
instructions name the overlays it may work on. The native port has its own scheduled sessions,
which work through Phase E of `docs/port-plan.md`.

## Pausing

Open an issue with the label `agents-paused`, or a title starting with "agents-paused", and
every run stops at its first step without changing anything. Close the issue to start the
loop again.

## Cloud environment

- Setup script: `bash tools/agent/setup-cloud.sh`
- Secrets: `R2_ENDPOINT`, `R2_BUCKET`, `FF8_DISC_PREFIX`, `AWS_ACCESS_KEY_ID`,
  `AWS_SECRET_ACCESS_KEY`, `OPENCODE_API_KEY`
- Network secret: the Command Code key for `api.commandcode.ai`. The proxy adds it to requests, and
  `tools/agent/pi-models.json` lists its models
- Network: the R2 endpoint and `opencode.ai`, plus the package registries, GitHub and the
  Ubuntu archive.
- pi is the npm package `@earendil-works/pi-coding-agent` (it used to be
  `@mariozechner/pi-coding-agent`, which lists different models). The setup script installs it.

## Order of work

Getting the native port running comes first. Each run builds the port for the host, runs it
from the disc and records the functions with no C it reached (`port/tools/host_trace.py`,
`agent/traces/host_boot.txt`). `pick.py` offers those first, in the order the program reached
them, then the functions the emulator's traces saw, then the rest of what the port's link
needs outside the effect overlays. A function on that path that is large or was stuck before is `port_c`: the worker tries
a short match and otherwise writes a NON_MATCHING block that `tools/portability/equiv.py` must
agree with, since the port only needs C that behaves the same. The orchestrator also answers
the port's requests (`docs/port-requests.md`) that need no decision.

After that, core game (field, battle, world, menus), effect overlays last: a port can run
battles without their spell animations, and the effect overlays aren't split or surveyed
until the rest is done. Inside each tier, overlays closest to finished go first, and small
functions before large ones. Change `TIERS` in `pick.py` to reorder.
