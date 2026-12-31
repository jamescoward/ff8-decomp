// SPDX-License-Identifier: GPL-3.0-or-later
//
// Checks the install page's code with Node.js 20 or newer, against a real disc 1 and the psxrel.bin of gen_relocs.py:
//
//     node port/install/test.js DISC1.bin RECIPE PSXREL
//
// RECIPE is port/tools/gen_recipe.py's, from the same linkinfo.json as PSXREL.
"use strict";
const assert = require("assert");
const crypto = require("crypto");
const fs = require("fs");
const {DISCS, DiscImage, Sha1, sha1} = require("./disc.js");
const {makePsxrel} = require("./psxrel.js");

async function main() {
  const [discPath, recipePath, psxrelPath] = process.argv.slice(2);
  for (const size of [0, 1, 55, 56, 63, 64, 65, 119, 120, 1000]) {
    const bytes = crypto.randomBytes(size), cut = size >> 1;
    const want = crypto.createHash("sha1").update(bytes).digest("hex");
    assert.strictEqual(sha1(bytes), want);
    assert.strictEqual(new Sha1().update(bytes.subarray(0, cut)).update(bytes.subarray(cut)).hex(), want);
  }

  const text = (name) => Buffer.from(name, "latin1");
  /* A small .iso with one file in it. */
  const iso = (name) => {
    const image = Buffer.alloc(20 * 2048), at = 18 * 2048;
    image.write("\x01CD001", 16 * 2048, "latin1");
    image.writeUInt32LE(18, 16 * 2048 + 158);
    image.writeUInt32LE(2048, 16 * 2048 + 166);
    image[at] = 34 + name.length;
    image.writeUInt32LE(19, at + 2);
    image.writeUInt32LE(5, at + 10);
    image[at + 32] = name.length;
    text(name).copy(image, at + 33);
    return new Blob([image]);
  };
  const says = async (blob, name, words) => {
    await assert.rejects(async () => (await DiscImage.open(blob, name)).identify(), (e) => words.test(e.message) || assert.fail(e.message));
  };
  const third = await DiscImage.open(iso("SLUS_009.09;1"), "3.iso");
  assert.strictEqual(third.identify().number, 3);
  assert(third.lacksMovies);
  await says(iso("SLES_020.80;1"), "a.iso", /European version of a game \(SLES-02080\)/);
  await says(iso("SLPS_018.80;1"), "a.iso", /Japanese version of a game/);
  await says(iso("SLUS_005.94;1"), "a.iso", /another disc \(SLUS-00594\)/);
  await says(iso("README.TXT;1"), "a.iso", /isn't a disc of Final Fantasy VIII/);
  await says(new Blob([Buffer.alloc(100000)]), "a.bin", /isn't an image/);
  await says(iso("SLUS_008.92;1").slice(0, 38000), "a.iso", /cut short/);
  await says(new Blob([]), "ff8.7z", /7-Zip archive\. Unpack/);

  const disc = await DiscImage.open(await fs.openAsBlob(discPath), discPath);
  assert.strictEqual(disc.identify(), DISCS[0]);
  assert(!disc.lacksMovies);
  const start = Date.now();
  const made = await makePsxrel(JSON.parse(fs.readFileSync(recipePath)), await disc.file("SLUS_008.92"), (s, n) => disc.read(s, n), sha1);
  const seconds = (Date.now() - start) / 1000;
  assert(Buffer.from(made).equals(fs.readFileSync(psxrelPath)), "psxrel.bin isn't the one gen_relocs.py makes");
  assert(await disc.verify(DISCS[0]), "the disc's checksum");
  console.log(`install page: psxrel.bin is the same as gen_relocs.py's (${made.length} bytes, ${seconds.toFixed(1)} s)`);
}

main().catch((e) => {
  console.error(e.message);
  process.exit(1);
});
