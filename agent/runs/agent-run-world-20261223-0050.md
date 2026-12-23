# Agent run agent-run-world-20261223-0050

| date | key | tier | size | model(s) | diff runs | hint given | best diff | result | review rejections | lint errors | notes |
|------|-----|------|------|----------|-----------|------------|-----------|--------|-------------------|-------------|-------|
| 2026-12-23 | asm/ovl/world/nonmatchings/we_object9/func_800BA870 | 3 world | 0x414 | opus | 58 | yes | 0 | matched | 0 | 0 | Walks eight 0x4C-byte records, adds 0x400 to each record's five counters, clamps them to 0..0x6000 (returning 1 if any went over the limit) and uses each counter to interpolate a point between two neighbouring vectors of the record's seven. It projects the five points, and if the nearest depth (the smallest of the last three, divided by 4) is under 0x2000, it adds four semi-transparent gouraud lines joining them, plus a draw-tpage primitive, to the scene's ordering table. commit a1b3243. review: The C reads as natural code. The two odd spots, the repeated clamp and `nextIdx`, each have a comment explaining them. The read past the end of `pts` only affects `sxy[5]` and `sz[2]`, and neither appears to be used, so it should be harmless in a native build.. cost: pi $1.6307, review $0.1164 |
| 2026-12-23 | asm/ovl/world/nonmatchings/we_object9/func_800BAC84 | 3 world | 0x4cc | opus | 8 | yes | 0 | matched | 0 | 0 | For each of the 8 0x4C-byte records at arg0, it sets unk0[6] to the unk1C vector of D_800DBFB8[D_800C5C18] (vy lowered by 200), with func_8009CC3C() >> 3 added on each axis. It uses the GTE to rotate two vectors by an angle about Y (i * 512 plus func_8009CC3C()) and translate them by that lowered vector, giving unk0[0] (vy raised by 200) and a second point (vy lowered by 512), then fills unk0[1..5] by interpolating in quarter steps between unk0[0], the second point and the lowered vector. commit ab4e701. review: The match replaces the guarded block cleanly. Walking `arg0` and `dst` is justified because the indexed version was the one that didn't match, and the `next` temporary has a comment giving the reason.. cost: pi $1.0269, review $0.0941 |
| 2026-12-23 | asm/ovl/world/nonmatchings/we_object11/func_800C02D8 | 3 world | 0x9cc | opus | 12 | yes | 0 (diff.sh prints 2, but both are the same address: the target says D_800DD986, the C says D_800DD980 + 6. With the C placed in src/, make verify-world reported MATCH, SHA1 eb63f1c05a576b9634482411255b43142bfdee5d.) | blocked | 0 | 0 | for a person: blocked in round 1: The match is complete and needs the return local `ret` left unset when arg1 is neither 0x11 nor 0x12, because the original returns the caller's $s3 there. The driver's clang check rejects that ("variable 'ret' is used uninitialized whenever 'if' condition is false", -Wsometimes-uninitialized), and setting ret would add an instruction. That is the only check I ran that failed: there were no compiler warnings in the file and portability/run.py --bin world had 0 new findings. A person has to decide whether to allow this warning for this function. docs/port-requests.md R14 already lists the unset return value. If it is allowed, replace the whole #ifdef/#else/#endif in src/world/we_object11.c with the function from permuter/func_800C02D8/base.c. Also copy its FUNC_800C02D8_UNK44_SIZE and FUNC_800C02D8_PACK defines, and drop FUNC_800C02D8_UNK44_WORDS. For review: the match needs FUNC_800C02D8_PACK to be a do { } while (0) macro, and the middle of the 0x11 path to go through a pointer to the D_800E1D58 entry (commented in the code). The two unused arrays that set the stack frame are commented too. cost: pi $2.0026, review $0.0000 |

## Run summary

- Step 1: no open pull requests and no unfinished branches of the world lane. Nothing built on, nothing adopted. Baseline: `make verify` matched at 0fa5092.
- Work order: the session that started the run changed it before the first function. func_800B9D38 was dropped because pull request #227 already has C for it, and func_800B4AA0 because it waits on the owner's decision about an unset register. The run went straight to real-match attempts on NON_MATCHING functions.
- Results: two real matches, func_800BA870 and func_800BAC84, both guarded NON_MATCHING blocks before. A byte match of func_800C02D8 that the rules keep out (below). No new NON_MATCHING block.
- Models: Opus only, for every worker and review, as the owner asked. Each function was a hint round written from the target asm, and each needed one worker round. No Fable or flash round ran, so there is nothing to compare or fall back from.
- Match rate by size: under 0x100 and 0x100-0x300, none tried; larger, 2 of 3 committed.
- Review rejections: none by the driver's review. My check found one wrong statement in the review of func_800BA870: it said the depth of the point read past the end of `pts` isn't used, but it is one of the three depths in the nearest-depth test. The code is right, since the original does the same, but see "For a person".
- Cost: worker $4.66, review $0.21, total $4.87; $2.44 per match.
- Port: the world lane doesn't trace. `agent/traces/host_boot.txt` lists no function. The host port builds. `pick.py stats --lane world` gives 7 functions on the port's path with no C: func_800B4AA0, func_800B9D38, func_800BF80C, func_800C3278, func_800C3674, func_800C3714 and func_800C3918. None was in this run's work order. The two matches weren't on that list, since they already had NON_MATCHING C.
- func_800BF024 and func_800BFBFC weren't tried: their asm is hand-written, so no C can match it. The reasons are in the state notes.
- func_800B8C70 (24 bytes of stack frame short): I tried unused arrays in state 4 by hand, and none gives the right frame. Details in the state note.
- For a person: func_800C02D8. The C below matches byte for byte (`make verify-world`, no new compiler warnings or portability findings). It returns a local that is unset when arg1 is neither 0x11 nor 0x12, because the original returns the caller's $s3 there, and clang's -Wsometimes-uninitialized check rejects that. No caller takes that path. Either allow the warning for this function and apply the patch, or keep the NON_MATCHING block.
- For a person: func_800BA870 reads a sixth point from past the end of its five-point array. On the PS1 those are the first screen positions; in a native build they are whatever the compiler puts there, and that can change which depth the lines are sorted at, or whether they are drawn. The old NON_MATCHING C kept both arrays in one struct, but every form I tried with the struct loses the match (42 instructions or more).
- CI: the first run on pull request #236 failed in "NON_MATCHING C behaves like its asm". equiv.py took the inline helper func_800B8C70_1, from the last world run, for a function of its own. #229 had already fixed that on `main`, so this run merged `main` again. That also brought in #227's C for func_800B9D38, whose record is now `nonmatching`; it is off the list of functions with no C above.

### func_800C02D8, matching C (not committed)

<details><summary>Patch against 0fa5092</summary>

```diff
diff --git a/src/world/we_object11.c b/src/world/we_object11.c
index 6419119..f838244 100644
--- a/src/world/we_object11.c
+++ b/src/world/we_object11.c
@@ -54,7 +54,14 @@ typedef struct {
 #define FUNC_800C02D8_MODE_WEIGHTS 0x12
 #define FUNC_800C02D8_RECORD_TRI 0x25010607
 #define FUNC_800C02D8_RECORD_QUAD 0x2D010709
-#define FUNC_800C02D8_UNK44_WORDS 0x80
+#define FUNC_800C02D8_UNK44_SIZE 0x200
+// Packs one 12-bit value: the high byte goes to byte[axis] and the next two bits into byte[3].
+#define FUNC_800C02D8_PACK(rec, op, axis, value, src, shift, mask) \
+    do { \
+        (value) = *(src)++; \
+        (rec).byte[3] op ((value) >> (shift)) & (mask); \
+        (rec).byte[axis] = (value) >> 2; \
+    } while (0)
 #define FUNC_800C02D8_GREY 0x80
 
 /** One of the model's 64-byte polygon records. */
@@ -235,24 +242,27 @@ void func_800C0224(s32 arg0, VECTOR *arg1, s32 arg2) {
         break;
     }
 }
-#ifdef NON_MATCHING
 u8 *func_800C02D8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
-    func_800C0CA4_arg1 *header;
+    u8 unusedBefore[24]; // never used, but the compiled code only matches the original with it
     func_800C02D8_record rec;
+    u8 unusedAfter[72]; // never used, but the compiled code only matches the original with it
+    func_800C0CA4_arg1 *header;
     func_800C02D8_record *recs;
+    D_800E1D58_Struct **obj;
     u16 *src;
-    u32 *end;
+    u16 *data;
+    u8 *ret;
     u32 packed;
     u16 value;
     u16 second;
+    s32 slot;
     s32 sum;
-    s32 weighted;
     s32 words;
     s32 halves;
-    s32 count;
-    s32 points;
     s32 records;
-    s32 slot;
+    s32 prim;
+    u16 count;
+    u16 points;
     u16 triCount;
     u16 quadCount;
     s32 i;
@@ -260,133 +270,131 @@ u8 *func_800C02D8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
     s32 k;
 
     if (arg1 == FUNC_800C02D8_MODE_WEIGHTS) {
+        slot = arg3;
         src = arg0;
         words = 0;
         halves = 0;
-        for (i = 0; i < D_800E1D58[arg3]->unk52; i++) {
+        for (i = 0; i < D_800E1D58[slot]->unk52; i++) {
             count = *src++;
             points = *src++;
-            D_800E1D58[arg3]->unk54[halves++] = count;
-            D_800E1D58[arg3]->unk54[halves++] = points + 1;
+            D_800E1D58[slot]->unk54[halves++] = count;
+            D_800E1D58[slot]->unk54[halves++] = points + 1;
             for (j = 0; j < count; j++) {
-                ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words].half.lo = *src++;
+                ((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words].half.lo = *src++;
                 second = *src++;
-                ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words].half.hi = -*src++;
-                ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words + 1].half.lo = second;
-                words += 2;
+                ((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words++].half.hi = -*src++;
+                ((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words++].half.lo = second;
                 for (k = 0; k < points; k++) {
-                    value = *src++;
-                    ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words].byte[3] = (value >> 10) & 0x3;
-                    ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words].byte[0] = value >> 2;
-                    value = *src++;
-                    ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words].byte[3] |= (value >> 8) & 0xC;
-                    ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words].byte[1] = value >> 2;
-                    value = *src++;
-                    ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words].byte[3] |= (value >> 6) & 0x30;
-                    ((func_800C02D8_weight *)D_800E1D58[arg3]->unk58)[words].byte[2] = value >> 2;
+                    FUNC_800C02D8_PACK(((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words], =, 0, value, src, 10, 0x3);
+                    FUNC_800C02D8_PACK(((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words], |=, 1, value, src, 8, 0xC);
+                    FUNC_800C02D8_PACK(((func_800C02D8_weight *)D_800E1D58[slot]->unk58)[words], |=, 2, value, src, 6, 0x30);
                     words++;
                 }
             }
         }
-        return (u8 *)&D_800E1D58[arg3]->unk58[words];
-    }
-    if (arg1 != FUNC_800C02D8_MODE_MODEL) {
-        /**
-         * The original returns whatever the caller left in $s3, which it never sets on this path
-         * (docs/port-requests.md R14). Its only caller, func_800C0CA4, passes
-         * FUNC_800C02D8_MODE_MODEL, which calls it again only with FUNC_800C02D8_MODE_WEIGHTS.
-         */
-        return NULL;
+        return (u8 *)&D_800E1D58[slot]->unk58[words];
     }
-    header = arg0;
-    D_800E1D58[arg3]->unk24 = header->unk10;
-    D_800E1D58[arg3]->unk28 = header->unk14;
-    D_800E1D58[arg3]->unk2C = header->unk0;
-    D_800E1D58[arg3]->unk30 = header->unk18;
-    D_800E1D58[arg3]->unk34 = header->unk1A;
-    D_800E1D58[arg3]->unk38 = header->unk1C;
-    D_800E1D58[arg3]->unk3C = header->unk1E;
-    D_800C5DB0 = header->unk4;
-    D_800C5DB4 = header->unk8;
-    records = header->unkC;
-    D_800E1D58[arg3]->unk0 = (LookupTargetUnk4 *)(D_800E1D58[arg3] + 1);
-    D_800E1D58[arg3]->unk4 = (D_800E1D58_Struct_unk4 *)&D_800E1D58[arg3]->unk0[header->unk0 + 1];
-    D_800E1D58[arg3]->unk8 = (D_800E1D58_Struct_unk8 *)&D_800E1D58[arg3]->unk4[D_800E1D58[arg3]->unk30];
-    D_800E1D58[arg3]->unkC = (D_800E1D58_Struct_unkC *)&D_800E1D58[arg3]->unk8[D_800E1D58[arg3]->unk34];
-    D_800E1D58[arg3]->unk10 = (D_800E1D58_Struct_unk10 *)&D_800E1D58[arg3]->unkC[D_800E1D58[arg3]->unk38];
-    D_800E1D58[arg3]->unk14 = (SVECTOR *)&D_800E1D58[arg3]->unk10[D_800E1D58[arg3]->unk3C];
-    D_800E1D58[arg3]->unk18 = &D_800E1D58[arg3]->unk14[header->unk8];
-    D_800E1D58[arg3]->unk1C = (D_800E1D58_Struct_unk1C *)&D_800E1D58[arg3]->unk18[header->unk4];
-    D_800E1D58[arg3]->unk20 = (D_800E1D58_Struct_unk20 *)&D_800E1D58[arg3]->unk1C[header->unk10];
-    FastMemCpy((u8 *)&D_800E1D58[arg3]->unk0[1], (u8 *)header + header->unk20, D_800E1D58[arg3]->unk2C * sizeof(LookupTargetUnk4));
-    FastMemCpy((u8 *)D_800E1D58[arg3]->unk18, (u8 *)header + header->unk24, D_800C5DB0 * sizeof(SVECTOR));
-    FastMemCpy((u8 *)D_800E1D58[arg3]->unk14, (u8 *)header + header->unk28, header->unk8);
-    FastMemCpy((u8 *)D_800E1D58[arg3]->unk1C, (u8 *)header + header->unk30, D_800E1D58[arg3]->unk24 * sizeof(D_800E1D58_Struct_unk1C));
-    FastMemCpy((u8 *)D_800E1D58[arg3]->unk20, (u8 *)header + header->unk34, D_800E1D58[arg3]->unk28 * sizeof(D_800E1D58_Struct_unk20));
-    packed = header->unk3C;
-    D_800E1D58[arg3]->unk5C = packed;
-    D_800E1D58[arg3]->unk5D = packed >> 8;
-    D_800E1D58[arg3]->unk5E = packed >> 16;
-    src = header->unk38.halves;
-    D_800E1D58[arg3]->unk52 = *src;
-    D_800E1D58[arg3]->unk54 = (u16 *)&D_800E1D58[arg3]->unk20[header->unk14];
-    D_800E1D58[arg3]->unk58 = (u32 *)&D_800E1D58[arg3]->unk54[D_800E1D58[arg3]->unk52 * 2];
-    func_800C02D8(src + 1, FUNC_800C02D8_MODE_WEIGHTS, 0, arg3);
-    sum = 0;
-    weighted = 0;
-    for (i = 0; i < D_800E1D58[arg3]->unk52; i++) {
-        sum += D_800E1D58[arg3]->unk54[i * 2];
-        weighted += D_800E1D58[arg3]->unk54[i * 2] * D_800E1D58[arg3]->unk54[i * 2 + 1];
-    }
-    end = &D_800E1D58[arg3]->unk58[weighted + sum];
-    D_800E1D58[arg3]->unk44 = (u8 *)end;
-    end += FUNC_800C02D8_UNK44_WORDS;
-    triCount = 0;
-    quadCount = 0;
-    recs = (func_800C02D8_record *)((u8 *)header + header->unk2C);
-    for (i = 0; i < records; i++) {
-        rec = recs[i];
-        if (rec.unk0 == FUNC_800C02D8_RECORD_TRI) {
-            slot = triCount;
-            D_800E1D58[arg3]->unkC[slot].unk0 = rec.unkC;
-            D_800E1D58[arg3]->unkC[slot].unk2 = rec.unkE;
-            D_800E1D58[arg3]->unkC[slot].unk4 = rec.unk10;
-            D_800E1D58[arg3]->unkC[slot].unk6 = rec.unk2C + D_800E1BD0[rec.unk36];
-            D_800E1D58[arg3]->unkC[slot].unk8 = rec.unk2E + D_800E1BD0[rec.unk36];
-            D_800E1D58[arg3]->unkC[slot].unkA = rec.unk30 + D_800E1BD0[rec.unk36];
-            D_800E1D58[arg3]->unkC[slot].unkC = D_800DD980[arg2][rec.unk36];
-            D_800E1D58[arg3]->unkC[slot].unkE = D_800E1BD8[arg2][rec.unk36];
-            D_800E1D58[arg3]->unkC[slot].unk10.r = FUNC_800C02D8_GREY;
-            D_800E1D58[arg3]->unkC[slot].unk10.g = FUNC_800C02D8_GREY;
-            D_800E1D58[arg3]->unkC[slot].unk10.b = FUNC_800C02D8_GREY;
-            D_800E1D58[arg3]->unkC[slot].unk10.cd = rec.unk1D;
-            triCount++;
-            D_800E1D58[arg3]->unkC[slot].unk14 = rec.unk8;
-        } else if (rec.unk0 == FUNC_800C02D8_RECORD_QUAD) {
-            slot = quadCount;
-            D_800E1D58[arg3]->unk10[slot].unk0 = rec.unkC;
-            D_800E1D58[arg3]->unk10[slot].unk2 = rec.unkE;
-            D_800E1D58[arg3]->unk10[slot].unk4 = rec.unk10;
-            D_800E1D58[arg3]->unk10[slot].unk6 = rec.unk12;
-            D_800E1D58[arg3]->unk10[slot].unk8 = rec.unk2C + D_800E1BD0[rec.unk36];
-            D_800E1D58[arg3]->unk10[slot].unkA = rec.unk2E + D_800E1BD0[rec.unk36];
-            D_800E1D58[arg3]->unk10[slot].unkC = rec.unk30 + D_800E1BD0[rec.unk36];
-            D_800E1D58[arg3]->unk10[slot].unkE = rec.unk32 + D_800E1BD0[rec.unk36];
-            D_800E1D58[arg3]->unk10[slot].unk10 = D_800DD980[arg2][rec.unk36];
-            D_800E1D58[arg3]->unk10[slot].unk12 = D_800E1BD8[arg2][rec.unk36];
-            D_800E1D58[arg3]->unk10[slot].unk14.r = FUNC_800C02D8_GREY;
-            D_800E1D58[arg3]->unk10[slot].unk14.g = FUNC_800C02D8_GREY;
-            D_800E1D58[arg3]->unk10[slot].unk14.b = FUNC_800C02D8_GREY;
-            D_800E1D58[arg3]->unk10[slot].unk14.cd = rec.unk1D;
-            quadCount++;
-            D_800E1D58[arg3]->unk10[slot].unk18 = rec.unk8;
+    if (arg1 == FUNC_800C02D8_MODE_MODEL) {
+        header = arg0;
+        slot = arg3;
+        D_800E1D58[slot]->unk24 = header->unk10;
+        D_800E1D58[slot]->unk28 = header->unk14;
+        D_800E1D58[slot]->unk2C = header->unk0;
+        D_800E1D58[slot]->unk30 = header->unk18;
+        D_800E1D58[slot]->unk34 = header->unk1A;
+        D_800E1D58[slot]->unk38 = header->unk1C;
+        D_800E1D58[slot]->unk3C = header->unk1E;
+        D_800C5DB0 = header->unk4;
+        D_800C5DB4 = header->unk8;
+        records = header->unkC;
+        // The match needs the pointers below re-read through obj, not through D_800E1D58[slot].
+        obj = &D_800E1D58[slot];
+        (*obj)->unk0 = (LookupTargetUnk4 *)(*obj + 1);
+        (*obj)->unk4 = (D_800E1D58_Struct_unk4 *)(&(*obj)->unk0[header->unk0] + 1);
+        (*obj)->unk8 = (D_800E1D58_Struct_unk8 *)&(*obj)->unk4[(*obj)->unk30];
+        (*obj)->unkC = (D_800E1D58_Struct_unkC *)&(*obj)->unk8[(*obj)->unk34];
+        (*obj)->unk10 = (D_800E1D58_Struct_unk10 *)&(*obj)->unkC[(*obj)->unk38];
+        (*obj)->unk14 = (SVECTOR *)&(*obj)->unk10[(*obj)->unk3C];
+        (*obj)->unk18 = &(*obj)->unk14[header->unk8];
+        (*obj)->unk1C = (D_800E1D58_Struct_unk1C *)&(*obj)->unk18[header->unk4];
+        (*obj)->unk20 = (D_800E1D58_Struct_unk20 *)&(*obj)->unk1C[header->unk10];
+        FastMemCpy((u8 *)&(*obj)->unk0[1], (u8 *)header + header->unk20, (*obj)->unk2C * sizeof(LookupTargetUnk4));
+        FastMemCpy((u8 *)(*obj)->unk18, (u8 *)header + header->unk24, D_800C5DB0 * sizeof(SVECTOR));
+        FastMemCpy((u8 *)(*obj)->unk14, (u8 *)header + header->unk28, header->unk8);
+        FastMemCpy((u8 *)(*obj)->unk1C, (u8 *)header + header->unk30, (*obj)->unk24 * sizeof(D_800E1D58_Struct_unk1C));
+        FastMemCpy((u8 *)(*obj)->unk20, (u8 *)header + header->unk34, (*obj)->unk28 * sizeof(D_800E1D58_Struct_unk20));
+        packed = header->unk3C;
+        (*obj)->unk5C = packed;
+        (*obj)->unk5D = packed >> 8;
+        (*obj)->unk5E = packed >> 16;
+        data = header->unk38.halves;
+        (*obj)->unk52 = *data++;
+        (*obj)->unk54 = (u16 *)&(*obj)->unk20[header->unk14];
+        (*obj)->unk58 = (u32 *)&(*obj)->unk54[(*obj)->unk52 * 2];
+        func_800C02D8(data, FUNC_800C02D8_MODE_WEIGHTS, 0, slot);
+        sum = 0;
+        halves = 0;
+        for (j = 0; j < D_800E1D58[slot]->unk52; j++) {
+            sum += D_800E1D58[slot]->unk54[j * 2];
+            halves += D_800E1D58[slot]->unk54[j * 2] * D_800E1D58[slot]->unk54[j * 2 + 1];
+        }
+        ret = (u8 *)&D_800E1D58[slot]->unk58[halves + sum];
+        // Always true, but the original compares the address anyway.
+        if (D_800DD980[1] != NULL) {
+            D_800E1D58[slot]->unk44 = ret;
+            ret += FUNC_800C02D8_UNK44_SIZE;
+        }
+        triCount = 0;
+        quadCount = 0;
+        recs = (func_800C02D8_record *)((u8 *)arg0 + header->unk2C);
+        for (j = 0; j < records; j++) {
+            rec = *recs++;
+            switch (rec.unk0) {
+            case FUNC_800C02D8_RECORD_TRI:
+                prim = triCount;
+                D_800E1D58[slot]->unkC[prim].unk0 = rec.unkC;
+                D_800E1D58[slot]->unkC[prim].unk2 = rec.unkE;
+                D_800E1D58[slot]->unkC[prim].unk4 = rec.unk10;
+                D_800E1D58[slot]->unkC[prim].unk6 = rec.unk2C + D_800E1BD0[rec.unk36];
+                D_800E1D58[slot]->unkC[prim].unk8 = rec.unk2E + D_800E1BD0[rec.unk36];
+                D_800E1D58[slot]->unkC[prim].unkA = rec.unk30 + D_800E1BD0[rec.unk36];
+                D_800E1D58[slot]->unkC[prim].unkC = D_800DD980[arg2][rec.unk36];
+                D_800E1D58[slot]->unkC[prim].unkE = D_800E1BD8[arg2][rec.unk36];
+                D_800E1D58[slot]->unkC[prim].unk10.r = FUNC_800C02D8_GREY;
+                D_800E1D58[slot]->unkC[prim].unk10.g = FUNC_800C02D8_GREY;
+                D_800E1D58[slot]->unkC[prim].unk10.b = FUNC_800C02D8_GREY;
+                D_800E1D58[slot]->unkC[prim].unk10.cd = rec.unk1D;
+                triCount++;
+                D_800E1D58[slot]->unkC[prim].unk14 = rec.unk8;
+                break;
+            case FUNC_800C02D8_RECORD_QUAD:
+                prim = quadCount;
+                D_800E1D58[slot]->unk10[prim].unk0 = rec.unkC;
+                D_800E1D58[slot]->unk10[prim].unk2 = rec.unkE;
+                D_800E1D58[slot]->unk10[prim].unk4 = rec.unk10;
+                D_800E1D58[slot]->unk10[prim].unk6 = rec.unk12;
+                D_800E1D58[slot]->unk10[prim].unk8 = rec.unk2C + D_800E1BD0[rec.unk36];
+                D_800E1D58[slot]->unk10[prim].unkA = rec.unk2E + D_800E1BD0[rec.unk36];
+                D_800E1D58[slot]->unk10[prim].unkC = rec.unk30 + D_800E1BD0[rec.unk36];
+                D_800E1D58[slot]->unk10[prim].unkE = rec.unk32 + D_800E1BD0[rec.unk36];
+                D_800E1D58[slot]->unk10[prim].unk10 = D_800DD980[arg2][rec.unk36];
+                D_800E1D58[slot]->unk10[prim].unk12 = D_800E1BD8[arg2][rec.unk36];
+                D_800E1D58[slot]->unk10[prim].unk14.r = FUNC_800C02D8_GREY;
+                D_800E1D58[slot]->unk10[prim].unk14.g = FUNC_800C02D8_GREY;
+                D_800E1D58[slot]->unk10[prim].unk14.b = FUNC_800C02D8_GREY;
+                D_800E1D58[slot]->unk10[prim].unk14.cd = rec.unk1D;
+                quadCount++;
+                D_800E1D58[slot]->unk10[prim].unk18 = rec.unk8;
+            }
         }
     }
-    return (u8 *)end;
+    /**
+     * ret is unset when arg1 is neither mode, as in the original (docs/port-requests.md R14). Its
+     * only caller, func_800C0CA4, passes FUNC_800C02D8_MODE_MODEL, which calls it again only with
+     * FUNC_800C02D8_MODE_WEIGHTS.
+     */
+    return ret;
 }
-#else
-INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object11", func_800C02D8);
-#endif
 u8 *func_800C0CA4(s32 arg0, func_800C0CA4_arg1 *arg1, u8 *arg2) {
     D_800E1D58_Struct *obj;
 
```

</details>
