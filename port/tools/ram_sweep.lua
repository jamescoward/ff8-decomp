-- SPDX-License-Identifier: GPL-3.0-or-later
-- Runs many scenario fixtures in one PCSX-Redux, for port/tools/ram_sweep.py. It does what tools/emu/scenario.lua
-- does for one, and is adapted from it (CC0). The console boots and starts a new game once. The emulator's state is
-- kept there, and each fixture starts from it, which takes seconds where a boot takes most of a minute.
-- Needs the interpreter (-interpreter -debugger).
--
-- SWEEP_JOBS names a file with a line for each fixture: "POKES FRAME:FILE,FRAME:FILE,...". POKES is what the port
-- wrote with --scenario-pokes. SWEEP_MARK and SWEEP_SEED_AT are scenario.lua's EMU_MARK and EMU_SEED_AT. SWEEP_READ is
-- "ADDRESS SIGNATURE" of the battle's function that is called when a file has been read. The log then has
--   READ JOB FRAME     such a call, and the frame it was in
--   BUFFER JOB N       which of the battle's display buffers is in use in the first frame
--   JOB N done         or "gave up", when the fixture didn't get to its last frame
local ffi = require('ffi')
local mem = ffi.cast('uint8_t*', PCSX.getMemPtr())

local MODE_LOOP = 0x8001200C -- these are explained in scenario.lua
local SRAND = 0x80047D04
local TITLE_HAND_SET = 0x801E31F0
local TITLE_HAND_SIG = '9dab070c000000005c008596'
local TITLE_CURSOR = 0x50
local VSYNC = 0x80042634 -- the SDK's, which every mode calls
local BATTLE_BUFFER = 0x800E3F78 -- D_800E3F78
local MAX_VSYNCS = 8000 -- for one fixture

local BOOTING, SEEDING, RUNNING, HALTED = 0, 1, 2, 3
local state = BOOTING
local vsyncs, began, job = 0, 0, 0
local snapshot, saved = nil, {}
local pokes, pads, dumps, seed
local frames, nextDump, nextPad

local jobs = {}
for line in io.lines(os.getenv('SWEEP_JOBS')) do
  local file, wanted = line:match('^(%S+)%s+(%S+)$')
  jobs[#jobs + 1] = { pokes = file, dumps = wanted }
end

local function matches(a, sig)
  for i = 0, #sig / 2 - 1 do
    if mem[bit.band(a + i, 0x1fffff)] ~= tonumber(sig:sub(i * 2 + 1, i * 2 + 2), 16) then return false end
  end
  return true
end

local pad = PCSX.SIO0.slots[1].pads[1]
local CROSS = PCSX.CONSTS.PAD.BUTTON.CROSS

-- The pad's own word has the two bytes the other way round from the game's.
local function hold(buttons)
  for b = 0, 15 do
    if bit.band(buttons, bit.lshift(1, bit.bxor(b, 8))) ~= 0 then
      pad.setOverride(b)
    else
      pad.clearOverride(b)
    end
  end
end

local function readJob(j)
  pokes, pads, dumps, seed = {}, {}, {}, 1
  for line in io.lines(j.pokes) do
    local addr, bytes = line:match('^(%x%x%x%x%x%x%x%x)%s+(%x+)')
    local frame, buttons = line:match('^pad%s+(%d+)%s+(%d+)')
    if addr then
      pokes[#pokes + 1] = { at = bit.band(tonumber(addr, 16), 0x1fffff), bytes = bytes }
    elseif frame then
      pads[#pads + 1] = { frame = tonumber(frame), buttons = tonumber(buttons) }
    else
      seed = tonumber(line:match('^seed%s+(%d+)')) or seed
    end
  end
  for frame, path in j.dumps:gmatch('(%d+):([^,]+)') do
    dumps[#dumps + 1] = { frame = tonumber(frame), path = path }
  end
end

-- With the CPU halted where main is about to enter the first mode: back to that state, the fixture's variables, and
-- into srand, which comes back here.
local function startJob()
  job = job + 1
  if not jobs[job] then
    PCSX.quit(0)
    return
  end
  readJob(jobs[job])
  PCSX.loadSaveState(snapshot)
  mem = ffi.cast('uint8_t*', PCSX.getMemPtr())
  for _, p in ipairs(pokes) do
    for i = 0, #p.bytes / 2 - 1 do
      mem[p.at + i] = tonumber(p.bytes:sub(i * 2 + 1, i * 2 + 2), 16)
    end
  end
  local regs = PCSX.getRegisters()
  for i = 0, 31 do saved[i] = regs.GPR.r[i] end
  regs.GPR.n.a0 = seed
  regs.GPR.n.ra = MODE_LOOP
  regs.pc = SRAND
  frames, nextDump, nextPad, began, state = 0, 1, 1, vsyncs, SEEDING
  hold(0)
  PCSX.resumeEmulator()
end

-- A state can't be saved or loaded inside a breakpoint, and the CPU only halts from one.
local function halt(andThen)
  state = HALTED
  PCSX.pauseEmulator()
  PCSX.nextTick(andThen)
end

sweepVsync = PCSX.Events.createEventListener('GPU::Vsync', function()
  if state == BOOTING then
    if vsyncs % 32 < 4 then pad.setOverride(CROSS) else pad.clearOverride(CROSS) end
  end
  vsyncs = vsyncs + 1
  if state == RUNNING and vsyncs - began > MAX_VSYNCS then
    print(string.format('JOB %d gave up at frame %d', job, frames))
    state = HALTED
    sweepLate = PCSX.addBreakpoint(VSYNC, 'Exec', 4, 'sweep late', function()
      halt(startJob)
      return false -- which removes it
    end)
  end
end)

sweepTitle = PCSX.addBreakpoint(TITLE_HAND_SET, 'Exec', 4, 'title hand', function()
  if state == BOOTING and matches(TITLE_HAND_SET, TITLE_HAND_SIG) then
    mem[bit.band(PCSX.getRegisters().GPR.n.s4 + TITLE_CURSOR, 0x1fffff)] = 0
  end
  return true
end)

sweepStart = PCSX.addBreakpoint(MODE_LOOP, 'Exec', 4, 'sweep start', function()
  if state == BOOTING then
    halt(function()
      snapshot = PCSX.createSaveState()
      startJob()
    end)
  elseif state == SEEDING then
    local regs = PCSX.getRegisters()
    for i = 0, 31 do regs.GPR.r[i] = saved[i] end
    state = RUNNING
  end
  return true
end)

sweepSeeds = {}
for addr, sig in (os.getenv('SWEEP_SEED_AT') or ''):gmatch('(%x+)%s+(%x+)') do
  local at = tonumber(addr, 16)
  sweepSeeds[#sweepSeeds + 1] = PCSX.addBreakpoint(at, 'Exec', 4, 'sweep seed', function()
    if state == RUNNING and matches(at, sig) then PCSX.getRegisters().GPR.n.a0 = seed end
    return true
  end)
end

sweepReads = {}
for addr, sig in (os.getenv('SWEEP_READ') or ''):gmatch('(%x+)%s+(%x+)') do
  local at = tonumber(addr, 16)
  sweepReads[#sweepReads + 1] = PCSX.addBreakpoint(at, 'Exec', 4, 'sweep read', function()
    if state == RUNNING and frames > 0 and matches(at, sig) then print(string.format('READ %d %d', job, frames)) end
    return true
  end)
end

sweepMarks = {}
for addr, sig, lead in (os.getenv('SWEEP_MARK') or ''):gmatch('(%x+)%s+(%x+)%s*(%d*)') do
  local at = tonumber(addr, 16)
  lead = tonumber(lead) or 0
  sweepMarks[#sweepMarks + 1] = PCSX.addBreakpoint(at, 'Exec', 4, 'sweep frame', function()
    if state ~= RUNNING or not matches(at, sig) then return true end
    frames = frames + 1
    if frames == 1 then print(string.format('BUFFER %d %d', job, mem[bit.band(BATTLE_BUFFER, 0x1fffff)])) end
    while pads[nextPad] and pads[nextPad].frame <= frames + lead do
      hold(pads[nextPad].buttons)
      nextPad = nextPad + 1
    end
    if frames == dumps[nextDump].frame then
      local f = io.open(dumps[nextDump].path, 'wb')
      f:write(ffi.string(mem, 0x200000))
      f:close()
      nextDump = nextDump + 1
      if nextDump > #dumps then
        print(string.format('JOB %d done', job))
        halt(startJob)
      end
    end
    return true
  end)
end
