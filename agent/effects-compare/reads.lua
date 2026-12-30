local ffi = require('ffi')
local mem = ffi.cast('uint8_t*', PCSX.getMemPtr())
local function w(a) a = bit.band(a, 0x1fffff) return mem[a] + mem[a+1]*256 + mem[a+2]*65536 + mem[a+3]*16777216 end
local v, f, at, ended = 0, 0, nil, 0
rv = PCSX.Events.createEventListener('GPU::Vsync', function() v = v + 1 end)
rf = PCSX.addBreakpoint(0x800BAEE8, 'Exec', 4, 'f', function() f = f + 1 return true end)
ra = PCSX.addBreakpoint(0x8009B5C4, 'Exec', 4, 'a', function()
  if f < 100 then return true end
  local r = PCSX.getRegisters().GPR.n
  local e = 0x800E19BC + r.a0 * 8
  at = { v, f, r.a0, w(e), w(e + 4) }
  return true
end)
rb = PCSX.addBreakpoint(0x8009B654, 'Exec', 4, 'b', function()
  if at then print(string.format('PROBE file %d lba %d sectors %d vsync %d frame %d took %d vsyncs %d frames', at[3], at[4], (at[5] + 2047) / 2048, at[1], at[2], v - at[1], f - at[2])) at = nil end
  return true
end)
