// SPDX-License-Identifier: GPL-3.0-or-later
//
// The player's disc images: what each one is, whether it is whole, and its files. An image is a Blob, read a piece at a time, as they are
// 700 MB each. port/runtime/disc.c reads the same kinds: raw sectors of 2352 bytes (.bin, .img) and
// plain ones of 2048 (.iso). A plain image has lost what the movies need, so the player is asked for a raw one.
"use strict";

/* The four discs, with the SHA-1 of their usual dump, one track of raw sectors, as in tools/extract/extractdisc.py. */
const DISCS = [
  {number: 1, boot: "SLUS_008.92", sha1: "5028a4f815a50d6ffe16f9c3e44ec6235a81f3f5"},
  {number: 2, boot: "SLUS_009.08", sha1: "2af26ce916c1b5bbb74fbacb0a8ca1a5171dc510"},
  {number: 3, boot: "SLUS_009.09", sha1: "9417003499803d9a9c3d26783570a967b0e4fba2"},
  {number: 4, boot: "SLUS_009.10", sha1: "68a3e8e96eb63018f728014a8044959bcb1b2272"},
];
const RAW = 2352, PLAIN = 2048;
const PIECE = 4 << 20;

/* What is wrong with a file, in words for the player. */
class DiscError extends Error {}

class Sha1 {
  constructor() {
    this.state = new Int32Array([0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0]);
    this.words = new Int32Array(80);
    this.rest = new Uint8Array(64);
    this.held = this.size = 0;
  }

  update(bytes) {
    let at = 0;
    this.size += bytes.length;
    if (this.held) {
      at = Math.min(64 - this.held, bytes.length);
      this.rest.set(bytes.subarray(0, at), this.held);
      this.held += at;
      if (this.held < 64) return this;
      this.blocks(this.rest, 0, 64);
    }
    const whole = at + ((bytes.length - at) & ~63);
    this.blocks(bytes, at, whole);
    this.held = bytes.length - whole;
    this.rest.set(bytes.subarray(whole));
    return this;
  }

  blocks(bytes, at, end) {
    const w = this.words, s = this.state;
    let a0 = s[0], b0 = s[1], c0 = s[2], d0 = s[3], e0 = s[4];
    for (; at < end; at += 64) {
      let a = a0, b = b0, c = c0, d = d0, e = e0, i = 0, t;
      for (; i < 16; i++) w[i] = bytes[at + 4 * i] << 24 | bytes[at + 4 * i + 1] << 16 | bytes[at + 4 * i + 2] << 8 | bytes[at + 4 * i + 3];
      for (; i < 80; i++) {
        t = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
        w[i] = t << 1 | t >>> 31;
      }
      for (i = 0; i < 80; i++) {
        t = (a << 5 | a >>> 27) + e + w[i] | 0;
        t = t + (i < 20 ? (b & c | ~b & d) + 0x5A827999 : i < 40 ? (b ^ c ^ d) + 0x6ED9EBA1 : i < 60 ? (b & c | b & d | c & d) + 0x8F1BBCDC
          : (b ^ c ^ d) + 0xCA62C1D6) | 0;
        e = d;
        d = c;
        c = b << 30 | b >>> 2;
        b = a;
        a = t;
      }
      a0 = a0 + a | 0;
      b0 = b0 + b | 0;
      c0 = c0 + c | 0;
      d0 = d0 + d | 0;
      e0 = e0 + e | 0;
    }
    s.set([a0, b0, c0, d0, e0]);
  }

  hex() {
    const size = this.size, end = new Uint8Array((this.held < 56 ? 64 : 128) - this.held);
    const view = new DataView(end.buffer);
    end[0] = 0x80;
    view.setUint32(end.length - 8, Math.floor(size / 0x20000000));
    view.setUint32(end.length - 4, size * 8 >>> 0);
    this.update(end);
    return [...this.state].map((v) => (v >>> 0).toString(16).padStart(8, "0")).join("");
  }
}

const sha1 = (bytes) => new Sha1().update(bytes).hex();

/* What isn't an image yet, by the name's ending. */
const PACKED = {
  "7z": "a 7-Zip archive", zip: "a zip archive", rar: "a RAR archive", ecm: "packed with ECM", chd: "a CHD file", pbp: "a PBP file (for the PSP)",
  cso: "a CSO file", ape: "packed sound", flac: "packed sound",
};

class DiscImage {
  constructor(blob, name) {
    this.blob = blob;
    this.name = name;
  }

  static async open(blob, name) {
    const disc = new DiscImage(blob, name), ending = name.toLowerCase().split(".").pop();
    if (PACKED[ending]) {
      throw new DiscError(`This is ${PACKED[ending]}. Unpack it on your computer first, and choose the .bin or .img that comes out.`);
    }
    const bytes = async (at, size) => new Uint8Array(await blob.slice(at, at + size).arrayBuffer());
    const isVolume = (b, at) => String.fromCharCode(...b.subarray(at + 1, at + 6)) === "CD001";
    const raw = await bytes(16 * RAW, RAW), plain = await bytes(16 * PLAIN, PLAIN);
    if (isVolume(raw, 24) || isVolume(raw, 16)) {
      disc.sector = RAW;
      disc.at = isVolume(raw, 24) ? 24 : 16;
    } else if (isVolume(plain, 0)) {
      disc.sector = PLAIN;
      disc.at = 0;
    } else {
      throw new DiscError("This isn't an image of a PlayStation disc, or it is damaged. Choose the large .bin or .img file of each disc.");
    }
    if (blob.size % disc.sector) throw new DiscError("This image was cut short, so a part of the disc is missing. Copy or make it again.");
    disc.sectors = blob.size / disc.sector;
    disc.files = await disc.rootFiles();
    return disc;
  }

  /* So many bytes of a file that starts at a sector, without the raw sectors' heads and tails. */
  async read(sector, size) {
    const count = Math.ceil(size / PLAIN), out = new Uint8Array(count * PLAIN);
    if (sector + count > this.sectors) throw new DiscError("This image was cut short, so a part of the disc is missing. Copy or make it again.");
    const all = new Uint8Array(await this.blob.slice(sector * this.sector, (sector + count) * this.sector).arrayBuffer());
    for (let i = 0; i < count; i++) out.set(all.subarray(i * this.sector + this.at, i * this.sector + this.at + PLAIN), i * PLAIN);
    return out.subarray(0, size);
  }

  async rootFiles() {
    const le32 = (b, at) => (b[at] | b[at + 1] << 8 | b[at + 2] << 16 | b[at + 3] << 24) >>> 0;
    const volume = await this.read(16, PLAIN);
    const folder = await this.read(le32(volume, 158), le32(volume, 166)), out = new Map();
    for (let at = 0; at < folder.length;) {
      if (folder[at] === 0) { // the rest of a sector
        at = (Math.floor(at / PLAIN) + 1) * PLAIN;
        continue;
      }
      const name = String.fromCharCode(...folder.subarray(at + 33, at + 33 + folder[at + 32])).split(";")[0].toUpperCase();
      out.set(name, {sector: le32(folder, at + 2), size: le32(folder, at + 10)});
      at += folder[at];
    }
    return out;
  }

  async file(name) {
    const {sector, size} = this.files.get(name);
    return this.read(sector, size);
  }

  /* Plain sectors have no room for all of a movie's bytes. */
  get lacksMovies() {
    return this.sector === PLAIN;
  }

  /* Which of the four discs it is. */
  identify() {
    const disc = DISCS.find((d) => this.files.has(d.boot));
    if (disc) return disc;
    const names = [...this.files.keys()], boot = names.find((n) => /^[A-Z]{4}_\d{3}\.\d{2}$/.test(n));
    const ours = names.some((n) => /^FF8DISC\d/.test(n)), game = ours ? "Final Fantasy VIII" : "a game";
    const need = "ff8-3ds needs the American version of Final Fantasy VIII (SLUS-00892, 00908, 00909 and 00910).";
    if (!boot) throw new DiscError(`This isn't a disc of Final Fantasy VIII. ${need}`);
    const id = boot.replace("_", "-").replace(".", "");
    if (/^S[CL]E/.test(boot)) throw new DiscError(`This is the European version of ${game} (${id}), which doesn't work. ${need}`);
    if (/^S[CLI]P|^PAPX/.test(boot)) throw new DiscError(`This is the Japanese version of ${game} (${id}), which doesn't work. ${need}`);
    throw new DiscError(`This is another disc (${id}). ${need}`);
  }

  /* Reads all of it: true when it is the usual dump, false when it isn't. */
  async verify(disc, progress = () => {}) {
    const hash = new Sha1();
    for (let at = 0; at < this.blob.size; at += PIECE) {
      hash.update(new Uint8Array(await this.blob.slice(at, at + PIECE).arrayBuffer()));
      progress(Math.min(1, (at + PIECE) / this.blob.size));
    }
    return hash.hex() === disc.sha1;
  }
}

if (typeof module !== "undefined") module.exports = {DISCS, DiscError, DiscImage, Sha1, sha1};
