// SPDX-License-Identifier: GPL-3.0-or-later
//
// Plays the install page in Chromium with Playwright, with real discs:
//
//     node port/install/page_test.js PAGE.html PSXREL OUT DISC1.bin [DISC2.bin DISC3.bin DISC4.bin]
//
// First as a file on the computer, down to the zip, which is left in OUT with pictures of the page. Then the way straight to the card: no test can
// answer the browser's window for a folder, so the page gets a folder of the browser's own storage in its place, which is written the same way.
// That is done twice: on an empty card, and on one that has been played on, with an older version, saves, logs and tests, two of the discs under
// names of their own, and one that was cut short. Every file that comes out is compared with what went in. PAGE has to be one with a .cia in it.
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

/* As much of a disc 2 with sectors of 2048 bytes as tells what it is. */
function plainDisc() {
  const image = Buffer.alloc(20 * 2048), name = "SLUS_009.08;1", at = 18 * 2048;
  image.write("\x01CD001", 16 * 2048, "latin1");
  image.writeUInt32LE(18, 16 * 2048 + 158);
  image.writeUInt32LE(2048, 16 * 2048 + 166);
  image[at] = 34 + name.length;
  image[at + 32] = name.length;
  image.write(name, at + 33, "latin1");
  return image;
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
  await page.setInputFiles("#files", [{name: "game.7z", mimeType: "", buffer: Buffer.alloc(10)}, {name: "photo.iso", mimeType: "", buffer: Buffer.alloc(99999)},
    {name: "plain.iso", mimeType: "", buffer: plainDisc()}]);
  await page.waitForFunction(() => document.querySelectorAll("#problems p").length === 3);
  assert.match(await page.innerText("#problems"), /plain\.iso: This is disc 2, but this kind of \.iso has lost the movies/);
  await page.screenshot({path: path.join(out, "2 wrong files.png"), fullPage: true});
  assert(await page.isDisabled("#zip2"));
  await choose(page, discs.slice(0, 1));
  const [download] = await Promise.all([page.waitForEvent("download"), page.click("#zip2")]);
  await download.saveAs(path.join(out, "ff8-3ds-sd-card.zip"));
  await page.waitForSelector("#done:not([hidden])");
  await page.screenshot({path: path.join(out, "3 zip.png"), fullPage: true});
  const files = unzip(fs.readFileSync(path.join(out, "ff8-3ds-sd-card.zip")));
  assert.deepStrictEqual([...files.keys()], ["3ds/ff8/ff8.3dsx", "3ds/ff8/psxrel.bin", "3ds/ff8/build.txt", "3ds/ff8/notices.txt", "cias/ff8-3ds.cia"]);
  const notices = files.get("3ds/ff8/notices.txt").toString();
  for (const name of ["ff9-3ds", "Mednafen", "PSY-Z", "P3P3DS", "libctru", "citro3d", "newlib", "makerom"]) assert(notices.includes(name), `${name} in the notices`);
  for (const id of ["#source", "#sourcePsyz"]) {
    const link = await page.getAttribute(id, "href");
    assert.match(link, /^https:\/\/github\.com\/jamescoward\/[\w-]+\/tree\/[0-9a-f]{40}$/);
    assert(notices.includes(link));
  }
  await page.click("#credits summary");
  await page.waitForFunction((length) => document.getElementById("creditsText").textContent.length === length, notices.length);
  await page.locator("#credits").screenshot({path: path.join(out, "3 notices.png")});
  assert(files.get("3ds/ff8/psxrel.bin").equals(psxrel), "psxrel.bin in the zip");
  assert.deepStrictEqual(asked, [], "the page asked the network for something");
  /* And a browser that has no window for a folder. */
  await page.addInitScript(() => delete window.showDirectoryPicker);
  await page.reload();
  assert(await page.isVisible("#zip") && !await page.isVisible("#write"));
  await page.close();
  return {"3ds/ff8/ff8.3dsx": digest(files.get("3ds/ff8/ff8.3dsx")), "3ds/ff8/psxrel.bin": digest(psxrel), "3ds/ff8/notices.txt": digest(files.get("3ds/ff8/notices.txt")),
    "cias/ff8-3ds.cia": digest(files.get("cias/ff8-3ds.cia"))};
}

/* What is on the played card before, beside its discs. */
const PLAYED = {
  "3ds/ff8/bu00/BASLUSP00892042600": "a save", "3ds/ff8/bu10/BASLUSP00892042601": "another save", "3ds/ff8/autosave/1.sav": "an autosave",
  "3ds/ff8/logs/001 The game.log": "a log", "3ds/ff8/ff8.log": "the last log", "3ds/ff8/extras.txt": "all=enhanced", "3ds/ff8/sets.txt": "sets",
  "3ds/ff8/tests/01 A field.txt": "field=165", "3ds/ff8/agent.txt": "192.168.1.24", "3ds/dspfirm.cdc": "firmware", "boot.3dsx": "the launcher",
};
const OLD = {"3ds/ff8/ff8.3dsx": "an old program", "3ds/ff8/psxrel.bin": "its tables", "3ds/ff8/build.txt": "an old build"};

async function toCard(file, digests, out, discs, played) {
  /* A profile on the disk: a private window keeps its storage in memory, and the discs are 3 GB. */
  const profile = fs.mkdtempSync(path.join(out, "profile-"));
  const context = await chromium.launchPersistentContext(profile, {viewport: {width: 900, height: 1100}});
  try {
    return await fillCard(await context.newPage(), file, digests, out, discs, played);
  } finally {
    await context.close();
    fs.rmSync(profile, {recursive: true});
  }
}

async function fillCard(page, file, digests, out, discs, played) {
  page.on("pageerror", (e) => assert.fail(e));
  await page.route("**/*", (route) => route.request().url() === ADDRESS ? route.fulfill({path: file, contentType: "text/html"}) : route.abort());
  await page.goto(ADDRESS);
  await choose(page, discs);
  /* put and chosen are the page's own. */
  await page.evaluate(async ({files, played}) => {
    const card = await navigator.storage.getDirectory(), none = () => {};
    window.showDirectoryPicker = async () => card;
    await card.getDirectoryHandle("Nintendo 3DS", {create: true});
    for (const [name, text] of Object.entries(files)) await put(card, name, new Blob([text]), none);
    if (!played) return;
    await put(card, "3ds/ff8/Final Fantasy VIII (USA) (Disc 1).bin", chosen.get(1).file, none);
    await put(card, "3ds/ff8/Final Fantasy VIII (USA) (Disc 1).cue", new Blob(["FILE"]), none);
    await put(card, "3ds/ff8/two.bin", chosen.get(2).file, none);
    await put(card, "3ds/ff8/disc3.bin", chosen.get(3).file.slice(0, 50000000), none);
  }, {files: played ? {...PLAYED, ...OLD} : {}, played});
  if (played) await page.check("input[value=cia]");
  else await page.check("input[value='3dsx']");

  /* Cancel writes nothing. */
  await page.click("#write");
  await page.waitForSelector("#go");
  const plan = (await page.innerText("#planned")).split("\n").filter(Boolean);
  await page.screenshot({path: path.join(out, played ? "6 plan on a played card.png" : "4 plan.png"), fullPage: true});
  await page.click("#stop");
  await page.waitForFunction(() => !document.getElementById("write").disabled);
  if (played) {
    const under = (title) => {
      const at = plan.indexOf(title), end = plan.findIndex((line, i) => i > at && line.endsWith(":"));
      assert(at >= 0, `no "${title}" in the plan`);
      return plan.slice(at + 1, end);
    };
    assert.deepStrictEqual(under("New on the card:"), ["3ds/ff8/disc4.bin", "3ds/ff8/notices.txt", "cias/ff8-3ds.cia"]);
    assert.deepStrictEqual(under("Replaced:"), ["3ds/ff8/disc3.bin", "3ds/ff8/ff8.3dsx", "3ds/ff8/psxrel.bin", "3ds/ff8/build.txt"]);
    assert.deepStrictEqual(under("On the card already, and not copied again:"), ["Disc 1, as Final Fantasy VIII (USA) (Disc 1).bin", "Disc 2, as two.bin"]);
    assert(plan.some((line) => line.includes("tests and agent.txt")));
  }

  const start = Date.now();
  await page.click("#write");
  await page.click("#go");
  await page.waitForSelector("#done:not([hidden])", {timeout: 300000});
  const seconds = Math.round((Date.now() - start) / 1000);
  await page.screenshot({path: path.join(out, played ? "7 played card.png" : "5 card.png"), fullPage: true});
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
    return {found, usual: DISCS.map((d) => d.sha1), build: info.build + "\n"};
  });
  const want = {"3ds/ff8/build.txt": digest(there.build), ...digests};
  if (played) {
    for (const [name, text] of Object.entries(PLAYED)) want[name] = digest(text);
    want["3ds/ff8/Final Fantasy VIII (USA) (Disc 1).bin"] = there.usual[0];
    want["3ds/ff8/Final Fantasy VIII (USA) (Disc 1).cue"] = digest("FILE");
    want["3ds/ff8/two.bin"] = there.usual[1];
    want["3ds/ff8/disc3.bin"] = there.usual[2];
    want["3ds/ff8/disc4.bin"] = there.usual[3];
  } else {
    delete want["cias/ff8-3ds.cia"];
    discs.forEach((_, i) => want[`3ds/ff8/disc${i + 1}.bin`] = there.usual[i]);
  }
  assert.deepStrictEqual(Object.fromEntries(Object.entries(there.found).sort()), Object.fromEntries(Object.entries(want).sort()));
  return `${seconds} s`;
}

async function main() {
  const [file, psxrelPath, out, ...discs] = process.argv.slice(2), psxrel = fs.readFileSync(psxrelPath);
  fs.mkdirSync(out, {recursive: true});
  const browser = await chromium.launch();
  try {
    const digests = await asFile(browser, path.resolve(file), psxrel, out, discs);
    console.log("as a file, down to the zip: good");
    console.log(`to an empty card: good, ${await toCard(path.resolve(file), digests, out, discs, false)}`);
    if (discs.length === 4) console.log(`to a card that was played on: good, ${await toCard(path.resolve(file), digests, out, discs, true)}`);
  } finally {
    await browser.close();
  }
}

main().catch((e) => {
  console.error(e);
  process.exit(1);
});
