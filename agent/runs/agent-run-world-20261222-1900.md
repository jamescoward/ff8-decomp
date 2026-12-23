# Agent run agent-run-world-20261222-1900

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-22 | asm/ovl/world/nonmatchings/we_object8/func_800B8C70 | 3 world | 0xb30 | opus | 0 | yes | 22 (all stack frame size; 716 instructions on both sides) | blocked | 0 | 1 | for a person: blocked in round 3: equiv.py rates its evidence weak, and that needs a line in config/portability/equiv.txt,. cost: pi $5.4177, review $0.0000 |
| 2026-12-22 | asm/ovl/world/nonmatchings/we_object8/func_800B8C70 | 3 world | 0xb30 | opus | 0 | yes | 22 | nonmatching | 0 | 0 | Runs a state machine on D_800C5BFC, called from we_object0.c. State 1 sets up the first record from D_800C9868; state 2 steps across world polygons, up to 16 steps per call, recording up to 64 positions and turning when a step is refused; state 3 waits for D_800C4D58 to reach 400; state 4 moves the D_800DBFB8 entry at D_800C5C1C along the recorded positions and sets its height from the ground; state 5 goes back to 0 once D_800C4D38 is no longer VEHICLE_CHOCOBO. commit be48e58. review: I read the C against the asm on every path. The calls, stores, control flow and return value agree, and the changes to the other files are all needed for the `func_800A358C` signature, the `func_800BCF30` prototype and the state constants.. cost: pi $2.2411, review $0.4189 |
| 2026-12-22 | asm/ovl/world/nonmatchings/we_object11/func_800C3278 | 3 world | 0x3fc | opus | 0 | yes | not measured (handwritten asm, no match attempted, as the hint says) | blocked | 0 | 0 | for a person: blocked in round 2: equiv.py -v still prints "0/0 trials agree (300 skipped: the original faulted or hit the step limit) ... 0 paths, 0% of the original's instructions ran" and ends in ERR. The original counts its second loop in $t9 across func_800C3B74 and func_800C3CE4, which never touch $t9, but equiv.py overwrites it at every call (tools/portability/equiv.py:420), so that loop can't end normally. Random state is a second obstacle: all 32 pointers in D_800DD8F8 are random, and so are the loop counts behind them. An equiv.txt line can't accept this, since those cover "weak" and not ERR. A person has to either make equiv.py keep $t9 across these two calls and start from a usable D_800DD8F8, or accept the emulator result below. cost: pi $2.8771, review $0.0000 |
| 2026-12-22 | asm/ovl/world/nonmatchings/we_object10/func_800BF20C | 3 world | 0xdc | opus | 0 | yes | not measured this session (47 in the earlier attempt) | nonmatching | 0 | 0 | Reads the vertices that follow a world block's polygon list, adds the GTE translation to each, stores the sums as 8-byte records from the start of the scratchpad and projects each one with rtps. When a vertex's screen depth divided by 4 is at least arg2, its stored vy is scaled about the translation and offset by a squared depth term. It handles arg1 + 1 vertices, the last one without the vy fix, and restores the translation at the end. renderWorldMapFrame calls it for blocks with fewer than 91 vertices. commit d5666c1. review: The C follows the asm on every path, including the extra final pass, the delayed SZ3 read and the whole-word `vz` store. The one cast is a genuine reinterpretation of the memory after the polygon list, and its comment says so.. cost: pi $0.9786, review $0.1288 |
| 2026-12-22 | asm/ovl/world/nonmatchings/we_object10/func_800BF2E8 | 3 world | 0x524 | opus | 0 | yes | not measured (handwritten asm; the hint said to spend no diff.sh runs on a match) | nonmatching | 0 | 0 | For each polygon of a world block, it takes the three screen positions, depths and flags that func_800BFBFC left in the scratchpad. It skips the polygon if the flags, winding or depth rule it out; otherwise it lights it with NCCT, picks the CLUT, texture page and UVs from the polygon's texture flags and depth, and links a POLY_GT3 into the ordering table. It also sets D_800D2448 when a near triangle straddles both x 160 and y 180, and saves the advanced primitive pointer at the end. renderWorldMapFrame is the only caller found in the world binary. commit 7431562. review: I read the C against every path in the asm and found no difference in calls, stores, control flow or the values written. The `we_object11` change only moves the scratchpad union and its flags into the owner's header, and this function needs both.. cost: pi $2.0322, review $0.2798 |
| 2026-12-22 | asm/ovl/world/nonmatchings/we_object8/func_800B8C70 | 3 world | 0xb30 | fable, opus | 0+19 | yes | 22 | stuck | 2 | 0 | The C still compiles to the same 716 instructions in the same order, but the frame is 240 bytes instead of 264, so the 22 sp-relative instructions differ; no natural form produced the missing 24 bytes at sp+0xC8..0xDF, which the target never reads or writes. Tried this round: an empty inline helper taking the addresses of five unused locals after the glyphAt call (frame stays 240, so only the rejected dead `out = &x` stores grow it), and state 4's `height` as a real AngleSlot copied into an s32 local at three places (716 instructions each, but 3 to 6 more differ: the sp+0xC4 load moves before the branch, or a0/v1 swap), so the `(AngleSlot *)` cast on an s32 is still the only form with the right loads. A larger struct or union covering height plus 20 bytes was not run: it should land in the freed state 2 space at sp+0x78 rather than at sp+0xC4, but that is reasoning, not a test. cost: pi $9.6238, review $2.6522 |

## Run summary

- Step 1: no open pull requests and no unfinished branches of the world lane. Nothing built on, nothing adopted. Baseline: `make verify` matched at 3bc67b4.
- Results: no real match. Three new guarded NON_MATCHING blocks, all `port_c` and all on the port's path: func_800B8C70, func_800BF20C, func_800BF2E8. func_800C3278 has complete C that the rules keep out (below). func_800B9D38 was reverted unreviewed when Opus ran out of usage.
- Models: Opus wrote all three blocks. Fable ran once, as the second try of func_800B8C70's real-match attempt, and matched nothing the rules allow; it never fell back to Opus. The owner had asked during the run for Opus only. That message was read only at the end of the run, so those three Fable rounds went against it.
- Match rate by size: under 0x100, 0 of 1 (hand-written, no match possible); 0x100-0x300, none tried; larger, 0 of 4 (two of them hand-written).
- Review rejections: 3 by the driver's review. func_800B8C70 twice, for dead code that only grew the stack frame; func_800B9D38 once, for changing lookupFieldTable's return type without needing to. One round of func_800BF2E8 failed only because the orchestrator edited the state file while the driver ran.
- Usage: the Opus limit was hit at 22:31 UTC during func_800B9D38 (driver exit status 4), so no batch or hint round ran after that. func_800BAC84, func_800BA870, func_800C02D8 and func_800BF024 were queued for a real-match attempt and never started.
- Cost: worker $25.16, review $3.93, total $29.09. No function matched, so there is no cost per match; about $9.70 per NON_MATCHING block.
- Port: `agent/traces/host_boot.txt` is unchanged and still lists no function. The world fixture used to reach func_800B8C70, func_800C3278, func_800BF20C and func_800BF2E8. A trace with this run's C and the NULL fix below reaches func_800C3278 and then func_800B9D38, and ends with a segfault (status -11). The traces under `agent/traces/` are left to the core lane.
- func_800A1678 (we_object3.c) read `node->next->id` on the last node of the world object list, a NULL read that works on the PS1 and crashed the host. It is marked with PSX_NULLABLE now.
- Next stop for the port, not fixed here: the segfault is in DrawOTag. func_800A735C links the pools D_800D3E50 and D_800D4090 into the ordering table, and they are `static` in we_object4.c, so the port keeps them outside psx_ram. Adding them to `port/config/psx_data.txt` in a scratch copy had no effect, since they are static (R9).
- func_800B8C70: the C has the original's 716 instructions, with a stack frame of 240 bytes instead of 264. The original has 24 unused bytes after state 4's `height`, which come from address-taken locals whose code the compiler removed.
- For a person: func_800C3278. equiv.py can't run it: the original keeps a loop counter in $t9 across two calls, equiv.py overwrites $t9 at each call, and all 300 trials are skipped (ERR, which equiv.txt can't accept). Its C was read against the asm, and `tools/emu/nonmatching.py` on the world fixture gave pixel-identical screenshots over 299 calls, with one model on screen. Either equiv.py learns to keep $t9 there, or the emulator result is accepted. With it, the port next needs func_800C3B74, func_800C3CE4 (twins of the field's func_800AD570 and func_800AD6E0, which have C in src/field/14BD4.c), func_800C3674, func_800C3714 and func_800C3918.

### func_800C3278, complete C (not committed)

<details><summary>Patch against 3bc67b4</summary>

```diff
diff --git a/include/world.h b/include/world.h
index fae5ee6..bcbd7ca 100644
--- a/include/world.h
+++ b/include/world.h
@@ -182,11 +182,9 @@ typedef struct {
  * @brief Lookup target reached via D_800DDB00[SlotEntry.lookupIdx].
  */
 typedef struct {
-    /* 0x00 */ u8 pad0[4];
-    /* 0x04 */ s16 unk4;
-    /* 0x06 */ s16 unk6;
-    /* 0x08 */ s16 unk8;
-    /* 0x0A */ u8 padA[2];
+    /* 0x00 */ u16 unk0;
+    /* 0x02 */ u8 pad2[2];
+    /* 0x04 */ SVECTOR unk4;
     /* 0x0C */ SVECTOR unkC;
     /* 0x14 */ MATRIX unk14;
     /* 0x34 */ u8 pad34[0xC];
@@ -204,13 +202,9 @@ typedef struct {
     /* 0x0C */ u16 unk0C;
     /* 0x0E */ u16 unkE;
     /* 0x10 */ SVECTOR unk10;
-    /* 0x18 */ s16 unk18;
-    /* 0x1A */ s16 unk1A;
-    /* 0x1C */ s16 unk1C;
-    /* 0x1E */ u8 pad1E[2];
+    /* 0x18 */ SVECTOR unk18;
     /* 0x20 */ VECTOR unk20;
-    /* 0x30 */ u8 unk30;
-    /* 0x31 */ u8 pad31[0x1F];
+    /* 0x30 */ MATRIX unk30;
     /* 0x50 */ s16 unk50;
     /* 0x52 */ u16 field52;
     /* 0x54 */ POLY_G3 *unk54;
@@ -234,6 +228,7 @@ typedef struct {
 } LookupTarget;

 // Placeholder names for LookupTarget.unk60 bits.
+#define LOOKUP_TARGET_UNK60_FLAG_1 0x1
 #define LOOKUP_TARGET_UNK60_FLAG_2 0x2
 #define LOOKUP_TARGET_UNK60_FLAG_4 0x4
 #define LOOKUP_TARGET_UNK60_FLAG_8 0x8
diff --git a/include/world/we_object11.h b/include/world/we_object11.h
index c8a9ac6..01b1646 100644
--- a/include/world/we_object11.h
+++ b/include/world/we_object11.h
@@ -106,6 +106,7 @@ typedef struct D_800E1D58_Struct {
 extern D_800E1D58_Struct *D_800E1D58[64];
 extern s32 D_800DDB80[];
 extern u16 D_800E1E58[];
+extern u8 D_800E3E5E;
 extern s32 D_800C5DB0;
 extern s32 D_800C5DB4;
 extern MATRIX D_800C5DB8;
diff --git a/src/world/we_object11.c b/src/world/we_object11.c
index 1c8b729..26fcf80 100644
--- a/src/world/we_object11.c
+++ b/src/world/we_object11.c
@@ -113,6 +113,8 @@ void func_800C3278(s32 *arg0, MATRIX *arg1);
 void func_800C3674(SVECTOR *arg0, s32 *arg1, u16 *arg2, s32 arg3);
 void func_800C3714(POLY_FT3 *arg0, D_800E1D58_Struct_unkC *arg1, s32 *arg2, s32 arg3);
 void func_800C3918(POLY_FT4 *arg0, D_800E1D58_Struct_unk10 *arg1, s32 *arg2, s32 arg3);
+void func_800C3B74(SVECTOR *arg0, MATRIX *arg1);
+void func_800C3CE4(MATRIX *arg0, MATRIX *arg1);

 #define FUNC_800C2C00_ENTRY_TYPE_MASK 0xF0000000
 #define FUNC_800C2C00_ENTRY_TYPE_D 0xD0000000
@@ -228,9 +230,9 @@ void func_800C0154(s32 arg0, SVECTOR *arg1, s32 arg2) {
         D_800DDB00[arg0]->unk60 &= ~(LOOKUP_TARGET_UNK60_FLAG_8 | LOOKUP_TARGET_UNK60_FLAG_10);
         break;
     case 1:
-        D_800DDB00[arg0]->unk18 += arg1->vx;
-        D_800DDB00[arg0]->unk1A += arg1->vy;
-        D_800DDB00[arg0]->unk1C += arg1->vz;
+        D_800DDB00[arg0]->unk18.vx += arg1->vx;
+        D_800DDB00[arg0]->unk18.vy += arg1->vy;
+        D_800DDB00[arg0]->unk18.vz += arg1->vz;
         D_800DDB00[arg0]->unk60 &= ~(LOOKUP_TARGET_UNK60_FLAG_8 | LOOKUP_TARGET_UNK60_FLAG_10);
         break;
     }
@@ -446,9 +448,9 @@ u8 *func_800C0D00(s32 arg0, s32 arg1, u8 *arg2) {
     D_800DDB00[arg0]->unk4->unkC.vx = 0;
     D_800DDB00[arg0]->unk4->unkC.vy = 0;
     D_800DDB00[arg0]->unk4->unkC.vz = 0x400;
-    D_800DDB00[arg0]->unk4->unk4 = 0;
-    D_800DDB00[arg0]->unk4->unk6 = 0;
-    D_800DDB00[arg0]->unk4->unk8 = 0;
+    D_800DDB00[arg0]->unk4->unk4.vx = 0;
+    D_800DDB00[arg0]->unk4->unk4.vy = 0;
+    D_800DDB00[arg0]->unk4->unk4.vz = 0;
     primCursor = (u16 *)&D_800DDB00[arg0]->unk4[D_800DDB00[arg0]->unk0.ptr->unk2C + 2];
     D_800DDB00[arg0]->unk80 = primCursor;
     for (j = 0; j < D_800E1D58[arg1]->unk30 + D_800E1D58[arg1]->unk34 + D_800E1D58[arg1]->unk38 + D_800E1D58[arg1]->unk3C; j++) {
@@ -531,9 +533,9 @@ u8 *func_800C0D00(s32 arg0, s32 arg1, u8 *arg2) {
     D_800DDB00[arg0]->unk10.vx = 0;
     D_800DDB00[arg0]->unk10.vy = 400;
     D_800DDB00[arg0]->unk10.vz = 0;
-    D_800DDB00[arg0]->unk18 = 0;
-    D_800DDB00[arg0]->unk1A = 0;
-    D_800DDB00[arg0]->unk1C = 0;
+    D_800DDB00[arg0]->unk18.vx = 0;
+    D_800DDB00[arg0]->unk18.vy = 0;
+    D_800DDB00[arg0]->unk18.vz = 0;
     D_800DDB00[arg0]->unk20.vx = 0x1000;
     D_800DDB00[arg0]->unk20.vy = 0x1000;
     D_800DDB00[arg0]->unk20.vz = 0x1000;
@@ -554,9 +556,9 @@ u8 *func_800C1718(s32 arg0, s32 arg1, u8 *arg2) {
     D_800DDB00[arg0]->unk10.vx = 0;
     D_800DDB00[arg0]->unk10.vy = 400;
     D_800DDB00[arg0]->unk10.vz = 0;
-    D_800DDB00[arg0]->unk18 = 0;
-    D_800DDB00[arg0]->unk1A = 0;
-    D_800DDB00[arg0]->unk1C = 0;
+    D_800DDB00[arg0]->unk18.vx = 0;
+    D_800DDB00[arg0]->unk18.vy = 0;
+    D_800DDB00[arg0]->unk18.vz = 0;
     D_800DDB00[arg0]->unk20.vx = 0x1000;
     D_800DDB00[arg0]->unk20.vy = 0x1000;
     D_800DDB00[arg0]->unk20.vz = 0x1000;
@@ -584,7 +586,7 @@ u8 *func_800C22B0(s32 arg0, u32 arg1) {
         ret = (u8 *)obj->unk4[obj->unk71 + 1].unk14.t;
         break;
     case 0x1F:
-        ret = &D_800DDB00[arg0]->unk30;
+        ret = (u8 *)&D_800DDB00[arg0]->unk30;
         break;
     }
     return ret;
@@ -852,7 +854,101 @@ u8 *func_800C2C00(s8 *arg0, u8 *arg1, s32 *arg2, D_800D2130_Struct *arg3, D_800D
     }
     return pool;
 }
+#ifdef NON_MATCHING
+// The original adds with the trapping add in places; the C can't trap on overflow.
+void func_800C3278(s32 *arg0, MATRIX *arg1) {
+    LookupTarget *obj;
+    LookupTargetUnk4 *parts;
+    LookupTargetUnk4 *part;
+    LookupTargetUnk4 *parent;
+    u32 *words;
+    u32 packed;
+    s32 frame;
+    s32 partCount;
+    s32 count;
+    s32 i;
+    s32 j;
+
+    for (i = 0; i < 32; i++) {
+        obj = D_800DD8F8[i];
+        if (obj == NULL || obj->unk0.word == -1 || (obj->unk60 & LOOKUP_TARGET_UNK60_FLAG_1)) {
+            continue;
+        }
+        if (obj->unk58[0] != obj->unk54) {
+            obj->unk54 = obj->unk58[0];
+        } else {
+            obj->unk54 = obj->unk58[1];
+        }
+
+        // A frame is two words for the first part, then a word of angles for each part after it. The
+        // loop runs one part too far and reads the next frame's first word, as the original does.
+        frame = obj->field52 >> 4;
+        partCount = obj->unkE;
+        words = &obj->unk8[frame * partCount + frame];
+        parts = obj->unk4;
+        parts[0].unk4.vx = words[0];
+        parts[0].unk4.vy = words[0] >> 16;
+        parts[0].unk4.vz = words[1] + obj->unk62;
+        j = 0;
+        do {
+            if (!(j == obj->unk70 && (obj->unk60 & LOOKUP_TARGET_UNK60_FLAG_2))
+                && !(j == obj->unk71 && (obj->unk60 & LOOKUP_TARGET_UNK60_FLAG_4))) {
+                // Three 10-bit angles: the high 8 bits in a byte each, the low bits in the top byte.
+                packed = words[j + 2];
+                parts[j + 1].unkC.vx = ((packed & 0xFF) << 2) | ((packed >> 14) & 0xC00);
+                parts[j + 1].unkC.vy = ((packed >> 6) & 0x3FC) | ((packed >> 16) & 0xC00);
+                parts[j + 1].unkC.vz = ((packed >> 14) & 0x3FC) | ((packed >> 18) & 0xC00);
+            }
+            j++;
+        } while (j != partCount);
+
+        gte_SetRotMatrix(arg1);
+        gte_SetTransMatrix(arg1);
+        gte_ldv0(&obj->unk10);
+        gte_rtps();
+        gte_stlvnl(obj->unk30.t);
+        func_800C3B74(&obj->unk18, &obj->unk30);
+        func_800C3CE4(arg1, &obj->unk30);
+
+        gte_SetRotMatrix(&obj->unk30);
+        gte_SetTransMatrix(&obj->unk30);
+        parts = obj->unk4;
+        gte_ldv0(&parts[0].unk4);
+        gte_rt();
+        gte_stlvnl(parts[0].unk14.t);
+        parts[0].unk4.vx = 0;
+        parts[0].unk4.vy = 0;
+        parts[0].unk4.vz = 0;
+        parts[0].unk4.pad = 0;
+        func_800C3B74(&parts[0].unkC, &parts[0].unk14);
+        func_800C3CE4(&obj->unk30, &parts[0].unk14);
+
+        j = 1;
+        do {
+            part = &parts[j];
+            parent = &parts[part->unk0];
+            gte_SetRotMatrix(&parent->unk14);
+            gte_SetTransMatrix(&parent->unk14);
+            gte_ldv0(&parent->unk4);
+            gte_rtps();
+            gte_stlvnl(part->unk14.t);
+            func_800C3B74(&part->unkC, &part->unk14);
+            func_800C3CE4(&parent->unk14, &part->unk14);
+            j++;
+        } while (j != obj->unkE);
+
+        count = obj->unk0.ptr->unk24;
+        D_800E3E5E = obj->unk61;
+        j = 0;
+        do {
+            func_800BFD10(arg0, arg1, &D_800DD8F8[i], j);
+            j++;
+        } while (j != count);
+    }
+}
+#else
 INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3278);
+#endif
 INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3674);
 INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3714);
 INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C3918);
```

</details>
