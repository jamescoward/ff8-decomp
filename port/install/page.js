// SPDX-License-Identifier: GPL-3.0-or-later
//
// The install page. port/tools/build_page.py puts it into one HTML file with everything it needs, so that it works from a web server and as a
// file on the player's computer.
"use strict";

const $ = (id) => document.getElementById(id);
const FOLDER = "3ds/ff8";
const MB = 1e6;
const chosen = new Map(); // disc number -> {file, sector, usual: undefined while it is checked, then whether it is the usual dump}
let busy = false, recipe = null, finishedTables = null;

class Stop extends Error {} // with a text for the player

/* --- what the page carries ------------------------------------------------------------------------ */

async function carried(name) {
  const text = $(name)?.textContent;
  if (!text) return null;
  const packed = Uint8Array.from(atob(text), (c) => c.charCodeAt(0));
  return new Uint8Array(await new Response(new Blob([packed]).stream().pipeThrough(new DecompressionStream("gzip"))).arrayBuffer());
}
const info = JSON.parse($("info").textContent);

/* --- the worker ----------------------------------------------------------------------------------- */

const worker = new Worker(URL.createObjectURL(new Blob([$("worker").textContent], {type: "text/javascript"})));
const jobs = new Map();
let lastJob = 0;

worker.onmessage = ({data}) => {
  const job = jobs.get(data.id);
  if (data.progress !== undefined) {
    job.progress(data.progress);
    return;
  }
  jobs.delete(data.id);
  if (data.error === undefined) job.resolve(data);
  else job.reject(data.known ? new Stop(data.error) : new Stop(`${job.name} can't be read (${data.error}). Is the file still there, and is it a whole copy?`));
};

function work(does, file, progress = () => {}, more = {}) {
  return new Promise((resolve, reject) => {
    jobs.set(++lastJob, {resolve, reject, progress, name: file.name});
    worker.postMessage({id: lastJob, does, file, ...more});
  });
}

/* --- the discs ------------------------------------------------------------------------------------ */

function element(tag, text, className) {
  const e = document.createElement(tag);
  e.textContent = text;
  if (className) e.className = className;
  return e;
}

function problem(name, text) {
  const p = element("p", "");
  p.append(element("b", `${name}: `), text);
  $("problems").append(p);
}

function show() {
  $("discs").replaceChildren(...[1, 2, 3, 4].map((n) => {
    const disc = chosen.get(n), li = element("li", "");
    li.append(element("b", `Disc ${n}`));
    if (!disc) {
      li.append(element("span", "not chosen yet", "soft"));
    } else {
      li.append(element("span", disc.file.name));
      if (disc.usual === undefined) {
        const bar = element("progress", "");
        bar.value = disc.checked ?? 0;
        bar.setAttribute("aria-label", `Checking disc ${n}`);
        li.append(bar);
      } else {
        li.append(disc.usual ? element("span", "Right version, and complete", "good")
          : element("span", "Right version, but not the usual copy of this disc. It may work. If the game stops somewhere, make the image again.", "warn"));
      }
    }
    return li;
  }));
  const ready = !busy && chosen.has(1) && [...chosen.values()].every((d) => d.usual !== undefined);
  for (const id of ["write", "zip", "zip2"]) $(id).disabled = !ready;
  $("files").disabled = busy;
}

async function add(files) {
  if (busy) return;
  $("problems").replaceChildren();
  const added = [];
  for (const file of files) {
    if (/\.(cue|ccd|sub|txt)$/i.test(file.name)) continue; // small companions of the images, which nothing needs
    try {
      const {number, sector} = await work("look", file);
      const before = chosen.get(number);
      if (before && added.includes(before)) {
        problem(file.name, `This is disc ${number} again, the same as ${before.file.name}. Each disc is needed once.`);
        continue;
      }
      const disc = {file, sector};
      if (number === 1) finishedTables = null;
      chosen.set(number, disc);
      added.push(disc);
      show();
    } catch (e) {
      problem(file.name, e.message);
    }
  }
  for (const disc of added) {
    try {
      disc.usual = (await work("verify", disc.file, (part) => {
        disc.checked = part;
        show();
      })).usual;
    } catch (e) {
      problem(disc.file.name, e.message);
      for (const [n, d] of chosen) if (d === disc) chosen.delete(n);
    }
    show();
  }
}

$("files").addEventListener("change", (e) => {
  add([...e.target.files]);
  e.target.value = "";
});
for (const type of ["dragover", "dragleave", "drop"]) {
  document.addEventListener(type, (e) => {
    e.preventDefault();
    $("drop").classList.toggle("over", type === "dragover");
    if (type === "drop") add([...e.dataTransfer.files]);
  });
}

/* --- the small files ------------------------------------------------------------------------------ */

function doing(what, part = 0, detail = "") {
  $("work").hidden = false;
  $("doing").textContent = what;
  $("bar").value = part;
  $("detail").textContent = detail;
}

const kind = () => info.cia ? document.querySelector("input[name=kind]:checked").value : "3dsx";
const imageName = (n) => `disc${n}.${chosen.get(n).sector === 2048 ? "iso" : "bin"}`;

/* [[path on the card, bytes], ...] */
async function smallFiles() {
  recipe ??= JSON.parse(new TextDecoder().decode(await carried("recipe")));
  if (!finishedTables) {
    const {tables} = await work("tables", chosen.get(1).file, (part) => doing("Reading disc 1", part), {recipe});
    finishedTables = tables;
  }
  const files = [[`${FOLDER}/psxrel.bin`, finishedTables], [`${FOLDER}/build.txt`, new TextEncoder().encode(info.build + "\n")]];
  if (kind() === "cia") files.push(["cias/ff8-3ds.cia", await carried("cia")]);
  else files.unshift([`${FOLDER}/ff8.3dsx`, await carried("program")]);
  return files;
}

function list(tag, texts) {
  const out = document.createElement(tag);
  for (const text of texts) out.append(element("li", text));
  return out;
}

function finish(title, steps, extra = []) {
  $("work").hidden = true;
  $("done").replaceChildren(element("h2", title), list("ol", steps), ...extra);
  $("done").hidden = false;
  $("done").scrollIntoView({behavior: "smooth", block: "nearest"});
}

const START = {
  cia: ["Put the card back into the console and switch it on.",
    "Install the title: open FBI, choose SD, then cias, then ff8-3ds.cia, and Install CIA. You can delete the file afterwards.",
    "Start ff8-3ds from the HOME Menu."],
  "3dsx": ["Put the card back into the console and switch it on.", "Open the Homebrew Launcher and start ff8-3ds."],
};
const SOUND = "Sound needs one file from your own console, 3ds/dspfirm.cdc. On the console press L, Down and SELECT together, then choose Miscellaneous options " +
  "and Dump DSP firmware. You do this once. Without it the game is silent.";

async function guarded(task) {
  if (busy) return;
  busy = true;
  $("problems").replaceChildren();
  $("done").hidden = true;
  show();
  try {
    await task();
  } catch (e) {
    $("work").hidden = true;
    if (e.name !== "AbortError") { // the player closed the browser's window
      problem("It didn't work", e instanceof Stop ? e.message : `${e.name}: ${e.message}`);
      $("problems").scrollIntoView({behavior: "smooth", block: "nearest"});
    }
  } finally {
    busy = false;
    show();
  }
}

function download() {
  return guarded(async () => {
    const files = await smallFiles();
    const link = document.createElement("a");
    link.href = URL.createObjectURL(makeZip(files));
    link.download = "ff8-3ds-sd-card.zip";
    link.click();
    setTimeout(() => URL.revokeObjectURL(link.href), 60000);
    const discs = [...chosen].sort(([a], [b]) => a - b).map(([n, {file}]) => {
      const right = /\.(bin|iso)$/i.test(file.name);
      return `Copy ${file.name} into the folder ${FOLDER} on the card${right ? "." : `, and name the copy ${imageName(n)} there.`}`;
    });
    finish("The zip is ready", ["Switch the console off and put its SD card into this computer.",
      "Unzip ff8-3ds-sd-card.zip and copy what is in it to the top of the card. If the computer asks, merge the folders and replace the files.",
      ...discs, ...START[kind()]], [element("p", SOUND)]);
  });
}
$("zip").addEventListener("click", download);
$("zip2").addEventListener("click", download);

/* --- straight to the card ------------------------------------------------------------------------- */

const has = async (folder, name, what) => {
  try {
    await folder[what](name);
    return true;
  } catch (e) {
    if (e.name === "NotFoundError" || e.name === "TypeMismatchError") return false;
    throw e;
  }
};

async function put(root, path, blob, progress) {
  const names = path.split("/"), name = names.pop();
  let folder = root, at = 0;
  for (const n of names) folder = await folder.getDirectoryHandle(n, {create: true});
  const handle = await folder.getFileHandle(name, {create: true}), out = await handle.createWritable();
  try {
    for (const step = 8 << 20; at < blob.size; at += step) {
      await out.write(await blob.slice(at, at + step).arrayBuffer());
      progress(Math.min(step, blob.size - at));
    }
    await out.close();
  } catch (e) {
    await out.abort().catch(() => {});
    if (e.name === "QuotaExceededError") throw new Stop("The SD card is full. The four discs need 3 GB. Make room, and choose the card again.");
    if (e.name === "NotReadableError") throw new Stop("A disc image couldn't be read to its end. Is it still there?");
    throw new Stop(`Writing ${path} stopped (${e.message}). Is the card still in, and is its lock switch off?`);
  }
  if ((await handle.getFile()).size !== blob.size) throw new Stop(`${path} didn't reach the card whole. Try it again.`);
}

/* The images that the card has already, by their size, so that a second visit doesn't copy 3 GB again. */
async function imagesThere(root) {
  const sizes = new Set();
  let folder = root;
  for (const name of FOLDER.split("/")) {
    if (!await has(folder, name, "getDirectoryHandle")) return sizes;
    folder = await folder.getDirectoryHandle(name);
  }
  for (const n of chosen.keys()) {
    if (await has(folder, imageName(n), "getFileHandle")) sizes.add(`${imageName(n)} ${(await (await folder.getFileHandle(imageName(n))).getFile()).size}`);
  }
  return sizes;
}

$("write").addEventListener("click", () => guarded(async () => {
  const root = await showDirectoryPicker({id: "sd-card", mode: "readwrite"});
  if (!await has(root, "Nintendo 3DS", "getDirectoryHandle") && !await has(root, "luma", "getDirectoryHandle") &&
      !confirm(`"${root.name}" doesn't look like the SD card of a 3DS: it has no folder "Nintendo 3DS" at its top.\n\nWrite there all the same?`)) return;
  const small = await smallFiles();
  const there = await imagesThere(root);
  const discs = [...chosen].sort(([a], [b]) => a - b).filter(([n, {file}]) => !there.has(`${imageName(n)} ${file.size}`));
  const all = [...discs.map(([n, {file}]) => [`${FOLDER}/${imageName(n)}`, file, `disc ${n}`]), ...small.map(([path, bytes]) => [path, new Blob([bytes]), "the program"])];
  const total = all.reduce((n, [, blob]) => n + blob.size, 0), start = performance.now();
  let written = 0;
  for (const [path, blob, what] of all) {
    await put(root, path, blob, (n) => {
      written += n;
      const left = (performance.now() - start) / written * (total - written) / 60000;
      doing(`Writing ${what}`, written / total, `${Math.round(written / MB)} of ${Math.round(total / MB)} MB. ` +
        (left < 1 ? "Less than a minute left." : `About ${Math.ceil(left)} minutes left.`) + " Leave the card in.");
    });
  }
  const sound = await has(root, "3ds", "getDirectoryHandle") && await has(await root.getDirectoryHandle("3ds"), "dspfirm.cdc", "getFileHandle");
  const notes = [];
  if (chosen.size < 4) notes.push(element("p", "Not all four discs were chosen. The game stops where it needs one that isn't on the card. Come back with it at any time."));
  if (!sound) notes.push(element("p", SOUND));
  finish("The card is ready", ["Eject the card in your computer, and wait until it says that it is safe.", ...START[kind()]], notes);
}));

/* --- the start ------------------------------------------------------------------------------------ */

$("build").textContent = info.build;
$("kinds").hidden = !info.cia;
$("direct").hidden = !window.showDirectoryPicker;
$("byhand").hidden = !$("direct").hidden;
show();
