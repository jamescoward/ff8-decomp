# Final Fantasy X on the New 3DS: early notes

Notes from 25 December 2026 for a possible later project. Nothing has been built or run, and nothing here
is a plan of work for this repository. The file stands on its own, so it can move to a new repository.

"Checked" means read in a project's own files. "Reported" means it came from a web search summary.
"Guess" means nobody has measured it.

## Where we stand

- The target is the New 3DS family only, and the test console is a New 2DS XL.
- The disc is the PAL version, which has the International content (Dark Aeons, Penance, Expert Sphere Grid).
- The work should run in the cloud if possible, without a PC.
- It looks possible as a cut-down version (guess). The main risk is drawing the 3D scenes fast enough, not the
  decompilation.
- The first step would be a graphics test, which needs no decompiled code.
- FF7 is still the next decompilation planned in `docs/lessons.md`.

## What already exists

| Project | What it is | State |
|---|---|---|
| [khasinski/final-fantasy-x-decomp](https://github.com/khasinski/final-fantasy-x-decomp) | Matching decompilation, PAL (`SCES_504.90`), MIT licence | Checked at `077cede`: see below. Not built here |
| [Luminayr's fork of it](https://github.com/Luminayr/final-fantasy-x-decomp) | The same | Not looked at again. The main project is now further than the fork was reported to be |
| [ps2-native-recomp](https://github.com/exoteric33/ps2-native-recomp) | Turns a PS2 disc into a PC program automatically | Checked: MIT. Its README lists the Japanese International version as playing well, a third of the way in |
| [Squall1904/ffx-recomp](https://github.com/Squall1904/ffx-recomp) | PAL version of FFX built on that engine | Checked at `218d562`: Windows, or Linux through Proton |
| [ps2-port-engine](https://github.com/danielgomesvieira2000/ps2-port-engine) | Tools and a host for PC ports of PS2 games | Checked at `70c5413`: MIT. See below. It doesn't mention FFX |

FFX Recomp's licence allows reading and private use, but not publishing changed versions or a project made from
parts of it outside its own GitHub forks. Any tool of ours should start from the MIT engine instead.

### The decompilation

Read in its own files on 25 December 2026, at `077cede`. The numbers are the project's, and nobody here has built it, which
takes the PAL disc and Docker.

- Its README says that all 11,416 functions of the main program that can be decompiled match, with 196 more kept as
  handwritten assembly. All 584 battle effect overlays match too, as do the VU1 microcode and the sound module.
- The C is there: about 3,900 files and 420,000 lines. About 110 of the files have inline assembly, which a port has to
  replace. The project tracks other workarounds for matching as "debt".
- The licence is MIT, so a port may build on it and be published, with the credit kept. The newlib sources in it have
  licences of their own.
- `docs/PORTABILITY.md` lists what a port has to replace, and `tools/portcheck.py` and `tools/lp64check.py` check for it.
  Much of it is about 64-bit pointers, which a 3DS doesn't have. What stays: buffers and address tests at fixed
  addresses, the scratchpad, the hardware registers, and the DMA packets that a new renderer replaces.

So the decompilation is no longer in the way. The renderer is the project, and the graphics test below is still the
first step. The code can now also be read to see what each scene draws and how, beside the captured frames.

### ps2-port-engine

Its docs and tools were read on 28 December 2026, at `70c5413`. Nothing was run. It makes PC ports, first of Burnout 3, and draws with Vulkan
or Direct3D 11, so its renderer is no use on a 3DS. These parts are:

- **What costs.** In the game they measured, it was running the PS2's vector unit programs on the CPU, not the drawing
  (`docs/NATIVE_RENDERER.md`). Their answer is a native version of each program on the graphics chip, known by the hash of its code, with
  the game's own data going in. FFX has a fixed set of these programs, so the same should work.
- **Working those programs out.** `tools/vutrans` runs one symbolically, finds what it does to each vertex, writes that as a shader and
  checks it bit for bit against the original (`docs/VU_TRANSLATOR.md`). Programs that clip, and skinning, are still done by hand there. Its
  shaders are GLSL, and the 3DS's vertex shaders have far less room and precision, so its output is a description to work from.
- **Recording a scene** and playing it back with timings (`--gs-replay` in `docs/PORTING.md`), for steps 1 and 2 of the graphics test.
- **Counting what each program costs**, so that the most expensive is done first.

`docs/RENDERER_ROADMAP.md` compares three other ports of PS2 games. Two of them are GPL and AGPL: ideas only.

### Twilight Princess 3D

[twilight-princess-3d](https://github.com/EstebanPdN/twilight-princess-3d): a GameCube game as a native program on the New 3DS, released on
24 December 2026. Its source and docs were read on 28 December 2026, at `fc61486`. Nothing was run, and the figures are the project's own.

- **How fast it is.** Measured on a real New 3DS: the first beta averaged 23.4 pictures a second over 277 rooms, 12.5 in the slowest.
  Version 1.0, a month later, holds 30 in all 303, and 1.1 averages 57 in 14 places with 3D off. So the console can draw a large 3D game of that
  time. FFX is still another job: this port began from a decompilation that already ran natively, and the PS2 draws in another way.
- **What made it fast.** The betas translated the GameCube's drawing commands while the game ran, at 58 microseconds a draw.
  Version 1.0 converts models, images and materials on the computer to what the 3DS's chip reads as it is, and a thread on core 2 writes the
  chip's registers directly (`docs/NATIVE_RENDERER.md`). Then come rooms cut into pieces, simpler models from afar made automatically, and
  the most used images kept in video memory. An FFX renderer should start there, not with a translator.
- **What the chip can do.** `docs/PICA200_NOTES.md` gathers what is known about its speed and traps, with sources, and marks what was measured on
  a console. For the graphics test: about 0.155 microseconds of GPU time for each index drawn, with their vertex programs. An emulator's GPU
  time leaves out fill, texture formats and the length of shaders.
- **Its loop is the one described below, already working**: a test build tours rooms and story scenes by itself on the console, and
  writes each picture's time, screenshots and the drawing commands (`docs/DIAGNOSTICS.md`). It also has guards against a chip or a game that
  stops, so that a run with nobody there goes on.
- **Licence**: the root and the port's own code are CC0, so they may be used, with credit all the same. Parts such as Aurora (MIT) and
  OpenDSP (BSD) have their own: see `docs/legal/THIRD_PARTY_NOTICES.md`. The author's website, with the converter that runs in the browser,
  is another repository and gives no licence: ideas only.
- It was made with Codex and Claude Code, and `AI_DEVELOPMENT.md` says openly how.

## FFX next to FF8

| | FF8 | FFX |
|---|---|---|
| Game logic | Fields took 4 to 9 ms of 33 on the console | Probably fine at 804 MHz (guess) |
| Memory | 2 MB, and 1 MB of video memory | 32 MB, and 4 MB of video memory; should fit |
| Scenery | Mostly flat pictures | Mostly real-time 3D |
| Graphics | PS1 drawing calls, through PSY-Z | PS2 vector unit programs, so it needs a new renderer |
| Movies | Small | Need converting to a smaller format |

What helps:

- Both machines are 32-bit and little-endian, so pointers and data keep their size and order.
- The 3DS's upper screen is 400x240, under half the pixels FFX draws.
- The vector unit code may be small. Checked: the 59 VU1 programs FFX Recomp lists all come from two 16 KiB images.
- [GTA III and Vice City run on the New 3DS](https://www.gamebrew.org/wiki/REGTA_3DS), though busy scenes drop
  frames (reported).

What doesn't:

- The New 3DS has a faster CPU and more memory than the first 3DS, but
  [the same graphics chip](https://www.nintendolife.com/news/2016/03/digital_foundry_breaks_down_the_improved_performance_of_new_3ds).
- The ARM11 has nothing like the PS2's vector units. Animation has to go to the 3DS's vertex shaders or its spare cores.

## The graphics test

Record what the game asks the PS2's graphics chip to draw in one frame, make the New 3DS draw the same frame,
and time it.

1. **Capture** about ten frames: Besaid, Luca, Macalania Woods, the Thunder Plains, a plain corridor, a normal
   battle, a big spell, a summon, a large boss and a close-up cutscene.
2. **Measure** them with a script: triangles, draw calls, texture memory, layers of transparency and unusual PS2
   effects. No reliable numbers turned up in a search.
3. **Draw** them on the 3DS. Compare the picture with the original first, in Azahar, then time it on the console.
   Azahar's times are only a guide.
4. **Test the 3D maths separately.** The PS2 has already placed and animated everything in a captured frame, so
   step 3 alone looks too good. Animate several characters with realistic vertex and bone counts, and add that time.
5. **Cut until it fits.** Time each frame as it is, with half-size textures, with fewer triangles and without the
   expensive effects, to see which cuts help.

Do one frame of Besaid through every step before capturing the rest.

At 30 pictures a second a frame has 33 ms. These limits are rough:

| Time to draw a frame | What it would mean |
|---|---|
| Under about 25 ms | Close to the original, with smaller textures |
| Around 50 ms | Simpler scenery and characters, fewer effects |
| 150 ms or more | Rebuilt scenes, closer to a demake than a port |

## Capturing in the cloud

The idea is to run the game with ps2-native-recomp in a cloud session and export frames from it.

Checked in the copy of the engine inside FFX Recomp:

- It builds on Linux and can run without a window.
- It needs no BIOS image.
- It can already capture one frame's work for timing (`PS2_GPU_BENCH`). That is stored in the engine's own
  form, so an exporter still has to be written.

Not known yet:

- Whether the PAL disc runs on the MIT engine without FFX Recomp's changes. FFX Recomp expects the English disc,
  SCES-50490, with SHA-1 `fdb6ca34f8402569234b1679896280b85a535bce`.
- Whether it draws correctly without a graphics card. It needs Vulkan, so a cloud session would use Mesa's software
  driver. It may be slow, which doesn't matter for single frames.
- How to reach the later scenes: saves near each one, or scripted input.

If this fails, [PCSX2's GS dumps](https://wiki.pcsx2.net/PCSX2_Documentation/GSdx_Debug) hold the same information.
They need a PC, the console's BIOS and saves.

The disc image could sit in private storage, as FF8's does for CI. Captures and converted frames contain game data,
so they stay private and out of git.

## An agent loop on a real console

The owner's idea (25 December 2026). Once a renderer draws the frames right, making them fast enough is a job with a number
for a goal, so agents could work on it unattended, with the owner's New 2DS XL as the judge. It comes after the first renderer
and the first timings on the console, which show whether it is worth building.

One round:

1. Take a fixed set of test frames, such as the ones captured above.
2. Make one change: smaller textures, fewer draw calls, simpler models.
3. Run it on the console. Measure the time of the CPU and the GPU, over several runs, and compare the picture with the reference.
4. Keep the change if it is faster by more than the runs differ among themselves, and the picture holds. Otherwise undo it.
   Write down what was tried either way, so that no later round tries it again.

**In batches, to save quota** (the owner, 27 December 2026). The slow part is the console's, so no agent waits for it:

1. A session reads a short table of the last results, chooses what to try next, and builds a batch, some ten versions, each
   with one change.
2. It leaves the builds with a list of what to measure in the private storage that the Mac reads, and ends.
3. The Mac runs the whole batch on the console, overnight for example, and puts back the times, the pictures and a table.
4. The next session starts from that table, and opens logs and pictures only where something is odd. That is one or two short
   sessions a day.

At some 30 seconds a test, a night has room for about 1,000. To make more of it: leave out in the cloud what crashes or draws
wrong in the emulator, put several versions in one build and switch between them while it runs, and try a change on a
few typical scenes before the whole set.

What may change is decided in three layers (the owner, 27 December 2026):

1. **What nobody can see**, such as a better order of drawing. It helps every scene and needs no decision.
2. **Rules for the whole game**, such as halving textures or simpler models for characters far away. The owner decides each once.
3. **Scene by scene**, only for those still too slow after that: pictures from before and after with the time saved, and the owner
   chooses what may go. How many scenes end up here decides how long the work takes, so time one quiet scene and one busy
   one in the graphics test.

Every version's pictures are compared with the reference too, or a loop after milliseconds will learn to leave things out.
The first renderer, before any loop, will cost far more than the loop. FF8 tries all of this first: the same storage, Mac and
rules, for battles at 30 pictures a second (`docs/port-plan.md`).

What keeps it honest:

- **The time comes from the console.** Azahar's times are only a guide, and a loop would learn the emulator's quirks. Azahar
  is still good for finding crashes and wrong pictures before a build goes to the console.
- **Two kinds of change.** Those that don't show may go in by themselves, within a limit on how far the picture may differ.
  That limit is on the total drift from the reference, not on each step. Cuts that show are saved as pictures from before and
  after, with the time they save, and the owner chooses. How the game feels isn't a number.
- **Frames it never sees.** Some scenes are kept back and only timed now and then, so that the gains aren't only for the test set.
- **Moving scenes too.** Single frames leave out animation and loading, so time those separately.

What it runs on:

- FF8's port has a start: `port/tools/hwrun.py` and `port/runtime/3ds/agent.c`. The console connects to a computer on the same
  network, takes a run or a new build, sends back frames, sound and its log, and starts itself again under Luma3DS. It has only
  been tried in Azahar, and starting itself again hasn't been tried at all.
- ff9-3ds had a hardware harness first (its `docs/hardware-harness.md`), and ours follows it. Credit it.
- Both are GPL. Write a new one for FFX, or put the FFX port under the GPL too.
- A cloud session can't reach a console at home. A computer there, such as the owner's Mac, has to run the session or
  pass the runs on.
- After a crash somebody has to start the console again by hand. Runs overnight need an answer to that first: a watchdog that
  ends a hung program, and a loop that stops cleanly when the console no longer answers.

The first step needs no FFX: try `hwrun.py` with FF8 on the console.

## If the test goes well

- Convert textures, models and movies from the player's own disc, and never ship game files.
- Halving the textures is easy to automate. Simplifying faces and joints automatically may damage them, so expect
  work by hand.
- Summons, water and full-screen effects are likely to be the hardest.
- Leave out stereoscopic 3D, which draws everything twice.
- What carries over from FF8: the workflow, the lessons in `docs/lessons.md`, the console kits and the Azahar tools.
  The PS1 memory layout and PSY-Z don't. The port tools here are GPL, so check each one's licence before copying it.

## Open questions

1. Which English PAL disc is it, and does its SHA-1 match the one above?
2. Does the decompilation build from our disc, and match?
3. How many triangles does a typical scene draw?
4. Does the PAL disc run in a cloud session?
