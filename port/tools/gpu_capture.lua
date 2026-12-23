-- SPDX-License-Identifier: GPL-3.0-or-later
-- Loaded after tools/emu/scenario.lua by port/tools/gpu_capture.py: from frame CAPTURE_FRAME of the
-- scenario's mode on, saves the emulator's state each time the game sends the GPU a display list,
-- as CAPTURE_OUT/N.state, CAPTURE_COUNT times. The frame is counted as scenario.lua counts it.
-- With CAPTURE_TRANSITION, the address of the function that starts the transition to a battle, it
-- walks up and down until the game calls it, and CAPTURE_FRAME counts vblanks from there.
local ffi = require('ffi')
local mem = ffi.cast('uint8_t*', PCSX.getMemPtr())
local out = os.getenv('CAPTURE_OUT')
local first, count = tonumber(os.getenv('CAPTURE_FRAME')), tonumber(os.getenv('CAPTURE_COUNT'))
local markAddr, markSig = os.getenv('EMU_MARK'):match('^(%x+)%s+(%x+)')
markAddr = tonumber(markAddr, 16)
local transition = tonumber(os.getenv('CAPTURE_TRANSITION') or '', 16)
local pad = PCSX.SIO0.slots[1].pads[1]
local BUTTON = PCSX.CONSTS.PAD.BUTTON

-- The value the store instruction at the program counter is about to write.
local function stored()
  local regs = PCSX.getRegisters()
  local op = ffi.cast('uint32_t*', mem + bit.band(regs.pc, 0x1ffffc))[0]
  return tonumber(regs.GPR.r[bit.band(bit.rshift(op, 16), 31)]) % 4294967296
end

local started, frames, list, n = false, 0, 0, 0

captureStart = PCSX.addBreakpoint(0x8001200C, 'Exec', 4, 'capture start', function()
  started = true
  return true
end)

captureFrame = PCSX.addBreakpoint(markAddr, 'Exec', 4, 'capture frame', function()
  for i = 0, #markSig / 2 - 1 do
    local byte = tonumber(markSig:sub(i * 2 + 1, i * 2 + 2), 16)
    if mem[bit.band(markAddr + i, 0x1fffff)] ~= byte then return true end
  end
  if started and not transition then frames = frames + 1 end
  return true
end)

if transition then
  local walked, met = 0, false
  captureTransition = PCSX.addBreakpoint(transition, 'Exec', 4, 'transition', function()
    if started then met = true end
    return true
  end)
  captureWalk = PCSX.Events.createEventListener('GPU::Vsync', function()
    if not started then return end
    if met then frames = frames + 1 end
    walked = walked + 1
    pad.clearOverride(BUTTON.UP)
    pad.clearOverride(BUTTON.DOWN)
    if walked > 400 and not met then
      pad.setOverride(walked % 480 < 240 and BUTTON.DOWN or BUTTON.UP)
    end
  end)
end

-- The GPU's DMA channel: the list's address, then the register that starts it.
captureList = PCSX.addBreakpoint(0x1f8010a0, 'Write', 4, 'list address', function()
  list = stored()
  return true
end)

captureSend = PCSX.addBreakpoint(0x1f8010a8, 'Write', 4, 'list start', function()
  if frames < first or n >= count or stored() ~= 0x01000401 then return true end
  local f = io.open(string.format('%s/%d.state', out, n), 'wb')
  f:write(tostring(PCSX.createSaveState()))
  f:close()
  print(string.format('CAPTURE %d list %08x', n, list))
  n = n + 1
  if n == count then PCSX.quit(0) end
  return true
end)
