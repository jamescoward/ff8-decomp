-- Starts the game where a scenario fixture of the native port does (port/runtime/scenario.c),
-- and writes main RAM at chosen frames of the scenario's mode, to compare with the port's
-- (docs/port-plan.md task C8).
-- Needs the interpreter (-interpreter -debugger); the dynarec doesn't stop on breakpoints.
--
-- Like the port, it presses Cross about twice a second from power-on, which ends the intro and
-- chooses NEW GAME on the title menu, whose hand it moves there from Continue when the menu
-- sets it. The game then sets up a new game.
--
-- EMU_SCENARIO names the file the port wrote with --scenario-pokes. Its lines are
--   ADDRESS HEXBYTES    put the bytes at the address
--   seed N              call the game's srand with N
--   disc N              the disc in the drive isn't the first: put the bytes there before main looks
--                       whether it is the one a new game wants, too
--   pad FRAME BUTTONS   hold these buttons on pad 1 from that frame on, counted as EMU_RAM_AT counts
--                       them, as the game's pad word has them (0x0040 Cross, 0x1000 Up, 0 none)
--   stick FRAME X Y     pad 1 is a DualShock, and from that frame on its left stick is at X, Y (0 to 255)
--   effect N AT MONSTERS  show battle effect N, which runs at the address AT, in place of every action's, or of the
--                       monsters' only when MONSTERS is 1, as the port does (port_effect_load)
-- They are applied where main is about to enter the first mode of a new game, which is where
-- the port applies the fixture.
-- EMU_MARK is "ADDRESS SIGNATURE [LEAD],...": a function each mode calls first thing in each frame, and the
-- first bytes of its code, since overlays share addresses (sigs.py). The port counts the same
-- calls (port_scenario_frame), in whichever mode the game is. LEAD is how many frames before its own a pad
-- line is held in that mode (default 0). The PS1 has read the pad shortly after the vblank, so a mode that
-- looks at it right after waiting for one sees the read before.
-- EMU_RAM_AT is "FRAME:FILE,FRAME:FILE,...": when the function is entered for the FRAMEth time,
-- counted from 1, write main RAM (2 MiB) to FILE. The emulator quits after the last one.
-- EMU_SEED_AT, when set, is "ADDRESS SIGNATURE,...": functions that start a random sequence of the
-- overlay's own from their first argument, a vblank count. They get the seed instead, as in the
-- port (port_scenario_seed).
-- EMU_SHOTS, when set, names a directory: each of those frames is also written there as
-- fFRAME.raw, a screenshot in the form drive.lua writes (tools/emu/run.py turns it into a PNG).
-- EMU_EFFECT_SHOTS, when set, is "N OFFSET,OFFSET,...": the first time battle effect N runs, take a screenshot that
-- many frames after its start, into EMU_SHOTS, and quit after the last one.
-- EMU_EFFECT_FILM, when set, is "N FRAMES": from where battle effect N is loaded until that many frames after its start,
-- write every picture the console shows into EMU_SHOTS, once each time it changes, as pNNNNN.raw. Then write film.txt there, which has a
-- line for each, "NAME WIDTH HEIGHT VBLANK FRAME" with the frame counted from the effect's start, and quit.
local ffi = require('ffi')
local mem = ffi.cast('uint8_t*', PCSX.getMemPtr())

-- The top of the loop in main (src/main.c) that reads g_gameMode and runs that mode.
local MODE_LOOP = 0x8001200C
local SRAND = 0x80047D04
-- Where main, once a new game is set up, starts to compare the disc in the drive with the one the game wants.
local DISC_CHECK = 0x80011FA0

-- In the title menu (menusav.ovl), right after it puts the hand on Continue: the call that
-- follows the store to the menu's titleCursor, with the first bytes of its code and the
-- field's offset. The menu's state is in s4 there.
local TITLE_HAND_SET = 0x801E31F0
local TITLE_HAND_SIG = '9dab070c000000005c008596'
local TITLE_CURSOR = 0x50

local function rd8(a) return mem[bit.band(a, 0x1fffff)] end
local function wr8(a, value) mem[bit.band(a, 0x1fffff)] = value end

local function matches(a, sig)
  for i = 0, #sig / 2 - 1 do
    if rd8(a + i) ~= tonumber(sig:sub(i * 2 + 1, i * 2 + 2), 16) then return false end
  end
  return true
end

local function rd32(a) return rd8(a) + rd8(a + 1) * 0x100 + rd8(a + 2) * 0x10000 + rd8(a + 3) * 0x1000000 end

local pokes, pads, sticks, seed, disc, forced = {}, {}, {}, nil, nil, nil
for line in io.lines(os.getenv('EMU_SCENARIO')) do
  local addr, bytes = line:match('^(%x%x%x%x%x%x%x%x)%s+(%x+)')
  if addr then
    pokes[#pokes + 1] = { at = bit.band(tonumber(addr, 16), 0x1fffff), bytes = bytes }
  elseif line:match('^seed%s') then
    seed = tonumber(line:match('^seed%s+(%d+)'))
  elseif line:match('^disc%s') then
    disc = tonumber(line:match('^disc%s+(%d+)'))
  elseif line:match('^effect%s') then
    local number, at, monsters = line:match('^effect%s+(%d+)%s+(%x+)%s+(%d)')
    forced = { number = tonumber(number), at = tonumber(at, 16), monsters = monsters == '1' }
  elseif line:match('^pad%s') then
    local frame, buttons = line:match('^pad%s+(%d+)%s+(%d+)')
    pads[#pads + 1] = { frame = tonumber(frame), buttons = tonumber(buttons) }
  elseif line:match('^stick%s') then
    local frame, x, y = line:match('^stick%s+(%d+)%s+(%d+)%s+(%d+)')
    sticks[#sticks + 1] = { frame = tonumber(frame), x = tonumber(x), y = tonumber(y) }
  end
end

local shots = os.getenv('EMU_SHOTS')

local dumps = {}
for frame, path in (os.getenv('EMU_RAM_AT') or ''):gmatch('(%d+):([^,]+)') do
  dumps[#dumps + 1] = { frame = tonumber(frame), path = path }
end

-- 0 before the mode loop is reached, 1 while srand runs, 2 once the scenario has started.
local state = 0
local vsyncs = 0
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

scenarioVsync = PCSX.Events.createEventListener('GPU::Vsync', function()
  if state == 0 and vsyncs % 32 < 4 then
    pad.setOverride(CROSS)
  elseif state < 2 then
    pad.clearOverride(CROSS)
  end
  vsyncs = vsyncs + 1
end)

scenarioTitle = PCSX.addBreakpoint(TITLE_HAND_SET, 'Exec', 4, 'title hand', function()
  if state == 0 and matches(TITLE_HAND_SET, TITLE_HAND_SIG) then
    local menu = PCSX.getRegisters().GPR.n.s4
    mem[bit.band(menu + TITLE_CURSOR, 0x1fffff)] = 0
  end
  return true
end)
local saved = {}
local frames, nextDump, nextPad = 0, 1, 1

local function applyPokes()
  for _, p in ipairs(pokes) do
    for i = 0, #p.bytes / 2 - 1 do
      mem[p.at + i] = tonumber(p.bytes:sub(i * 2 + 1, i * 2 + 2), 16)
    end
  end
end

if disc then
  scenarioDisc = PCSX.addBreakpoint(DISC_CHECK, 'Exec', 4, 'scenario disc', function()
    if state == 0 then applyPokes() end
    return true
  end)
end

scenarioStart = PCSX.addBreakpoint(MODE_LOOP, 'Exec', 4, 'scenario start', function()
  local regs = PCSX.getRegisters()
  if state == 0 then
    applyPokes()
    if seed then
      -- Run srand(seed) and come back here: the BIOS keeps the seed, wherever it likes.
      for i = 0, 31 do saved[i] = regs.GPR.r[i] end
      regs.GPR.n.a0 = seed
      regs.GPR.n.ra = MODE_LOOP
      regs.pc = SRAND
      state = 1
      return true
    end
  elseif state == 1 then
    for i = 0, 31 do regs.GPR.r[i] = saved[i] end
  end
  if state < 2 then
    state = 2
    hold(0)
    print(string.format('SCENARIO started at vsync %d, %d pokes', vsyncs, #pokes))
  end
  return true
end)

scenarioSeeds = {}
for addr, sig in (os.getenv('EMU_SEED_AT') or ''):gmatch('(%x+)%s+(%x+)') do
  local at = tonumber(addr, 16)
  scenarioSeeds[#scenarioSeeds + 1] = PCSX.addBreakpoint(at, 'Exec', 4, 'scenario seed', function()
    if state == 2 and seed and matches(at, sig) then PCSX.getRegisters().GPR.n.a0 = seed end
    return true
  end)
end

-- The battle loads each effect with func_800BD5B0, which takes its number. D_800F16A4 points at the action: who does
-- it, and the command. A summon's effect only takes the place of a summon's, one that runs at 0x801B0000 can take
-- the place of any, and Duel, Shot and Blue Magic keep theirs.
local EFFECT_LOAD, EFFECT_LOAD_SIG, ACTION = 0x800BD5B0, 'e0ffbd271400b1af21888000', 0x800F16A4
local KEEPS_ITS_EFFECT = { [11] = true, [14] = true, [15] = true }
local SUMMON, AT_801B0000, FIRST_MONSTER = 0xFE, 250, 3
local wanted, offsets = (os.getenv('EMU_EFFECT_SHOTS') or ''):match('(%d+)%s+(.+)')
local shotAt, loaded, effectStart, nextShot = {}, nil, nil, 1
wanted = tonumber(wanted)
local filmed, filmFrames = (os.getenv('EMU_EFFECT_FILM') or ''):match('(%d+)%s+(%d+)')
filmed, filmFrames = tonumber(filmed), tonumber(filmFrames)
local filming, filmStart, filmList, filmLast = false, nil, {}, nil
for offset in (offsets or ''):gmatch('%d+') do shotAt[#shotAt + 1] = tonumber(offset) end

local function takeShot(name)
  local s = PCSX.GPU.takeScreenShot()
  local sf = io.open(shots .. '/' .. name .. '.raw', 'wb')
  sf:write(tostring(s.data))
  sf:close()
  print(string.format('SHOT %s %d %d', name, s.width, s.height))
end

if filmed then
  scenarioFilm = PCSX.Events.createEventListener('GPU::Vsync', function()
    if not filming then return end
    local s = PCSX.GPU.takeScreenShot()
    local data = tostring(s.data)
    if data ~= filmLast then
      filmLast = data
      local name = string.format('p%05d', #filmList)
      local sf = io.open(shots .. '/' .. name .. '.raw', 'wb')
      sf:write(data)
      sf:close()
      filmList[#filmList + 1] = { name, s.width, s.height, vsyncs, frames }
    end
    if filmStart and frames >= filmStart + filmFrames then
      local list = io.open(shots .. '/film.txt', 'w')
      for _, p in ipairs(filmList) do
        list:write(string.format('%s %d %d %d %d\n', p[1], p[2], p[3], p[4], p[5] - filmStart))
      end
      list:close()
      filming = false
      PCSX.quit(0)
    end
  end)
end

if forced or wanted or filmed then
  scenarioEffect = PCSX.addBreakpoint(EFFECT_LOAD, 'Exec', 4, 'scenario effect', function()
    if state < 2 or not matches(EFFECT_LOAD, EFFECT_LOAD_SIG) then return true end
    local regs, action = PCSX.getRegisters(), rd32(ACTION)
    local entity, command = rd8(action), rd8(action + 1)
    local number = regs.GPR.n.a0
    if forced and (forced.at == 0x80190000) == (command == SUMMON) and not KEEPS_ITS_EFFECT[command] and
        (command ~= AT_801B0000 or forced.at == 0x801B0000) and (not forced.monsters or entity >= FIRST_MONSTER) then
      number = forced.number
      regs.GPR.n.a0 = number
      -- The four effects of Gilgamesh, 327 to 330, look at the action's number to tell which one they are.
      wr8(action + 6, bit.band(number, 0xff))
      wr8(action + 7, bit.rshift(number, 8))
    end
    loaded = number
    if number == filmed and not filmStart then filming = true end
    print(string.format('EFFECT %d loads in frame %d, entity %d, command %d', number, frames, entity, command))
    return true
  end)
  scenarioEffectStarts = {}
  for _, at in ipairs({ 0x801A0000, 0x80190000, 0x801B0000 }) do
    scenarioEffectStarts[#scenarioEffectStarts + 1] = PCSX.addBreakpoint(at, 'Exec', 4, 'effect start', function()
      if state == 2 and loaded then
        print(string.format('EFFECT %d starts in frame %d', loaded, frames))
        if loaded == wanted and not effectStart then effectStart = frames end
        if loaded == filmed and not filmStart then filmStart = frames end
        loaded = nil
      end
      return true
    end)
  end
end

-- The emulator's pad has no stick to set from here, so the game finds a DualShock's answer where libpad has put the digital
-- pad's: its kind, the two bytes of buttons, the right stick and the left.
local RECORD_PAD, PAD_BUFFER, DUALSHOCK, CENTER = 0x800275D4, 0x80082DD0 + 0x188, 0x73, 0x80
local stickLead = 0
if #sticks > 0 then
  scenarioStick = PCSX.addBreakpoint(RECORD_PAD, 'Exec', 4, 'scenario stick', function()
    if state < 2 then return true end
    local x, y = CENTER, CENTER
    for _, s in ipairs(sticks) do
      if s.frame <= frames + stickLead then x, y = s.x, s.y end
    end
    local at = bit.band(PAD_BUFFER, 0x1fffff)
    mem[at + 1] = DUALSHOCK
    mem[at + 4], mem[at + 5], mem[at + 6], mem[at + 7] = CENTER, CENTER, x, y
    return true
  end)
end

scenarioMarks = {}
for addr, markSig, lead in (os.getenv('EMU_MARK') or ''):gmatch('(%x+)%s+(%x+)%s*(%d*)') do
  local markAddr = tonumber(addr, 16)
  lead = tonumber(lead) or 0
  scenarioMarks[#scenarioMarks + 1] = PCSX.addBreakpoint(markAddr, 'Exec', 4, 'scenario frame', function()
    if state < 2 or not matches(markAddr, markSig) then return true end
    frames = frames + 1
    stickLead = lead
    while pads[nextPad] and pads[nextPad].frame <= frames + lead do
      hold(pads[nextPad].buttons)
      nextPad = nextPad + 1
    end
    while effectStart and shotAt[nextShot] and frames >= effectStart + shotAt[nextShot] do
      takeShot(string.format('f%05d', shotAt[nextShot]))
      nextShot = nextShot + 1
      if not shotAt[nextShot] and #dumps == 0 then PCSX.quit(0) end
    end
    local d = dumps[nextDump]
    if d and frames == d.frame then
      local f = io.open(d.path, 'wb')
      f:write(ffi.string(mem, 0x200000))
      f:close()
      print(string.format('SCENARIO frame %d at vsync %d written to %s', frames, vsyncs, d.path))
      if shots then takeShot(string.format('f%05d', frames)) end
      nextDump = nextDump + 1
      if nextDump > #dumps then PCSX.quit(0) end
    end
    return true
  end)
end
print(string.format('SCENARIO armed: %d pokes, %d dumps', #pokes, #dumps))
