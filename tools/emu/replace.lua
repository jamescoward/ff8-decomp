-- Runs the game with some functions swapped for other code, to compare against a plain run.
-- Load this before drive.lua, so the frame count starts at the reset.
--
-- The replacement code lives at 0x80200000 and above, which the game never touches. For that
-- the emulator is reset with 8 MB of RAM, and the game's SetMem(2) call at startup is changed
-- to SetMem(8), since 2 MB would make those addresses mirror the low RAM again. Needs the
-- interpreter and the debugger (-interpreter -debugger).
--
-- EMU_REPLACE names a list whose lines are
--   BLOB FILE LOADADDR            put FILE into RAM at LOADADDR (hex)
--   FUNC ADDR SIGNATURE NEWADDR NAME
--                                 when the code at ADDR starts with SIGNATURE (hex bytes),
--                                 overwrite its first two instructions with a jump to NEWADDR
-- An empty list still sets up the memory the same way, so the plain run is made like the other.
-- The BIOS clears RAM while it boots, so the blobs go in on the first frame, and again
-- whenever a patch finds one missing.
-- Prints one RAN line per FUNC when the emulator quits, with the number of calls it took over.
local ffi = require('ffi')

PCSX.settings.emulator['8Megs'] = true
PCSX.hardResetEmulator()

local mem = ffi.cast('uint8_t*', PCSX.getMemPtr())
local words = ffi.cast('uint32_t*', mem)

local function rd8(a) return mem[bit.band(a, 0x7fffff)] end

local function matches(a, sig)
  for i = 0, #sig / 2 - 1 do
    if rd8(a + i) ~= tonumber(sig:sub(i * 2 + 1, i * 2 + 2), 16) then return false end
  end
  return true
end

-- A0 function 0x9F is SetMem.
replaceSetMem = PCSX.addBreakpoint(0xA0, 'Exec', 4, 'SetMem', function()
  local r = PCSX.getRegisters().GPR.n
  if r.t1 == 0x9F then r.a0 = 8 end
  return true
end)

local blobs, funcs = {}, {}

local function loadBlobs()
  for _, b in ipairs(blobs) do
    if ffi.string(mem + b.at, #b.data) ~= b.data then
      ffi.copy(mem + b.at, b.data, #b.data)
      PCSX.invalidateCache()
    end
  end
end

replaceBreakpoints = {}
for line in io.lines(os.getenv('EMU_REPLACE')) do
  local kind, rest = line:match('^(%u+)%s+(.*)$')
  if kind == 'BLOB' then
    local path, load = rest:match('^(%S+)%s+(%x+)')
    local data = io.open(path, 'rb'):read('*a')
    blobs[#blobs + 1] = { data = data, at = bit.band(tonumber(load, 16), 0x7fffff) }
    print(string.format('BLOB %s %d bytes at %s', path, #data, load))
  elseif kind == 'FUNC' then
    local addr, sig, new, name = rest:match('^(%x+)%s+(%x+)%s+(%x+)%s+(%S+)')
    local a = tonumber(addr, 16)
    local at = bit.rshift(bit.band(a, 0x7fffff), 2)
    local jump = bit.bor(0x08000000, bit.rshift(bit.band(tonumber(new, 16), 0x0fffffff), 2))
    local f = { name = name, count = 0 }
    funcs[#funcs + 1] = f
    -- The breakpoint runs before the instruction is fetched, so the call that finds the
    -- original code already takes the jump. Overlays share addresses, so only code that
    -- starts with the signature is patched.
    replaceBreakpoints[#replaceBreakpoints + 1] = PCSX.addBreakpoint(a, 'Exec', 4, name, function()
      if words[at] ~= jump then
        if not matches(a, sig) then return true end
        loadBlobs()
        words[at] = jump
        words[at + 1] = 0
        PCSX.invalidateCache()
      end
      f.count = f.count + 1
      return true
    end)
  end
end

local frame = 0
replaceFrames = PCSX.Events.createEventListener('GPU::Vsync', function()
  frame = frame + 1
  if frame == 1 then loadBlobs() end
end)

replaceQuit = PCSX.Events.createEventListener('Quitting', function()
  for _, f in ipairs(funcs) do
    print(string.format('RAN %s count=%d', f.name, f.count))
  end
end)
print('REPLACE armed ' .. #funcs)
