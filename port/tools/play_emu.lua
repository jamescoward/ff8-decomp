-- SPDX-License-Identifier: GPL-3.0-or-later
-- Lets port/tools/play.py play the PS1 game in PCSX-Redux: does here what port/runtime/remote.c does in the port,
-- with the same orders. PLAY_ORDERS and PLAY_ANSWERS name two pipes. A frame's answer also says how many bytes a pixel
-- has: the PS1's 2, or 3 in a movie.
local ffi = require('ffi')
local mem = ffi.cast('uint8_t*', PCSX.getMemPtr())
local pad = PCSX.SIO0.slots[1].pads[1]
local BUTTON = PCSX.CONSTS.PAD.BUTTON
-- libetc's PAD* bits.
local BITS = { L2 = 0x1, R2 = 0x2, L1 = 0x4, R1 = 0x8, TRIANGLE = 0x10, CIRCLE = 0x20, CROSS = 0x40, SQUARE = 0x80,
               SELECT = 0x100, START = 0x800, UP = 0x1000, RIGHT = 0x2000, DOWN = 0x4000, LEFT = 0x8000 }

local orders = io.open(os.getenv('PLAY_ORDERS'), 'rb')
local answers = io.open(os.getenv('PLAY_ANSWERS'), 'wb')
local vblank, left = 0, 1

-- The emulator keeps to the speed of its sound.
PCSX.settings.spu.Speed = 20

local function say(text)
  answers:write(text)
  answers:flush()
end

local function hold(buttons)
  for name, value in pairs(BITS) do
    if bit.band(buttons, value) ~= 0 then
      pad.setOverride(BUTTON[name])
    else
      pad.clearOverride(BUTTON[name])
    end
  end
end

local function send_ram(addr, len)
  local at, text = bit.band(addr, 0x1fffff), {}
  for i = 0, len - 1 do text[#text + 1] = bit.tohex(mem[at + i], 2) end
  say(table.concat(text) .. '\n')
end

local function send_frame()
  local shot = PCSX.GPU.takeScreenShot()
  local data = tostring(shot.data)
  say(string.format('frame %d %d %d\n', shot.width, shot.height, #data / (shot.width * shot.height)) .. data)
end

-- Does what it is told until a run.
local function take_orders()
  say(string.format('ok %d\n', vblank))
  for line in orders:lines() do
    local name, a, b = line:match('^(%a+)%s*(%x*)%s*(%d*)')
    if name == 'run' then
      left = tonumber(a)
      if left > 0 then return end
    elseif name == 'pad' then
      hold(tonumber(a, 16))
    elseif name == 'read' then
      send_ram(tonumber(a, 16), tonumber(b))
    elseif name == 'frame' then
      send_frame()
    else
      print("play: can't use " .. line)
      break
    end
  end
  PCSX.quit(0)
end

playListener = PCSX.Events.createEventListener('GPU::Vsync', function()
  vblank = vblank + 1
  left = left - 1
  if left <= 0 then take_orders() end
end)
