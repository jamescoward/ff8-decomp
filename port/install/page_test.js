// SPDX-License-Identifier: GPL-3.0-or-later
//
// Plays the install page in Chromium with Playwright, with real discs:
//
//     node port/install/page_test.js PAGE.html PSXREL OUT DISC1.bin [DISC2.bin DISC3.bin DISC4.bin]
//
// First as a file on the computer, down to the zip, which is left in OUT with pictures of the page. Then the way straight to the card: no test can
// answer the browser's window for a folder, so the page gets a folder of the browser's own storage in its place, which is written the same way.
// Every file that comes out is compared with what went in.
"use strict";
const assert = require("assert");
const crypto = require("crypto");
const fs = require("fs");
const path = require("path");
const {pathToFileURL} = require("url");
const {chromium} = require("playwright");

const digest = (bytes) => crypto.createHash("sha1").update(bytes).digest("hex");
const ADDRESS = "http://localhost/install.html";

async function choose(page, discs) {
  await page.setInputFiles("#files", discs);
  await page.waitForFunction((n) => document.querySelectorAll("#discs .good").length === n, discs.length, {timeout: 120000});
}

/* The files of a zip that stores them as they are, by the zip's own directory. */
function unzip(zip) {
  const out = new Map(), end = zip.length - 22;
  assert.strictEqual(zip.readUInt32LE(end), 0x06054B50);
  let at = zip.readUInt32LE(end + 16);
  for (let i = zip.readUInt16LE(end + 10); i > 0; i--) {
    const size = zip.readUInt32LE(at + 24), length = zip.readUInt16LE(at + 28), head = zip.readUInt32LE(at + 42);
    const name = zip.toString("utf8", at + 46, at + 46 + length);
    out.set(name, zip.subarray(head + 30 + length, head + 30 + length + size));
    at += 46 + length;
  }
  return out;
}

async function asFile(browser, file, psxrel, out, discs) {
  const page = await browser.newPage({viewport: {width: 900, height: 1100}}), asked = [];
  page.on("request", (r) => /^(file|blob):/.test(r.url()) || asked.push(r.url()));
  page.on("pageerror", (e) => assert.fail(e));
  await page.goto(pathToFileURL(file).href);
  await page.screenshot({path: path.join(out, "1 start.png"), fullPage: true});
  await page.setInputFiles("#files", [{name: "game.7z", mimeType: "", buffer: Buffer.alloc(10)}, {name: "photo.iso", mimeType: "", buffer: Buffer.alloc(99999)}]);
  await page.waitForFunction(() => document.querySelectorAll("#problems p").length === 2);
  await page.screenshot({path: path.join(out, "2 wrong files.png"), fullPage: true});
  assert(await page.isDisabled("#zip2"));
  await choose(page, discs.slice(0, 1));
  const [download] = await Promise.all([page.waitForEvent("download"), page.click("#zip2")]);
  await download.saveAs(path.join(out, "ff8-3ds-sd-card.zip"));
  await page.waitForSelector("#done:not([hidden])");
  await page.screenshot({path: path.join(out, "3 zip.png"), fullPage: true});
  const files = unzip(fs.readFileSync(path.join(out, "ff8-3ds-sd-card.zip")));
  assert.deepStrictEqual([...files.keys()], ["3ds/ff8/ff8.3dsx", "3ds/ff8/psxrel.bin", "3ds/ff8/build.txt"]);
  assert(files.get("3ds/ff8/psxrel.bin").equals(psxrel), "psxrel.bin in the zip");
  assert.deepStrictEqual(asked, [], "the page asked the network for something");
  /* And a browser that has no window for a folder. */
  await page.addInitScript(() => delete window.showDirectoryPicker);
  await page.reload();
  assert(await page.isVisible("#zip") && !await page.isVisible("#write"));
  await page.close();
  return files.get("3ds/ff8/ff8.3dsx");
}

async function toCard(file, psxrel, program, out, discs) {
  /* A profile on the disk: a private window keeps its storage in memory, and the discs are 3 GB. */
  const profile = fs.mkdtempSync(path.join(out, "profile-"));
  const context = await chromium.launchPersistentContext(profile, {viewport: {width: 900, height: 1100}});
  try {
    return await fillCard(await context.newPage(), file, psxrel, program, out, discs);
  } finally {
    await context.close();
    fs.rmSync(profile, {recursive: true});
  }
}

async function fillCard(page, file, psxrel, program, out, discs) {
  page.on("pageerror", (e) => assert.fail(e));
  await page.route("**/*", (route) => route.request().url() === ADDRESS ? route.fulfill({path: file, contentType: "text/html"}) : route.abort());
  await page.goto(ADDRESS);
  await page.evaluate(async () => {
    const card = await navigator.storage.getDirectory();
    await card.getDirectoryHandle("Nintendo 3DS", {create: true});
    const folder = await (await card.getDirectoryHandle("3ds", {create: true})).getDirectoryHandle("ff8", {create: true});
    const save = await (await (await folder.getDirectoryHandle("bu00", {create: true})).getFileHandle("save", {create: true})).createWritable();
    await save.write("a save");
    await save.close();
    window.showDirectoryPicker = async () => card;
  });
  await choose(page, discs);
  const start = Date.now();
  await page.click("#write");
  await page.waitForFunction(() => /^Writing/.test(document.getElementById("doing").textContent), null, {timeout: 60000});
  await page.screenshot({path: path.join(out, "4 writing.png"), fullPage: true});
  await page.waitForSelector("#done:not([hidden])", {timeout: 300000});
  const seconds = Math.round((Date.now() - start) / 1000);
  await page.screenshot({path: path.join(out, "5 card.png"), fullPage: true});
  /* Sha1 is the page's own, of disc.js, which test.js compares with Node's. */
  await page.addScriptTag({content: fs.readFileSync(path.join(__dirname, "disc.js"), "utf8")});
  const there = await page.evaluate(async () => {
    const found = {};
    const walk = async (folder, at) => {
      for await (const [name, handle] of folder.entries()) {
        if (handle.kind === "directory") {
          await walk(handle, `${at}${name}/`);
          continue;
        }
        const blob = await handle.getFile(), hash = new Sha1();
        for (let i = 0; i < blob.size; i += PIECE) hash.update(new Uint8Array(await blob.slice(i, i + PIECE).arrayBuffer()));
        found[at + name] = hash.hex();
      }
    };
    await walk(await navigator.storage.getDirectory(), "");
    return {found, usual: DISCS.map((d) => d.sha1)};
  });
  const want = {"3ds/ff8/bu00/save": digest("a save"), "3ds/ff8/ff8.3dsx": digest(program), "3ds/ff8/psxrel.bin": digest(psxrel)};
  discs.forEach((_, i) => want[`3ds/ff8/disc${i + 1}.bin`] = there.usual[i]);
  assert(there.found["3ds/ff8/build.txt"]);
  delete there.found["3ds/ff8/build.txt"];
  assert.deepStrictEqual(Object.fromEntries(Object.entries(there.found).sort()), Object.fromEntries(Object.entries(want).sort()));
  /* Again: the discs are there, so this only takes a moment. */
  const again = Date.now();
  await page.click("#write");
  await page.waitForFunction(() => document.getElementById("work").hidden && !document.getElementById("done").hidden, null, {timeout: 15000});
  return `${seconds} s for ${discs.length} discs, ${((Date.now() - again) / 1000).toFixed(1)} s the second time`;
}

async function main() {
  const [file, psxrelPath, out, ...discs] = process.argv.slice(2), psxrel = fs.readFileSync(psxrelPath);
  fs.mkdirSync(out, {recursive: true});
  const browser = await chromium.launch();
  try {
    const program = await asFile(browser, path.resolve(file), psxrel, out, discs);
    console.log("as a file, down to the zip: good");
    console.log(`to the card: good, ${await toCard(path.resolve(file), psxrel, program, out, discs)}`);
  } finally {
    await browser.close();
  }
}

main().catch((e) => {
  console.error(e);
  process.exit(1);
});
