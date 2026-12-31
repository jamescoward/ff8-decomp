// SPDX-License-Identifier: GPL-3.0-or-later
//
// A zip of a few small files, stored as they are.
"use strict";

const CRC = Uint32Array.from({length: 256}, (_, n) => {
  for (let i = 0; i < 8; i++) n = n & 1 ? n >>> 1 ^ 0xEDB88320 : n >>> 1;
  return n >>> 0;
});

function crc32(bytes) {
  let crc = 0xFFFFFFFF;
  for (let i = 0; i < bytes.length; i++) crc = CRC[(crc ^ bytes[i]) & 255] ^ crc >>> 8;
  return ~crc >>> 0;
}

/* files: [[name, bytes], ...] */
function makeZip(files, now = new Date()) {
  const parts = [], directory = [];
  const date = Math.max(0, now.getFullYear() - 1980) << 9 | now.getMonth() + 1 << 5 | now.getDate();
  const time = now.getHours() << 11 | now.getMinutes() << 5 | now.getSeconds() >> 1;
  const record = (fields) => {
    const out = new DataView(new ArrayBuffer(fields.reduce((n, [size]) => n + size, 0)));
    let at = 0;
    for (const [size, value] of fields) {
      if (size === 4) out.setUint32(at, value, true);
      else out.setUint16(at, value, true);
      at += size;
    }
    return new Uint8Array(out.buffer);
  };
  let at = 0;
  for (const [name, bytes] of files) {
    const path = new TextEncoder().encode(name);
    /* Version 1.0, a UTF-8 name, stored. */
    const same = [[2, 10], [2, 0x800], [2, 0], [2, time], [2, date], [4, crc32(bytes)], [4, bytes.length], [4, bytes.length], [2, path.length], [2, 0]];
    const head = record([[4, 0x04034B50], ...same]);
    directory.push(record([[4, 0x02014B50], [2, 10], ...same, [2, 0], [2, 0], [2, 0], [4, 0], [4, at]]), path);
    parts.push(head, path, bytes);
    at += head.length + path.length + bytes.length;
  }
  const size = directory.reduce((n, part) => n + part.length, 0);
  const end = record([[4, 0x06054B50], [2, 0], [2, 0], [2, files.length], [2, files.length], [4, size], [4, at], [2, 0]]);
  return new Blob([...parts, ...directory, end], {type: "application/zip"});
}

if (typeof module !== "undefined") module.exports = {makeZip};
