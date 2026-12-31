// SPDX-License-Identifier: GPL-3.0-or-later
//
// The install page's worker, after disc.js and psxrel.js in one script (port/tools/build_page.py): what takes long, away from the page.
//
// In:  {id, does: "look", file}           -> {id, number, lacksMovies}, at once
//      {id, does: "verify", file}         -> {id, progress}..., {id, usual}
//      {id, does: "tables", file, recipe} -> {id, progress}..., {id, tables}
// What goes wrong: {id, error, known}, where known says that error is written for the player.
"use strict";

self.onmessage = async ({data: {id, does, file, recipe}}) => {
  let shown = 0;
  const progress = (part) => {
    if (part - shown < 0.01 && part < 1) return;
    shown = part;
    postMessage({id, progress: part});
  };
  try {
    const disc = await DiscImage.open(file, file.name), kind = disc.identify();
    if (does === "look") {
      postMessage({id, number: kind.number, lacksMovies: disc.lacksMovies});
    } else if (does === "verify") {
      postMessage({id, usual: await disc.verify(kind, progress)});
    } else {
      const tables = await makePsxrel(recipe, await disc.file(kind.boot), (sector, size) => disc.read(sector, size), sha1, progress);
      postMessage({id, tables}, [tables.buffer]);
    }
  } catch (e) {
    postMessage({id, error: e.message, known: e instanceof DiscError});
  }
};
