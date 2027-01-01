// SPDX-License-Identifier: GPL-3.0-or-later
//
// The install page. port/tools/build_page.py puts it into one HTML file with everything it needs, so that it works from a web server and as a
// file on the player's computer.
"use strict";

const $ = (id) => document.getElementById(id);
const FOLDER = "3ds/ff8";
const PROGRAM = `${FOLDER}/ff8.3dsx`;
const MB = 1e6;
const chosen = new Map(); // disc number -> {file, usual: undefined while it is checked, then whether it is the usual dump}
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
      const {number, lacksMovies} = await work("look", file);
      if (lacksMovies) {
        problem(file.name, `This is disc ${number}, but this kind of .iso has lost the movies and their sound. Make the image of the disc again, as BIN/CUE.`);
        continue;
      }
      const before = chosen.get(number);
      if (before && added.includes(before)) {
        problem(file.name, `This is disc ${number} again, the same as ${before.file.name}. Each disc is needed once.`);
        continue;
      }
      const disc = {file};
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
const imageName = (n) => `disc${n}.bin`;

/* [[path on the card, bytes], ...]. For the HOME Menu the .3dsx comes too when the card may have one: an old one would stop at the new psxrel.bin. */
async function smallFiles(launcherToo) {
  recipe ??= JSON.parse(new TextDecoder().decode(await carried("recipe")));
  if (!finishedTables) {
    const {tables} = await work("tables", chosen.get(1).file, (part) => doing("Reading disc 1", part), {recipe});
    finishedTables = tables;
  }
  const files = [[`${FOLDER}/psxrel.bin`, finishedTables], [`${FOLDER}/build.txt`, new TextEncoder().encode(info.build + "\n")],
    [`${FOLDER}/notices.txt`, await carried("notices")]];
  if (launcherToo || kind() === "3dsx") files.unshift([PROGRAM, await carried("program")]);
  if (kind() === "cia") files.push(["cias/ff8-3ds.cia", await carried("cia")]);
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
    const files = await smallFiles(true);
    const link = document.createElement("a");
    link.href = URL.createObjectURL(makeZip(files));
    link.download = "ff8-3ds-sd-card.zip";
    link.click();
    setTimeout(() => URL.revokeObjectURL(link.href), 60000);
    const discs = [...chosen].sort(([a], [b]) => a - b).map(([n, {file}]) => {
      const right = /\.bin$/i.test(file.name);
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

async function folderAt(root, path) {
  let folder = root;
  for (const name of path.split("/").filter(Boolean)) {
    if (!await has(folder, name, "getDirectoryHandle")) return null;
    folder = await folder.getDirectoryHandle(name);
  }
  return folder;
}

const isThere = async (root, path) => {
  const cut = path.lastIndexOf("/"), folder = await folderAt(root, path.slice(0, Math.max(cut, 0)));
  return folder !== null && await has(folder, path.slice(cut + 1), "getFileHandle");
};

/* The discs that the card has already, whatever their files are called: disc number -> {name, size, lacksMovies}. */
async function discsThere(root) {
  const folder = await folderAt(root, FOLDER), out = new Map();
  if (!folder) return out;
  for await (const [name, handle] of folder.entries()) {
    if (handle.kind !== "file" || !/\.(bin|iso)$/i.test(name) || name.startsWith(".") || name === "psxrel.bin") continue;
    try {
      const file = await handle.getFile(), {number, lacksMovies} = await work("look", file);
      if (!out.has(number) || name === imageName(number)) out.set(number, {name, size: file.size, lacksMovies});
    } catch (e) { // not a disc, or cut short: the program doesn't use it either
    }
  }
  return out;
}

/* What a test leaves there, with which the program starts in another way. */
const FROM_TESTS = {tests: "getDirectoryHandle", "agent.txt": "getFileHandle", "remote.txt": "getFileHandle", "scenario.txt": "getFileHandle", "run.txt": "getFileHandle"};

function agreed(lists, total, notes) {
  $("work").hidden = true;
  $("planned").replaceChildren(element("p", `This writes ${Math.round(total / MB)} MB.`), ...lists.filter(([, items]) => items.length).flatMap(([title, items]) => [element("p", title), list("ul", items)]),
    ...notes.map((note) => element("p", note, "warn")));
  $("plan").hidden = false;
  $("plan").scrollIntoView({behavior: "smooth", block: "nearest"});
  return new Promise((resolve) => {
    $("go").onclick = () => resolve(true);
    $("stop").onclick = () => resolve(false);
  }).finally(() => $("plan").hidden = true);
}

$("write").addEventListener("click", () => guarded(async () => {
  const root = await showDirectoryPicker({id: "sd-card", mode: "readwrite"});
  if (!await has(root, "Nintendo 3DS", "getDirectoryHandle") && !await has(root, "luma", "getDirectoryHandle") &&
      !confirm(`"${root.name}" doesn't look like the SD card of a 3DS: it has no folder "Nintendo 3DS" at its top.\n\nWrite there all the same?`)) return;
  doing("Looking at the card");
  const there = await discsThere(root), notes = [], kept = [], all = [];
  for (const [n, {file}] of [...chosen].sort(([a], [b]) => a - b)) {
    const old = there.get(n);
    if (old?.size === file.size) {
      kept.push(`Disc ${n}, as ${old.name}`);
    } else if (old && old.name !== imageName(n)) {
      kept.push(`Disc ${n}, as ${old.name}`);
      notes.push(`${old.name} on the card is another copy of disc ${n} than the one you chose${old.lacksMovies ? ", without the movies" : ""}. The game goes on using it. To use yours, delete that file ` +
        "from the card and start again here.");
    } else {
      all.push([`${FOLDER}/${imageName(n)}`, file, `disc ${n}`]);
    }
  }
  for (const [path, bytes] of await smallFiles(await isThere(root, PROGRAM))) all.push([path, new Blob([bytes]), "the program"]);
  const added = [], replaced = [];
  for (const [path] of all) (await isThere(root, path) ? replaced : added).push(path);
  const folder = await folderAt(root, FOLDER), left = [];
  for (const [name, what] of Object.entries(FROM_TESTS)) if (folder && await has(folder, name, what)) left.push(name);
  if (left.length) {
    notes.push(`In ${FOLDER} there is ${left.join(" and ")}, from tests. With that the game doesn't start in the usual way. Move it to another place to play normally.`);
  }
  const total = all.reduce((n, [, blob]) => n + blob.size, 0);
  if (!await agreed([["New on the card:", added], ["Replaced:", replaced], ["On the card already, and not copied again:", kept],
    ["Left alone:", ["your saves, autosaves, settings and logs, and everything else on the card"]]], total, notes)) return;
  const start = performance.now();
  let written = 0;
  for (const [path, blob, what] of all) {
    await put(root, path, blob, (n) => {
      written += n;
      const minutes = (performance.now() - start) / written * (total - written) / 60000;
      doing(`Writing ${what}`, written / total, `${Math.round(written / MB)} of ${Math.round(total / MB)} MB. ` +
        (minutes < 1 ? "Less than a minute left." : `About ${Math.ceil(minutes)} minutes left.`) + " Leave the card in.");
    });
  }
  const after = [...notes.map((note) => element("p", note, "warn"))];
  const missing = [1, 2, 3, 4].filter((n) => !chosen.has(n) && !there.has(n));
  if (missing.length) after.push(element("p", `Disc ${missing.join(" and ")} isn't on the card. The game stops where it needs it. Come back with it at any time.`));
  if (!await isThere(root, "3ds/dspfirm.cdc")) after.push(element("p", SOUND));
  finish("The card is ready", ["Eject the card in your computer, and wait until it says that it is safe.", ...START[kind()]], after);
}));

/* --- the start ------------------------------------------------------------------------------------ */

$("version").textContent = `${info.version} (${info.day})`;
$("build").textContent = info.build;
$("source").href = info.source;
$("sourcePsyz").href = info.sourcePsyz;
$("credits").addEventListener("toggle", async () => {
  $("creditsText").textContent ||= new TextDecoder().decode(await carried("notices"));
});
$("kinds").hidden = !info.cia;
$("direct").hidden = !window.showDirectoryPicker;
$("byhand").hidden = !$("direct").hidden;
show();
