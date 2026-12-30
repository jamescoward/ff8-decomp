local ffi = require('ffi')
local mem = ffi.cast('uint8_t*', PCSX.getMemPtr())
local function w(a) a = bit.band(a, 0x1fffff) return mem[a] + mem[a+1]*256 + mem[a+2]*65536 + mem[a+3]*16777216 end
local n = 0
probe = PCSX.addBreakpoint(0x801A21E4, 'Exec', 4, 'probe', function()
  if w(0x801A21E4) == 0 then return true end
  local r = PCSX.getRegisters().GPR.n
  if bit.band(r.a2, 0x1f000000) == 0 and w(r.a2 + 8) == 0 then return true end
  n = n + 1
  if n < 400 then print(string.format('PROBE %d a2 %08x scale %x pad %x ra %x', n, r.a2, w(r.a2 + 8), w(r.a2 + 0x14), r.ra)) end
  if n == 400 then PCSX.quit(0) end
  return true
end)
