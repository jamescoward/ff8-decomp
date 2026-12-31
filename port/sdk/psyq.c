/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * Psy-Q SDK functions the game calls that PSY-Z doesn't have (port/README.md lists them). Each
 * does what FF8's own copy of the SDK does (its asm under asm/nonmatchings/psxsdk/), on PSY-Z:
 * the GTE helpers go through PSY-Z's GTE registers one move at a time, as the asm does, so their
 * results, and what they leave in the GTE, are the PS1's. What can't be done yet stops the program
 * with its name, as a function with no C does (port_missing_call).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>

#include <psyz/gpu.h>
#include <psyz/gte.h>
#include <psyz/spu.h>
#include <psyz/arena.h>
#include <kernel.h>
#include <libapi.h>
#include <libgpu.h>
#include <libpress.h>
#include <libspu.h>

#include "runtime.h"

#define D_R(r) Psyz_GteDataRead(r)
#define D_W(r, v) Psyz_GteDataWrite(r, v)
#define C_W(r, v) Psyz_GteCtrlWrite(r, v)
#define MVMVA(sf, mx, v, cv, lm) \
    Psyz_GteCommand((0x4A400012u | (sf) << 19 | (mx) << 17 | (v) << 15 | (cv) << 13 | (lm) << 10) & 0x1FFFFFF)
#define GPF(sf) Psyz_GteCommand((0x4B90003Du | (sf) << 19) & 0x1FFFFFF)
#define RTPS() Psyz_GteCommand(0x4A180001u & 0x1FFFFFF)
#define NCDS() Psyz_GteCommand(0x4AE80413u & 0x1FFFFFF)
#define GPL(sf) Psyz_GteCommand((0x4BA0003Eu | (sf) << 19) & 0x1FFFFFF)
#define OP(sf) Psyz_GteCommand((0x4B70000Cu | (sf) << 19) & 0x1FFFFFF)

#define PACK(lo, hi) ((u32)(uint16_t)(lo) | (u32)(uint16_t)(hi) << 16)

/* Not done yet: stops the program with the name, or with --continue-missing logs it and returns 0. */
#define NOT_YET(name) port_missing_call(name " (port/sdk/psyq.c: not in PSY-Z yet)")

/* --- libgte ------------------------------------------------------------------------------------- */

static void load_rot(const MATRIX *m) {
    C_W(0, PACK(m->m[0][0], m->m[0][1]));
    C_W(1, PACK(m->m[0][2], m->m[1][0]));
    C_W(2, PACK(m->m[1][1], m->m[1][2]));
    C_W(3, PACK(m->m[2][0], m->m[2][1]));
    C_W(4, (u32)(int32_t)m->m[2][2]);
}

/* VectorNormal as FF8 calls it (port/config/patches.txt): the asm leaves the squared length in $v0,
 * which the game uses, and PSY-Z's returns nothing. The normalised vector fits in shorts. */
long port_VectorNormal(VECTOR *v0, VECTOR *v1) {
    SVECTOR n;
    long squared = VectorNormalS(v0, &n);
    v1->vx = n.vx;
    v1->vy = n.vy;
    v1->vz = n.vz;
    return squared;
}

/* SquareRoot0 with the PS1's result for a negative number, such as a squared distance that overflowed
 * (port/config/patches.txt). The asm doesn't look at the sign, and reads libgte's square root table in front
 * of its start, where main has the end of the sine table. */
#define SQRT_TABLE 0x5760C /* in main RAM */

long port_SquareRoot0(long a) {
    if (a >= 0) {
        return SquareRoot0(a);
    }
    D_W(30, (u32)a);
    int zeros = (int)D_R(31), even = zeros & ~1;
    if (zeros == 32) {
        return 0;
    }
    int32_t at = even >= 24 ? (int32_t)((u32)a << (even - 24)) : (int32_t)a >> (24 - even);
    const int16_t *table = (const int16_t *)(psx_ram + SQRT_TABLE);
    return (long)(((u32)(int32_t)table[at - 64] << ((31 - even) >> 1)) >> 12);
}

/* ScaleMatrix and CompMatrix, with the two bytes after m the asm writes (port/config/patches.txt). */
MATRIX *port_ScaleMatrix(MATRIX *m, VECTOR *v) {
    ScaleMatrix(m, v);
    *(int32_t *)&m->m[2][2] = m->m[2][2];
    return m;
}

MATRIX *port_CompMatrix(MATRIX *m0, MATRIX *m1, MATRIX *m2) {
    CompMatrix(m0, m1, m2);
    *(int32_t *)&m2->m[2][2] = m2->m[2][2];
    return m2;
}

SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v, SVECTOR *r) {
    load_rot(m);
    D_W(0, PACK(v->vx, v->vy));
    D_W(1, (u32)(int32_t)v->vz);
    MVMVA(1, 0, 0, 3, 0);
    r->vx = (short)D_R(9);
    r->vy = (short)D_R(10);
    r->vz = (short)D_R(11);
    return r;
}

/* RotTrans with a short vector as the result. The asm stores z as a word, so pad gets its sign. */
void RotTransSV(SVECTOR *v0, SVECTOR *v1, int *flag) {
    D_W(0, PACK(v0->vx, v0->vy));
    D_W(1, PACK(v0->vz, v0->pad));
    MVMVA(1, 0, 0, 0, 0);
    *(u32 *)&v1->vz = D_R(11);
    v1->vx = (short)D_R(9);
    v1->vy = (short)D_R(10);
    *flag = (int)Psyz_GteCtrlRead(31);
}

/* A point on the screen, and the colour of its light by its normal and its depth. Returns the depth for the ordering table. */
long RotColorDpq(SVECTOR *v0, SVECTOR *v1, CVECTOR *v2, int *sxy, CVECTOR *v3, int *flag) {
    D_W(0, PACK(v0->vx, v0->vy));
    D_W(1, PACK(v0->vz, v0->pad));
    RTPS();
    *sxy = (int)D_R(14);
    *flag = (int)Psyz_GteCtrlRead(31);
    D_W(0, PACK(v1->vx, v1->vy));
    D_W(1, PACK(v1->vz, v1->pad));
    D_W(6, *(u32 *)v2);
    NCDS();
    *(u32 *)v3 = D_R(22);
    return (int)D_R(19) >> 2;
}

/* A word of a long vector split as the asm splits it: 15 low bits and the rest, signs kept. */
static void split15(int32_t t, int32_t *hi, int32_t *lo) {
    if (t < 0) {
        *hi = -((-t) >> 15);
        *lo = -((-t) & 0x7FFF);
    } else {
        *hi = t >> 15;
        *lo = t & 0x7FFF;
    }
}

VECTOR *ApplyTransposeMatrixLV(MATRIX *m, VECTOR *v, VECTOR *r) {
    int32_t hi[3], lo[3], big[3];
    int i;
    C_W(0, PACK(m->m[0][0], m->m[1][0]));
    C_W(1, PACK(m->m[2][0], m->m[0][1]));
    C_W(2, PACK(m->m[1][1], m->m[2][1]));
    C_W(3, PACK(m->m[0][2], m->m[1][2]));
    C_W(4, (u32)(int32_t)m->m[2][2]);
    split15(v->vx, &hi[0], &lo[0]);
    split15(v->vy, &hi[1], &lo[1]);
    split15(v->vz, &hi[2], &lo[2]);
    D_W(0, PACK(hi[0], hi[1]));
    D_W(1, (u32)hi[2]);
    MVMVA(0, 0, 0, 3, 0);
    for (i = 0; i < 3; i++) {
        big[i] = (int32_t)D_R(25 + i) * 8;
    }
    D_W(0, PACK(lo[0], lo[1]));
    D_W(1, (u32)lo[2]);
    MVMVA(1, 0, 0, 3, 0);
    r->vx = (int32_t)D_R(25) + big[0];
    r->vy = (int32_t)D_R(26) + big[1];
    r->vz = (int32_t)D_R(27) + big[2];
    return r;
}

void LoadAverageCol(unsigned char *v0, unsigned char *v1, long p0, long p1, unsigned char *v2) {
    int i;
    D_W(8, (u32)p0);
    for (i = 0; i < 3; i++) {
        D_W(9 + i, v0[i]);
    }
    GPF(0);
    D_W(8, (u32)p1);
    for (i = 0; i < 3; i++) {
        D_W(9 + i, v1[i]);
    }
    GPL(0);
    for (i = 0; i < 3; i++) {
        v2[i] = (unsigned char)((int32_t)D_R(25 + i) >> 12);
    }
}

void LoadAverageShort12(SVECTOR *v0, SVECTOR *v1, long p0, long p1, SVECTOR *v2) {
    D_W(8, (u32)p0);
    D_W(9, (uint16_t)v0->vx);
    D_W(10, (u32)(int32_t)v0->vy);
    D_W(11, (uint16_t)v0->vz);
    GPF(1);
    D_W(8, (u32)p1);
    D_W(9, (uint16_t)v1->vx);
    D_W(10, (u32)(int32_t)v1->vy);
    D_W(11, (uint16_t)v1->vz);
    GPL(1);
    v2->vx = (short)D_R(9);
    v2->vy = (short)D_R(10);
    v2->vz = (short)D_R(11);
    v2->pad = (short)(D_R(11) >> 16);
}

MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2) {
    short out[3][3];
    int i, j;
    load_rot(m0);
    for (j = 0; j < 3; j++) {
        D_W(0, PACK(m1->m[0][j], m1->m[1][j]));
        D_W(1, (u32)(int32_t)m1->m[2][j]);
        MVMVA(1, 0, 0, 3, 0);
        for (i = 0; i < 3; i++) {
            out[i][j] = (short)D_R(9 + i);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m2->m[i][j] = out[i][j];
        }
    }
    return m2;
}

/* The GTE's rotation matrix times m0, which becomes its new rotation matrix. */
MATRIX *SetMulRotMatrix(MATRIX *m0) {
    MATRIX out;
    int i, j;
    for (j = 0; j < 3; j++) {
        D_W(0, PACK(m0->m[0][j], m0->m[1][j]));
        D_W(1, (u32)(int32_t)m0->m[2][j]);
        MVMVA(1, 0, 0, 3, 0);
        for (i = 0; i < 3; i++) {
            out.m[i][j] = (short)D_R(9 + i);
        }
    }
    load_rot(&out);
    return m0;
}

/* m1 = m0 * m1, a column at a time like MulMatrix0. The asm stores the last column's IR3 as a
 * whole word, so the pad after m[2][2] gets its sign extension. */
MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1) {
    short pad;

    MulMatrix0(m0, m1, m1);
    pad = (short)(D_R(11) >> 16);
    memcpy((char *)m1->m + sizeof(m1->m), &pad, sizeof(pad));
    return m1;
}

/* n's rows are m's first two made orthonormal: the second row, normalised, stays the second, their cross
 * product is the third, and the cross product of the second and that the first. m's third row isn't read.
 * The asm normalises with VectorNormalSS's own routine. */
MATRIX *MatrixNormal(MATRIX *m, MATRIX *n) {
    SVECTOR rows[3];
    u32 kept[3];
    int i;
    for (i = 0; i < 3; i++) {
        kept[i] = Psyz_GteCtrlRead(i * 2);
        C_W(i * 2, (u32)(int32_t)m->m[0][i]);
    }
    for (i = 0; i < 3; i++) {
        D_W(9 + i, (u32)(int32_t)m->m[1][i]);
    }
    OP(1);
    rows[2].vx = (short)D_R(25);
    rows[2].vy = (short)D_R(26);
    rows[2].vz = (short)D_R(27);
    for (i = 0; i < 3; i++) {
        C_W(i * 2, (u32)(int32_t)m->m[1][i]);
    }
    OP(1);
    rows[0].vx = (short)D_R(25);
    rows[0].vy = (short)D_R(26);
    rows[0].vz = (short)D_R(27);
    rows[1].vx = m->m[1][0];
    rows[1].vy = m->m[1][1];
    rows[1].vz = m->m[1][2];
    for (i = 0; i < 3; i++) {
        C_W(i * 2, kept[i]);
    }
    for (i = 0; i < 3; i++) {
        VectorNormalSS(&rows[i], &rows[i]);
        n->m[i][0] = rows[i].vx;
        n->m[i][1] = rows[i].vy;
        n->m[i][2] = rows[i].vz;
    }
    return n;
}

/* The same rotation as RotMatrix, which the asm computes with the GTE's GPF; PSY-Z's RotMatrix
 * gives it in C. Whether the two round alike is for task C8's RAM comparison to show. */
MATRIX *RotMatrix_gte(SVECTOR *r, MATRIX *m) { return RotMatrix(r, m); }

/* Row i scaled by v[i], each product shifted down 12, as the asm's multu and sra do. */
MATRIX *ScaleMatrixL(MATRIX *m, VECTOR *v) {
    int32_t s[3];
    int i, j;
    s[0] = v->vx;
    s[1] = v->vy;
    s[2] = v->vz;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m->m[i][j] = (short)((int32_t)((u32)(int32_t)m->m[i][j] * (u32)s[i]) >> 12);
        }
    }
    return m;
}

/* The fog's depth cue from where it is full, as the asm's SetDQA and SetDQB (ctc2 to registers 27
 * and 28) set it: DQA = -64 * a / h, and DQB = 1.25 in 8.24 fixed point. */
void SetFogFar(long a, long h) {
    C_W(27, (u32)(int32_t)(-a * 64 / h));
    C_W(28, 0x1400000);
}

/* --- libgpu ------------------------------------------------------------------------------------- */

/* port_mem.h */
void *port_list_memory(void **kept, unsigned int size) {
    if (!*kept) {
        *kept = Psyz_ArenaAlloc(size);
    }
    return *kept;
}

/* port_mem.h */
void port_layer_draw(void *list) {
    DrawOTag(list);
    plat_layer_drew(list);
}

void SetDrawStp(DR_STP *p, int pbw) {
    setlen(p, 2);
    p->code[0] = pbw ? 0xE6000001 : 0xE6000000;
    p->code[1] = 0;
}

/* PSY-Z draws an ordering table as soon as DrawOTag is called, so there is never a drawing to
 * break into: the GPU is always idle, and continuing draws what is left. */
u_long *BreakDraw(void) { return NULL; }
int IsIdleGPU(int max_count) { return 0; }

void ContinueDraw(u_long *insaddr, u_long *contaddr) {
    DrawOTag((OT_TYPE *)insaddr);
    if (contaddr) {
        DrawOTag((OT_TYPE *)contaddr);
    }
}

/* The PS1's GPU ignores commands 0x04 to 0x1E, and the world map depends on it: func_800BF2E8 links its
 * triangles with a length of 10 words where a POLY_GT3 has 9, so the GPU also gets the word after each
 * one, the tag of the next, as a command. PSY-Z logs every command it doesn't know. */
static int ignore_command(const u_long *words, int available, void *userdata) { return 1; }

void port_gpu_start(void) {
    unsigned int command;

    for (command = 0x04; command <= 0x1E; command++) {
        Psyz_GpuRegisterCommandHandler(command, ignore_command, NULL);
    }
}

/* FF8's SDK has the function forms of the primitive macros; these are its four unnamed ones. */
void func_8004D664(POLY_FT3 *p) { SetPolyFT3(p); }
void func_8004D684(POLY_G3 *p) { SetPolyG3(p); }
void func_8004D6A4(POLY_FT4 *p) { SetPolyFT4(p); }
void func_8004D6C4(POLY_G4 *p) { SetPolyG4(p); }

/* These save the GPU's draw mode, texture window, drawing area and drawing offset as packets that
 * set them again. The asm asks the GPU for them, in the middle of an ordering table that BreakDraw
 * stopped, to put them back before drawing the rest. PSY-Z has always drawn it all by then, so
 * nothing depends on them, and they come from the drawing environment that was put last. */
static DRAWENV *last_draw_env(void) {
    static DRAWENV env;
    return GetDrawEnv(&env);
}

void func_8004D3E4(DR_MODE *p) {
    DRAWENV *env = last_draw_env();
    SetDrawMode(p, env->dfe, env->dtd, env->tpage, &env->tw);
}

void func_8004D440(DR_TWIN *p) { SetTexWindow(p, &last_draw_env()->tw); }
void func_8004D474(DR_AREA *p) { SetDrawArea(p, &last_draw_env()->clip); }
void func_8004D4BC(DR_OFFSET *p) { SetDrawOffset(p, (u_short *)last_draw_env()->ofs); }

/* --- libspu ------------------------------------------------------------------------------------- */

void SpuGetReverbModeType(long *type) {
    SpuReverbAttr attr;
    SpuGetReverbModeParam(&attr);
    *type = attr.mode;
}

void SpuSetReverbModeType(long type) {
    SpuReverbAttr attr;
    attr.mask = SPU_REV_MODE;
    attr.mode = type;
    SpuSetReverbModeParam(&attr);
}

void SpuSetReverbModeDepth(short depthL, short depthR) {
    SpuReverbAttr attr;
    attr.mask = SPU_REV_DEPTHL | SPU_REV_DEPTHR;
    attr.depth.left = depthL;
    attr.depth.right = depthR;
    SpuSetReverbModeParam(&attr);
}

/* A voice's current envelope level: its register 0xC (ADSR volume), read as the asm reads it. */
void SpuGetVoiceEnvelope(int voiceNum, short *envx) {
    *envx = (short)Psyz_SpuRead((unsigned int)voiceNum * 16 + 12);
}

/* --- libetc's controller library (libpad) ------------------------------------------------------- */

/* The direct buffers are 34 bytes each, and PSY-Z fills them at every VSync as the BIOS does. */
void PadInitDirect(unsigned char *pad1, unsigned char *pad2) { InitPAD((char *)pad1, 34, (char *)pad2, 34); }
void PadStopCom(void) {}
int PadChkVsync(void) { return 1; }
unsigned PadEnableCom(unsigned mode) { return mode; }
/* No actuators: a standard controller. */
int PadInfoAct(int port, int actno, int term) { return 0; }
int PadSetMainMode(int port, int offs, int lock) { return 0; }

/* --- crt0 ---------------------------------------------------------------------------------------- */

/* src/psxsdk/crt0.c's, which the port doesn't build with the rest of src/psxsdk/: empty there too
 * (docs/port-requests.md R4). */
void preInitStub(void) {}

/* --- libapi and the BIOS ------------------------------------------------------------------------ */

/* Outside an interrupt handler the PS1 runs with IEc set and IEp clear (the game tests IEp). */
unsigned long GetSr(void) { return 0x40000401; }
void SetMem(unsigned long n) {}
/* PSY-Z names them PS1_EnterCriticalSection and PS1_ExitCriticalSection (kernel.h). */
#undef EnterCriticalSection
#undef ExitCriticalSection
void EnterCriticalSection(void) { PS1_EnterCriticalSection(); }
void ExitCriticalSection(void) { PS1_ExitCriticalSection(); }

/* BIOS B(3Fh), puts. */
void func_80047C3C(const char *msg) { puts(msg); }

/* Threads: each is a host context with a host stack, since native frames don't fit the PS1 stack
 * the game gives. The handles are the BIOS's: 0xFF000000 is the main thread, then one per slot. */
#define TH_MAX 8
#define TH_STACK (256 * 1024)
static ucontext_t th_ctx[TH_MAX + 1];
static void *th_stack[TH_MAX + 1];
static int th_open[TH_MAX + 1] = {1};
static int th_cur;

unsigned long OpenTh(unsigned long (*func)(), unsigned long sp, unsigned long gp) {
    int i;
    for (i = 1; i <= TH_MAX; i++) {
        if (!th_open[i]) {
            break;
        }
    }
    if (i > TH_MAX) {
        return 0xFFFFFFFF;
    }
    if (!th_stack[i] && !(th_stack[i] = malloc(TH_STACK))) {
        port_fatal("OpenTh: no memory for a thread's stack");
    }
    getcontext(&th_ctx[i]);
    th_ctx[i].uc_stack.ss_sp = th_stack[i];
    th_ctx[i].uc_stack.ss_size = TH_STACK;
    th_ctx[i].uc_link = NULL;
    makecontext(&th_ctx[i], (void (*)(void))func, 0);
    th_open[i] = 1;
    return 0xFF000000 | i;
}

long ChangeTh(unsigned long thread) {
    int to = (int)(thread & 0xFFFFFF), from = th_cur;
    if (to > TH_MAX || !th_open[to]) {
        return 0;
    }
    if (to != from) {
        th_cur = to;
        swapcontext(&th_ctx[from], &th_ctx[to]);
    }
    return 1;
}

long CloseTh(unsigned long thread) {
    int i = (int)(thread & 0xFFFFFF);
    if (i > 0 && i <= TH_MAX) {
        th_open[i] = 0;
    }
    return 1;
}

/* --- the memory card ---------------------------------------------------------------------------- */

void InitCARD2(long val);
void StartCARD2(void);
long StopCARD2(void);
long ReadInitPadFlag(void);

/* libcard's InitCARD and StartCARD, which FF8's copy of the SDK has under placeholder names, and
 * StopCARD. The kernel patches InitCARD and StopCARD apply have no host counterpart. */
void func_8004D8C4(long val) {
    ChangeClearPAD(0);
    PS1_EnterCriticalSection();
    if (!ReadInitPadFlag()) {
        val = 0;
    }
    InitCARD2(val);
    PS1_ExitCriticalSection();
}

void func_8004D930(void) {
    PS1_EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);
    PS1_ExitCriticalSection();
}

long StopCARD(void) { return StopCARD2(); }

long _card_format(long chan) { return NOT_YET("_card_format"); }

/* The PocketStation library (libmcx, src/psxsdk/libmcx.c): McxStartCom starts its vblank driver
 * and McxStopCom stops it. The host has no PocketStation, so the driver has nothing to start or
 * stop. The rest isn't done yet. */
void McxStartCom(void) {}
void McxStopCom(void) {}
/* Registers a PocketStation command, unless the second argument isn't one (1 to 15): then it only
 * keeps the argument and returns 0, which is all the save menu asks of it (McxExecFlag(0, 0, 0)). */
long McxExecFlag(long port, long cmd, long arg) {
    if ((unsigned long)(cmd - 1) >= 15) {
        return 0;
    }
    return NOT_YET("McxExecFlag");
}

/* The host has no PocketStation, but its memory cards are always there (PSY-Z keeps them as
 * directories): a PocketStation command sent to a plain card fails to communicate (McxErrInvalid),
 * which is how the save menu tells a memory card from a PocketStation. McxCardType registers the
 * command the title menu sends to each port; McxSync then finishes it at once. */
#define MCX_SYNC_NONE (-1)
#define MCX_SYNC_FIN 1
#define MCX_ERR_INVALID 2

static int mcx_pending;

long McxCardType(long port) {
    (void)port;
    mcx_pending = 1;
    return 1;
}

long McxSync(long mode, long *cmds, long *result) {
    (void)mode;
    (void)cmds;
    if (!mcx_pending) {
        return MCX_SYNC_NONE;
    }
    mcx_pending = 0;
    *result = MCX_ERR_INVALID;
    return MCX_SYNC_FIN;
}
long McxShowTrans(long a0, long a1, long a2) { return NOT_YET("McxShowTrans"); }
long McxHideTrans(long a0) { return NOT_YET("McxHideTrans"); }
