local ffi = require('ffi')
local mem = ffi.cast('uint8_t*', PCSX.getMemPtr())
local function w(a) a = bit.band(a, 0x1fffff) return mem[a] + mem[a+1]*256 + mem[a+2]*65536 + mem[a+3]*16777216 end
local f, start, seen = 0, 0, 0
c0 = PCSX.addBreakpoint(0x800BAEE8, 'Exec', 4, 'f', function() f = f + 1 return true end)
c1 = PCSX.addBreakpoint(0x800C2CBC, 'Exec', 4, 'i', function() local r = PCSX.getRegisters().GPR.n start = r.a0 startS0 = r.s0 return true end)
c2 = PCSX.addBreakpoint(0x800C15EC, 'Exec', 4, 's', function()
  local r = PCSX.getRegisters().GPR.n
  local a1 = r.a1
  if bit.band(bit.bxor(a1, startS0), 0xffffffff) == 0 then seen = seen + 1
    print(string.format('PROBE frame %d code %02x value %08x cursor %08x s0 at the call %08x', f, bit.band(r.a0, 0xff), a1, start, startS0)) end
  return true
end)
