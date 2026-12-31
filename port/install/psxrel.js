// SPDX-License-Identifier: GPL-3.0-or-later
//
// psxrel.bin from the player's own disc 1, in the browser. It has to come out byte for byte as port/tools/gen_relocs.py makes it, whose
// comments explain the format and the rules; port/install/test.js compares the two. The recipe is port/tools/gen_recipe.py's.
"use strict";

const IMG_SECTOR = 826; // FF8DISC1.IMG's first sector, which the game has as a constant too
const SECTOR_SIZE = 2048;
const RAM_LO = 0x80000000, RAM_HI = 0x80200000;
const RAM_MASK = 0x1FFFFF;
const KIND_CODE = 2 << 29;
const END = 0xFFFFFFFF;

const u32 = (bytes, at) => (bytes[at] | bytes[at + 1] << 8 | bytes[at + 2] << 16 | bytes[at + 3] << 24) >>> 0;
const inside = (ranges, v) => ranges.some(([lo, hi]) => lo <= v && v < hi);

/* The game's LZS: the packed size, then groups of eight, each a byte or a copy out of a ring of 4 KB. */
function unpackLzs(file) {
  const end = 4 + u32(file, 0);
  if (end !== file.length) throw new Error("a packed file has the wrong size");
  const ring = new Uint8Array(4096);
  let pos = 0xFEE, at = 4, size = 0, out = new Uint8Array(file.length * 4);
  const put = (byte) => {
    if (size === out.length) {
      const more = new Uint8Array(out.length * 2);
      more.set(out);
      out = more;
    }
    out[size++] = ring[pos] = byte;
    pos = (pos + 1) & 4095;
  };
  while (at < end) {
    const flags = file[at++];
    for (let bit = 0; bit < 8 && at < end; bit++) {
      if (flags >> bit & 1) {
        put(file[at++]);
      } else {
        const from = file[at] | (file[at + 1] & 0xF0) << 4, count = (file[at + 1] & 15) + 3;
        at += 2;
        for (let i = 0; i < count; i++) put(ring[(from + i) & 4095]);
      }
    }
  }
  return out.slice(0, size);
}

function functionTable(packed) {
  const out = new Map();
  let address = 0, index = 0;
  for (let i = 0; i < packed.length; i += 2) {
    address += packed[i];
    index += packed[i + 1];
    out.set(address, index);
  }
  return out;
}

/* The words of a binary that are pointers: PS1 address -> what psxrel.bin has for it. */
function findPointers(bin, bytes, tables) {
  const found = new Map(), keep = new Set(bin.keep);
  const vram = (off) => bin.vram + off - bin.start, offset = (v) => v - bin.vram + bin.start;
  const word = (v) => u32(bytes, offset(v));
  const code = (v, index) => {
    if (index < 0) throw new Error(`${bin.name}: the program has no function for the pointer at ${v.toString(16)}`);
    return [((v & RAM_MASK) | KIND_CODE) >>> 0, index];
  };
  for (const v of bin.ram) found.set(v, [v & RAM_MASK]);
  for (const [v, owner] of bin.code) found.set(v, code(v, tables.get(owner).get(word(v)) ?? -1));
  if (bin.name.startsWith("stage_")) return found;

  const own = tables.get(bin.name), looked = [own, ...bin.under.map((name) => tables.get(name))];
  const behind = vram(bin.end);
  const pointsBehind = (v) => {
    const value = word(v);
    return value % 4 === 0 && behind <= value && value < behind + 0x4000;
  };
  /* Whether three or more words in a row all point behind the effect's file. */
  const inRun = (at, lo, hi) => {
    if (!bin.name.startsWith("effect_") || !pointsBehind(at)) return false;
    let first = at, last = at;
    while (first - 4 >= lo && pointsBehind(first - 4)) first -= 4;
    while (last + 8 <= hi && pointsBehind(last + 4)) last += 4;
    return last - first >= 8;
  };
  for (const [from, to] of bin.data) {
    const lo = vram(from), hi = vram(to);
    for (let v = Math.ceil(lo / 4) * 4; v < hi - 3; v += 4) {
      const value = word(v);
      if (value < RAM_LO || value >= RAM_HI || found.has(v) || keep.has(v)) continue;
      const table = looked.find((t) => t.has(value));
      if (table) {
        if (table.get(value) >= 0) found.set(v, code(v, table.get(value)));
      } else if (value % 4 === 0 && (inside(bin.known, value) || inRun(v, lo, hi))) {
        found.set(v, [v & RAM_MASK]);
      }
    }
  }
  for (const [from, to] of bin.asm) {
    for (let v = vram(Math.ceil(from / 4) * 4); v < vram(to) - 3; v += 4) {
      const index = own.get(word(v));
      if (index !== undefined && index >= 0 && !found.has(v)) found.set(v, code(v, index));
    }
  }
  return found;
}

function encode(found) {
  return [...found.keys()].sort((a, b) => a - b).flatMap((v) => found.get(v)).concat(END);
}

/* The executable's data to copy, without long runs of zeros. */
function mainSection(bin, bytes, found, zeroRun) {
  const chunks = [];
  const vram = (off) => bin.vram + off - bin.start;
  const chunk = (lo, hi) => chunks.push([vram(lo) & RAM_MASK, hi - lo, lo]);
  for (const [lo, hi] of [...bin.data].sort((a, b) => a[0] - b[0])) {
    let start = null, zeros = null;
    for (let off = lo; off < hi; off += 4) {
      if (u32(bytes, off) === 0 && !found.has(vram(off))) {
        zeros ??= off;
        continue;
      }
      if (start === null) {
        start = off;
      } else if (zeros !== null && off - zeros >= zeroRun) {
        chunk(start, zeros);
        start = off;
      }
      zeros = null;
    }
    if (start !== null) chunk(start, zeros ?? hi);
  }
  let hash = 0x811C9DC5;
  for (const [, size, at] of chunks) {
    for (let i = at; i < at + size; i++) hash = Math.imul(hash ^ bytes[i], 0x01000193);
  }
  return [bytes.length, hash >>> 0, chunks.length, ...chunks.flat(), ...encode(found)];
}

/* Which entry of the game's tables says where each overlay is on the disc. */
function placesSection(recipe, files, toc) {
  const bin = (name) => recipe.bins.find((b) => b.name === name);
  const tables = [[0, 0, toc], ...["battle", "field"].map((n) => [bin(n).id, bin(n).vram & RAM_MASK, files.get(n)])];
  const out = [];
  for (const b of recipe.bins.filter((x) => x.name !== "main").sort((x, y) => x.id - y.id)) {
    let place = null;
    for (const [owner, base, bytes] of tables) {
      for (let i = 0; i < bytes.length - 7 && !place; i += 4) {
        const short = b.size - u32(bytes, i + 4);
        if (u32(bytes, i) === IMG_SECTOR + b.sector && short >= 0 && short < 16) place = [b.id, owner, base + i];
      }
      if (place) break;
    }
    if (!place) throw new Error(`no table of the game's says where ${b.name} is`);
    out.push(...place);
  }
  return [...out, END];
}

function fieldSection(recipe, bytes) {
  const field = recipe.bins.find((b) => b.name === "field");
  const vram = (i) => (field.vram + 4 * i - field.start) & RAM_MASK;
  const words = Array.from({length: bytes.length >> 2}, (_, i) => u32(bytes, 4 * i));
  const pair = (address) => {
    const high = (address + 0x8000) >>> 16, low = address & 0xFFFF;
    for (let i = 0; i < words.length; i++) {
      if (words[i] >>> 21 !== 0x0F << 5 || (words[i] & 0xFFFF) !== high) continue;
      for (let j = i + 1; j < Math.min(i + 6, words.length); j++) {
        if ((words[j] & 0xFFFF) === low && [0x09, 0x20, 0x21, 0x23, 0x24, 0x25].includes(words[j] >>> 26)) return [vram(i), vram(j)];
      }
    }
    throw new Error("the field's tables aren't where they should be");
  };
  const end = field.vram + field.end - field.start;
  return [...recipe.fieldTables, end].map((a) => a & RAM_MASK).concat(recipe.fieldTables.slice(1).flatMap(pair));
}

/* executable: disc 1's SLUS_008.92. read(sector, size): a file's bytes from a sector of the disc on. sha1(bytes): its hex digest.
 * Every file is compared with the checksum the decompilation has for it. */
async function makePsxrel(recipe, executable, read, sha1, progress = () => {}) {
  const files = new Map(), tables = new Map();
  for (const [n, b] of recipe.bins.entries()) {
    let bytes = executable;
    if (b.name !== "main") {
      bytes = await read(IMG_SECTOR + b.sector, b.size);
      if (b.lzs) bytes = unpackLzs(bytes);
    }
    if (await sha1(bytes) !== b.sha1) throw new Error(`a part of the disc (${b.name}) isn't as it should be`);
    files.set(b.name, bytes);
    tables.set(b.name, functionTable(b.functions));
    progress((n + 1) / recipe.bins.length);
  }
  const sections = recipe.bins.map((b) => {
    const found = findPointers(b, files.get(b.name), tables);
    return [b.id, b.name === "main" ? mainSection(b, files.get("main"), found, recipe.zeroRun) : encode(found)];
  });
  sections.push([0xFFFF0001, placesSection(recipe, files, (await read(IMG_SECTOR, recipe.tocSize)))]);
  sections.push([0xFFFF0002, fieldSection(recipe, files.get("field"))]);
  const words = [0x52384646, recipe.version, recipe.link, sections.length]; // "FF8R"
  let at = 16 + 12 * sections.length;
  for (const [id, body] of sections) {
    words.push(id, at, 4 * body.length);
    at += 4 * body.length;
  }
  for (const [, body] of sections) for (const w of body) words.push(w);
  const out = new DataView(new ArrayBuffer(4 * words.length));
  words.forEach((w, i) => out.setUint32(4 * i, w, true));
  return new Uint8Array(out.buffer);
}

if (typeof module !== "undefined") module.exports = {makePsxrel, SECTOR_SIZE};
