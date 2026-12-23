#!/usr/bin/env python3
"""List every battle effect with the attacks that use it, each with the name the game's own data gives it.

    python3 tools/effects_list.py

It reads the extracted disc 1 under rom/ (make extract) and writes build/effects-list.csv, with a line for
each use of an effect, and build/effects-list.html, the same for reading on a phone. Both hold text from the
disc, so they stay in build/ and are never committed.

Where the uses come from:

- The kernel's tables (kernel.bin, include/kernel.h) give an effect to each spell, GF, item, limit break,
  command and enemy attack. func_800A30F8 (src/battle/bc_object3.c) reads the tables.
- Each monster's file has the attacks it can use, a script that can start an attack or an effect by its
  number (func_800AB9B4, src/battle/bc_object6.c), and the effects of Renzokuken's hits on that monster
  (func_800A2E48).
- Two effects are numbers in func_800A30F8 itself.

Names are never made up: a use with no name in the data says so, and a character that isn't in CHARS is
written as its code in braces, {0x9A}.
"""
import collections
import csv
import html
import json
import os
import re
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "agent"))
import effects_order  # noqa: E402

OUT = os.path.join(ROOT, "build", "effects-list")
EFFECT_FILE = re.compile(r"- path: \S+/mag(\d+)\.ovl\n")

# The characters of the game's text from 0x20 on, as the font (data/eng/menu/sysfnt.tdw) draws them.
CHARS = (" 0123456789%/:!?\u2026+-=*&\u300c\u300d()\u00b7.,~\"\"\u2018#$'_"
         "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz")
FIRST_CHAR = 0x20
LINE_BREAK, NAME_CODE = 2, 3
NO_NAME = 0xFFFF

# For each table of effects_order.KERNEL whose entries have names: where the kernel has the offset of their text.
TEXT = {
    "magic": 0x84, "GF": 0x88, "attack": 0x8C, "Renzokuken": 0x94, "item": 0x9C, "other GF": 0xA4,
    "guest limit break": 0xC4, "Blue Magic": 0xC8, "Shot": 0xCC, "Duel": 0xD0, "Combine": 0xD8,
}
KINDS = {
    "magic": "Magic", "GF": "Summon", "attack": "Enemy attack", "Renzokuken": "Limit break", "item": "Item",
    "other GF": "Other GF attack", "command": "Command", "guest limit break": "Limit break",
    "Blue Magic": "Limit break", "Shot": "Limit break", "Duel": "Limit break", "Combine": "Limit break",
}
# The kernel's own names for the tables (include/kernel.h).
TABLES = {
    "magic": "magic", "GF": "junctionableGfs", "attack": "enemyAttacks", "Renzokuken": "renzokukenFinishers",
    "item": "battleItems", "other GF": "nonJunctionableGfAttacks", "command": "commandAbilityData",
    "guest limit break": "tempLimitBreaks", "Blue Magic": "blueMagic", "Shot": "shot", "Duel": "duel",
    "Combine": "rinoaLimitBreaks2",
}
# The battle commands func_800A30F8 looks up in commandAbilityData.
COMMANDS = 0xE4, 8, 0x80
COMMAND_ABILITY = 4
ABILITY_COMMANDS = [7, *range(23, 28), 29, *range(30, 35)]
# An item of this attack type calls a GF, and its effect field isn't an effect (func_800A30F8).
ITEM_ATTACK_TYPE, ITEM_CALLS_GF = 6, 14
ITEM_CALLS_BOKO, BOKO_ATTACKS = 30, range(2, 6)
ATTACK_HITS, ATTACK_SHOWS_NAME = 9, 0x80
# func_800A30F8's own numbers: command 6 when it stocks the spell or draws a GF, and command 246.
DRAW, DRAW_EFFECT = 6, 15
KO_COMMAND, KO_EFFECT = 246, 9

GF_COUNT, GF_SIZE = 16, 0x44  # init.out starts with the GFs' save data, their names first
# The names a new game gives those the player can rename: in mngrp.bin's slice at 0x800, section 5, entries
# of a label and a help text (InitNewGameNamesAndParty, src/menu/menusav/menusav.c).
MENU_TEXT, SAVE_MENU = 0x800, 5
RENAMED = {0x30: 0x2B, 0x34: 0x2C, 0x40: 0x2D, 0x50: 0x2F, 0x60: 0x2E}

# A monster's file: its numbers are section 6, with its name first, and its script section 7.
MONSTER_STATS, MONSTER_SCRIPT = 6, 7
MONSTER_NAME = 24
MONSTER_LEVELS, MONSTER_SLOTS = 3, 16
MONSTER_HITS, HITS = 0x150, 8
HITS_USED = range(2, 7)  # the crisis level, 1 to 4, plus 1 or 2
ABILITY_TABLES = {2: "magic", 4: "item", 8: "attack", 236: "attack"}
# How many bytes follow each instruction of a script; one that isn't here has none.
OPERANDS = {
    0x01: 1, 0x02: 7, 0x03: 1, 0x04: 1, 0x05: 1, 0x07: 1, 0x09: 1, 0x0B: 3, 0x0C: 1, 0x0D: 1, 0x0E: 2, 0x0F: 2,
    0x11: 2, 0x12: 2, 0x13: 2, 0x15: 2, 0x17: 1, 0x18: 1, 0x19: 1, 0x1A: 1, 0x1B: 2, 0x1C: 1, 0x1D: 1, 0x1E: 1,
    0x1F: 1, 0x20: 1, 0x22: 2, 0x23: 2, 0x25: 1, 0x26: 4, 0x27: 2, 0x28: 2, 0x2B: 1, 0x2D: 3, 0x31: 1, 0x34: 1,
    0x35: 1, 0x37: 1, 0x38: 1, 0x3A: 1, 0x3B: 2, 0x3C: 2,
}
SCRIPT_END, SCRIPT_IF, SCRIPT_JUMP = 0x00, 0x02, 0x23
SCRIPT_MAGIC, SCRIPT_ATTACK, SCRIPT_EFFECT = 0x03, 0x07, 0x1E
SCRIPT_RANDOM_SLOT, SCRIPT_SLOT = 0x0B, 0x0C
SCRIPTS = 5

Use = collections.namedtuple("Use", "kind name shown table entry details")


def u16(data, at):
    return struct.unpack_from("<H", data, at)[0]


def u32(data, at):
    return struct.unpack_from("<I", data, at)[0]


class Text:
    def __init__(self, files):
        self.kernel = files["kernel.bin"]
        menu = files["mngrp.bin"][MENU_TEXT:]
        labels = menu[u16(menu, 2 + 2 * SAVE_MENU):]
        self.renamed = {}
        for code, label in RENAMED.items():
            self.renamed[code] = self.decode(labels, u16(labels, 2 + 4 * label))

    def decode(self, data, at):
        out = ""
        while at < len(data) and data[at]:
            c = data[at]
            at += 1
            if c == NAME_CODE and at < len(data):
                out += self.renamed.get(data[at], "{0x03}{0x%02X}" % data[at])
                at += 1
            elif c == LINE_BREAK:
                out += " "
            elif 0 <= c - FIRST_CHAR < len(CHARS):
                out += CHARS[c - FIRST_CHAR]
            else:
                out += "{0x%02X}" % c
        return out

    def entry(self, start, base):
        """The name of the kernel entry at start, None when it has none."""
        offset = u16(self.kernel, start)
        at = u32(self.kernel, base) + offset
        if offset == NO_NAME or at >= len(self.kernel):
            return None
        return self.decode(self.kernel, at) or None

    def table(self, table, i):
        start, size, _, _ = effects_order.KERNEL[table]
        return self.entry(start + size * i, TEXT[table]) if table in TEXT else None

    def command(self, i):
        start, size, base = COMMANDS
        return self.entry(start + size * i, base)


class Monster:
    def __init__(self, number, data, text):
        self.number = number
        stats = u32(data, 4 + 4 * MONSTER_STATS)
        self.name = text.decode(data[stats:stats + MONSTER_NAME], 0).strip() or None
        self.hits = struct.unpack_from("<%dH" % HITS, data, stats + MONSTER_HITS)
        slots, self.uses, self.effects = self.read_script(data)
        for i in range(MONSTER_LEVELS * MONSTER_SLOTS):
            command, _, which = struct.unpack_from("<BBH", data, stats + effects_order.MONSTER_ABILITIES + 4 * i)
            if command in ABILITY_TABLES and which:
                use = ABILITY_TABLES[command], which
                self.uses[use] = self.uses.get(use) or i % MONSTER_SLOTS in slots

    def read_script(self, data):
        """The slots of the ability list its script picks, the attacks it names itself, and the effects."""
        section = u32(data, 4 + 4 * MONSTER_SCRIPT)
        base = section + u32(data, section + 4)
        slots, uses, effects, seen = {0}, {}, set(), set()
        todo = [base + u32(data, base + 4 * i) for i in range(SCRIPTS)]
        while todo:
            at = todo.pop()
            while at not in seen and at < len(data):
                seen.add(at)
                op = data[at]
                args = data[at + 1:at + 1 + OPERANDS.get(op, 0)]
                at += 1 + len(args)
                if op == SCRIPT_END:
                    break
                if op == SCRIPT_IF:
                    todo.append(at + u16(args, 5))
                elif op == SCRIPT_JUMP:
                    at += struct.unpack("<h", args)[0]
                elif op == SCRIPT_MAGIC and args[0]:
                    uses["magic", args[0]] = True
                elif op == SCRIPT_ATTACK and args[0]:
                    uses["attack", args[0]] = True
                elif op == SCRIPT_EFFECT:
                    effects.add(args[0])
                elif op in (SCRIPT_RANDOM_SLOT, SCRIPT_SLOT):
                    slots.update(args)
        return slots, uses, effects


def read_monsters(files, text):
    monsters = {}
    for name, data in files.items():
        m = re.match(r"c0m(\d+)\.dat$", name)
        if m:
            monsters[int(m.group(1))] = Monster(int(m.group(1)), data, text)
    battles = collections.defaultdict(list)
    scenes = files["scene.out"]
    size = effects_order.SCENE_SIZE
    for b in range(len(scenes) // size):
        scene = scenes[b * size:(b + 1) * size]
        used = scene[effects_order.SCENE_USED]
        # A monster that isn't there from the start has its number in the list too, and a script brings it in.
        # A place nobody uses has 0x10.
        numbers = enumerate(scene[effects_order.SCENE_MONSTERS:effects_order.SCENE_MONSTERS + 8])
        for number in {n - 0x10 for i, n in numbers if used & (0x80 >> i) or n != 0x10}:
            battles[number].append(b)
    return monsters, battles


def describe(monster, battles):
    where = battles.get(monster.number, [])
    shown = ", ".join(map(str, where[:3])) + (" and %d more" % (len(where) - 3) if len(where) > 3 else "")
    return "%s (monster %d, %s)" % (monster.name or "no name", monster.number,
                                    "battle " + shown if where else "in no battle")


def collect(files, text, monsters, battles):
    kernel = text.kernel
    uses = collections.defaultdict(list)
    by_monsters = collections.defaultdict(list)
    for monster in monsters.values():
        for use, picked in sorted(monster.uses.items()):
            by_monsters[use].append(describe(monster, battles) + ("" if picked else ", never picked by its script"))

    boko = "Called with item %d, %s" % (ITEM_CALLS_BOKO, text.table("item", ITEM_CALLS_BOKO))
    callers = {i: [boko] for i in BOKO_ATTACKS}
    start, size, count, at = effects_order.KERNEL["item"]
    calling = [i for i in range(count) if kernel[start + size * i + ITEM_ATTACK_TYPE] == ITEM_CALLS_GF]
    for i in calling:
        if i != ITEM_CALLS_BOKO:
            attack = u16(kernel, start + size * i + at)
            callers.setdefault(attack, []).append("Called with item %d, %s" % (i, text.table("item", i)))

    commands = collections.defaultdict(list)
    start, size, _ = COMMANDS
    for i in ABILITY_COMMANDS:
        commands[kernel[start + size * i + COMMAND_ABILITY]].append(i)

    for table, (start, size, count, at) in effects_order.KERNEL.items():
        for i in range(count):
            entry = start + size * i
            effect = u16(kernel, entry + at)
            if effect == 0 or (table == "item" and i in calling):
                continue
            name, shown, details = text.table(table, i), "", []
            if table == "GF":
                own = text.decode(files["init.out"][GF_SIZE * i:GF_SIZE * i + 12], 0)
                name = "%s: %s" % (own, name)
            elif table == "command":
                name = ", ".join(text.command(c) or "no name" for c in commands[i]) or None
                details = ["Battle command %s" % ", ".join(map(str, commands[i])) if commands[i]
                           else "No battle command uses it"]
            elif table == "other GF":
                details = callers.get(i, [])
            elif table == "attack":
                shown = "yes" if name and kernel[entry + ATTACK_HITS] & ATTACK_SHOWS_NAME else "no"
            by = by_monsters.get((table, i))
            if by:
                details = details + ["Used by " + "; ".join(by)]
            elif table == "attack":
                details = ["No monster's list or script has it"]
            uses[effect].append(Use(KINDS[table], name, shown, TABLES[table], "entry %d" % i, ". ".join(details)))

    uses[DRAW_EFFECT].append(Use("Command", text.command(DRAW), "", "func_800A30F8", "command %d" % DRAW,
                                 "Drawing a spell to stock it, or drawing a GF"))
    uses[KO_EFFECT].append(Use("Command", None, "", "func_800A30F8", "command %d" % KO_COMMAND,
                               "The battle does this command by itself, and it knocks out the one who acts"))

    hits = collections.defaultdict(lambda: collections.defaultdict(set))
    for monster in monsters.values():
        for i in HITS_USED:
            hits[monster.hits[i]][monster.number].add(i)
        for effect in monster.effects:
            uses[effect].append(Use("Monster's script", None, "", "script in c0m%03d.dat" % monster.number,
                                    "instruction 0x1E", "Started by " + describe(monster, battles)))
    for effect, on in hits.items():
        if effect == 0:
            continue
        if len(on) > 10:
            details = "On %d of the %d monsters" % (len(on), len(monsters))
        else:
            details = "On " + "; ".join(describe(monsters[n], battles) for n in sorted(on))
        entries = "entry " + ", ".join(map(str, sorted(set().union(*on.values()))))
        uses[effect].append(Use("Renzokuken hit", text.command(5), "", "unk150 in c0mNNN.dat", entries, details))
    return uses


def all_effects(lock):
    return sorted(int(n) for n in EFFECT_FILE.findall(lock))


PAGE = """<!DOCTYPE html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Battle effects</title>
<style>
:root{color-scheme:light dark;--line:#8886;--soft:#8882;--dim:#777}
body{font:16px/1.4 system-ui,sans-serif;margin:0 auto;max-width:50rem;padding:12px}
h1{font-size:1.3rem;margin:.2em 0}p{margin:.5em 0}
.bar{padding:8px 0;border-bottom:1px solid var(--line);display:flex;
flex-wrap:wrap;gap:8px}
.bar>*{font:inherit;min-height:40px;box-sizing:border-box;padding:4px 8px}#find{flex:1 1 9rem;min-width:0}
h2{font-size:1.1rem;margin:1.2em 0 .3em}
.row{display:flex;gap:10px;padding:10px 0;border-bottom:1px solid var(--line)}
.row label{display:flex;flex:0 0 4.6rem;gap:8px;align-items:flex-start;font-weight:600}
.row input{width:24px;height:24px;margin:0}.uses{flex:1;min-width:0;overflow-wrap:anywhere}
.use+.use{margin-top:8px}.kind{font-size:.8rem;background:var(--soft);border-radius:4px;padding:1px 6px}
.dim{color:var(--dim);font-size:.85rem}.seen{opacity:.55}
</style></head><body>
<h1>Battle effects</h1>
<p>@SUMMARY@</p>
<div class="bar"><select id="sort" aria-label="Sort"><option value="number">By number</option>
<option value="kind">By kind</option></select><select id="kind" aria-label="Kind"></select>
<select id="ticks" aria-label="Ticked"><option value="">Seen or not</option><option value="no">Not seen yet</option>
<option value="yes">Seen in the game</option></select>
<input id="find" type="search" placeholder="Number or name" aria-label="Find">
<button id="copy" type="button">Copy seen numbers</button></div>
<p class="dim" id="count"></p><div id="list"></div>
<script>
const effects=@DATA@;
const $=id=>document.getElementById(id),none="Nothing refers to it";
let seen=new Set();
try{seen=new Set(JSON.parse(localStorage.getItem("effects-seen")||"[]"))}catch(e){}
function save(){try{localStorage.setItem("effects-seen",JSON.stringify([...seen]))}catch(e){}}
const kindsOf=e=>e.uses.length?[...new Set(e.uses.map(u=>u.kind))]:[none];
const kinds=[...new Set(effects.flatMap(kindsOf))].sort((a,b)=>(a===none)-(b===none)||a.localeCompare(b));
$("kind").add(new Option("All kinds",""));kinds.forEach(k=>$("kind").add(new Option(k,k)));
function el(tag,cls,text){const n=document.createElement(tag);if(cls)n.className=cls;if(text)n.textContent=text;return n}
function row(e,only){
 const r=el("div","row"+(seen.has(e.effect)?" seen":"")),l=el("label"),c=el("input"),b=el("div","uses");
 c.type="checkbox";c.checked=seen.has(e.effect);c.setAttribute("aria-label","Seen in the game: effect "+e.effect);
 c.onchange=()=>{c.checked?seen.add(e.effect):seen.delete(e.effect);save();r.classList.toggle("seen",c.checked);count()};
 l.append(c,document.createTextNode(e.effect));
 for(const u of e.uses.filter(u=>!only||u.kind===only)){
  const d=el("div","use");
  d.append(el("span","kind",u.kind)," ",u.name?el("b","",u.name):el("i","","no name in the data"));
  if(u.shown==="no"&&u.name)d.append(el("span","dim"," (the game doesn't show it)"));
  if(u.details.length>150){const m=el("details","dim");m.append(el("summary","",u.details.slice(0,110)+"\u2026"),u.details);d.append(m)}
  else if(u.details)d.append(el("div","dim",u.details));
  d.append(el("div","dim",u.table+", "+u.entry));b.append(d)}
 if(!e.uses.length)b.append(el("i","",none));
 b.append(el("div","dim",e.state));r.append(l,b);return r}
let shown=0;
function count(){$("count").textContent=shown+" shown, "+seen.size+" of "+effects.length+" ticked"}
function draw(){
 const k=$("kind").value,t=$("ticks").value,f=$("find").value.trim().toLowerCase(),list=$("list");
 const pick=effects.filter(e=>(!k||kindsOf(e).includes(k))&&(!t||seen.has(e.effect)===(t==="yes"))&&
  (!f||String(e.effect)===f||e.uses.some(u=>((u.name||"")+" "+u.details).toLowerCase().includes(f))));
 list.replaceChildren();shown=pick.length;
 if($("sort").value==="kind")for(const g of kinds){if(k&&g!==k)continue;
  const part=pick.filter(e=>kindsOf(e).includes(g));
  if(part.length){list.append(el("h2","",g+" ("+part.length+")"),...part.map(e=>row(e,g===none?"":g)))}}
 else list.append(...pick.map(e=>row(e,"")));
 count()}
["sort","kind","ticks"].forEach(i=>$(i).onchange=draw);$("find").oninput=draw;
$("copy").onclick=async()=>{const s=[...seen].sort((a,b)=>a-b).join(", ");
 try{await navigator.clipboard.writeText(s);$("copy").textContent="Copied"}catch(e){prompt("Seen in the game",s)}};
draw();
</script></body></html>
"""


def main():
    files = effects_order.disc_files()
    text = Text(files)
    monsters, battles = read_monsters(files, text)
    uses = collect(files, text, monsters, battles)
    effects = all_effects(effects_order.read(effects_order.LOCK))
    left = effects_order.functions_left()
    unknown = sorted(set(uses) - set(effects))
    unused = [e for e in effects if not uses.get(e)]

    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    rows = []
    with open(OUT + ".csv", "w", newline="", encoding="utf-8-sig") as f:
        out = csv.writer(f)
        out.writerow(["effect", "kind", "name", "game shows the name", "table", "entry", "details", "overlay split",
                      "functions with no C", "seen in the game"])
        for e in effects:
            split = ["yes", len(left[e])] if e in left else ["no", ""]
            for u in uses.get(e, []):
                out.writerow([e, u.kind, u.name or "no name in the data", u.shown, u.table, u.entry, u.details, *split, ""])
            if not uses.get(e):
                out.writerow([e, "nothing refers to it", "", "", "", "", "", *split, ""])
            state = "Not split yet"
            if e in left:
                state = "Split, %s" % ("%d functions with no C" % len(left[e]) if left[e] else "every function has C")
            rows.append({"effect": e, "state": state, "uses": [u._asdict() for u in uses.get(e, [])]})

    summary = "%d effects. " % len(effects)
    if unused:
        summary += "Nothing in the data refers to these: %s." % ", ".join(map(str, unused))
    else:
        summary += "Something in the data refers to every one of them."
    data = json.dumps(rows, ensure_ascii=False).replace("</", "<\\/")
    with open(OUT + ".html", "w", encoding="utf-8") as f:
        f.write(PAGE.replace("@SUMMARY@", html.escape(summary)).replace("@DATA@", data))
    print(summary)
    if unknown:
        print("Used, but not on the disc: %s" % ", ".join(map(str, unknown)))
    print("Wrote %s.csv and .html" % os.path.relpath(OUT, ROOT))


if __name__ == "__main__":
    main()
