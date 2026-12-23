/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The GTE macros of port/include/port_gte.h, on PSY-Z's software GTE. Each function does what the
 * macro's COP2 code does on the PS1 (include/psxsdk/libgte.h and inline_c.h), one register move or
 * command at a time, through PSY-Z's register interface: lwc2 and mtc2 are D_W, swc2 and mfc2 D_R,
 * ctc2 C_W, cfc2 C_R, and a command word goes to Psyz_GteCommand.
 *
 * The game passes its pointers as 32-bit words (port_gte.h): both targets are 32-bit.
 */
#include <stdint.h>

#include <psyz/gte.h>

#define D_R(r) Psyz_GteDataRead(r)
#define D_W(r, v) Psyz_GteDataWrite(r, v)
#define C_R(r) Psyz_GteCtrlRead(r)
#define C_W(r, v) Psyz_GteCtrlWrite(r, v)
#define CMD(word) Psyz_GteCommand((word) & 0x1FFFFFF)

#define W(p, off) (*(uint32_t *)((uintptr_t)(p) + (off)))
#define H(p, off) (*(uint16_t *)((uintptr_t)(p) + (off)))
#define SH(p, off) (*(int16_t *)((uintptr_t)(p) + (off)))

/* The command words of include/psxsdk/libgte.h and inline_c.h. */
#define OP_RTPS 0x4A180001u
#define OP_NCLIP 0x4B400006u
#define OP_OP0 0x4B70000Cu
#define OP_OP12 0x4B78000Cu
#define OP_DPCS 0x4A780010u
#define OP_INTPL 0x4A980011u
#define OP_MVMVA 0x4A400012u
#define OP_SQR 0x4AA00428u
#define OP_DPCT 0x4AF8002Au
#define OP_AVSZ3 0x4B58002Du
#define OP_AVSZ4 0x4B68002Eu
#define OP_RTPT 0x4A280030u
#define OP_GPF1 0x4B98003Du
#define OP_GPL1 0x4BA8003Eu
#define OP_NCCT 0x4B18043Fu

/* Five words of a MATRIX's 3x3 into five control registers from `first` on. */
static void load_matrix(u32 m, unsigned first) {
    unsigned i;
    for (i = 0; i < 5; i++) {
        C_W(first + i, W(m, 4 * i));
    }
}

void port_gte_avsz3(void) { CMD(OP_AVSZ3); }
void port_gte_avsz4(void) { CMD(OP_AVSZ4); }
void port_gte_dpcs(void) { CMD(OP_DPCS); }
void port_gte_dpct(void) { CMD(OP_DPCT); }
void port_gte_gpf1(void) { CMD(OP_GPF1); }
void port_gte_gpl1(void) { CMD(OP_GPL1); }
void port_gte_intpl(void) { CMD(OP_INTPL); }
void port_gte_nclip(void) { CMD(OP_NCLIP); }
void port_gte_ncct(void) { CMD(OP_NCCT); }
void port_gte_op0(void) { CMD(OP_OP0); }
void port_gte_op12(void) { CMD(OP_OP12); }
void port_gte_rtps(void) { CMD(OP_RTPS); }
void port_gte_rtpt(void) { CMD(OP_RTPT); }
void port_gte_SQR(u32 sf) { CMD(OP_SQR | sf << 19); }

void port_gte_mvmva(u32 sf, u32 mx, u32 v, u32 cv, u32 lm) {
    CMD(OP_MVMVA | sf << 19 | mx << 17 | v << 15 | cv << 13 | lm << 10);
}
void port_gte_rt(void) { port_gte_mvmva(1, 0, 0, 0, 0); }
void port_gte_rtir(void) { port_gte_mvmva(1, 0, 3, 3, 0); }

void port_gte_SetRotMatrix(u32 m) { load_matrix(m, 0); }
void port_gte_SetLightMatrix(u32 m) { load_matrix(m, 8); }
void port_gte_SetColorMatrix(u32 m) { load_matrix(m, 16); }

void port_gte_SetTransMatrix(u32 m) {
    C_W(5, W(m, 20));
    C_W(6, W(m, 24));
    C_W(7, W(m, 28));
}

void port_gte_SetTransVector(u32 v) {
    C_W(5, W(v, 0));
    C_W(6, W(v, 4));
    C_W(7, W(v, 8));
}

void port_gte_ReadRotMatrix(u32 m) {
    unsigned i;
    for (i = 0; i < 8; i++) {
        W(m, 4 * i) = C_R(i);
    }
}

void port_gte_sttr(u32 v) {
    W(v, 0) = C_R(5);
    W(v, 4) = C_R(6);
    W(v, 8) = C_R(7);
}

void port_gte_ldtr(u32 x, u32 y, u32 z) {
    C_W(5, x);
    C_W(6, y);
    C_W(7, z);
}

void port_gte_ldbkdir(u32 r, u32 g, u32 b) {
    C_W(13, r);
    C_W(14, g);
    C_W(15, b);
}

/* IR1 alone, as a word. */
void port_gte_func_801A00DC(u32 out) { W(out, 0) = (u32)(int32_t)(int16_t)D_R(9); }

/* V0 from three halfwords, which may not be word aligned. */
void port_gte_func_801A2144_ld(u32 v) {
    D_W(0, (u32)H(v, 0) | (u32)H(v, 2) << 16);
    D_W(1, H(v, 4));
}

/* IR1 to IR3 to an SVECTOR whose pad is cleared. */
void port_gte_func_801A2144_st(u32 out) {
    H(out, 0) = (uint16_t)D_R(9);
    H(out, 2) = (uint16_t)D_R(10);
    W(out, 4) = D_R(11) & 0xFFFF;
}

/* L11 to L13 of the light matrix from an SVECTOR, and L21 and RBK from its pad. */
void port_gte_func_801A0774(u32 v) {
    C_W(8, W(v, 0));
    C_W(9, W(v, 4));
    C_W(13, (u32)(int32_t)SH(v, 6));
}

void port_gte_ldfc(u32 v) {
    C_W(21, W(v, 0));
    C_W(22, W(v, 4));
    C_W(23, W(v, 8));
}

void port_gte_ldfcb(u32 r, u32 g, u32 b) {
    C_W(21, r << 4);
    C_W(22, g << 4);
    C_W(23, b << 4);
}

void port_gte_SetFarColor(u32 r, u32 g, u32 b) { port_gte_ldfcb(r, g, b); }

void port_gte_ldfcdir(u32 r, u32 g, u32 b) {
    C_W(21, r);
    C_W(22, g);
    C_W(23, b);
}

void port_gte_ldv0(u32 v) {
    D_W(0, W(v, 0));
    D_W(1, W(v, 4));
}

void port_gte_ldVXY0(u32 xy) {
    D_W(0, xy);
}

void port_gte_ldv3(u32 v0, u32 v1, u32 v2) {
    D_W(0, W(v0, 0));
    D_W(1, W(v0, 4));
    D_W(2, W(v1, 0));
    D_W(3, W(v1, 4));
    D_W(4, W(v2, 0));
    D_W(5, W(v2, 4));
}

void port_gte_ldv3c(u32 v) { port_gte_ldv3(v, v + 8, v + 16); }

void port_gte_ldlv0(u32 v) {
    D_W(0, (u32)H(v, 0) | (u32)H(v, 4) << 16);
    D_W(1, W(v, 8));
}

void port_gte_ldsv(u32 v) {
    D_W(9, H(v, 0));
    D_W(10, H(v, 2));
    D_W(11, H(v, 4));
}

void port_gte_ldclmv(u32 m) {
    D_W(9, H(m, 0));
    D_W(10, H(m, 6));
    D_W(11, H(m, 12));
}

void port_gte_stclmv(u32 m) {
    H(m, 0) = (uint16_t)D_R(9);
    H(m, 6) = (uint16_t)D_R(10);
    H(m, 12) = (uint16_t)D_R(11);
}

void port_gte_MulMatrix0(u32 m1, u32 m2, u32 out) {
    u32 i;
    port_gte_SetRotMatrix(m1);
    for (i = 0; i < 3; i++) {
        port_gte_ldclmv(m2 + 2 * i);
        port_gte_rtir();
        port_gte_stclmv(out + 2 * i);
    }
}

void port_gte_ldlvl(u32 v) {
    D_W(9, W(v, 0));
    D_W(10, W(v, 4));
    D_W(11, W(v, 8));
}

void port_gte_ldopv1(u32 v) {
    C_W(0, W(v, 0));
    C_W(2, W(v, 4));
    C_W(4, W(v, 8));
}

void port_gte_ldopv2(u32 v) { port_gte_ldlvl(v); }

void port_gte_ldopv1SV(u32 v) {
    C_W(0, (u32)(int32_t)SH(v, 0));
    C_W(2, (u32)(int32_t)SH(v, 2));
    C_W(4, (u32)(int32_t)SH(v, 4));
}

void port_gte_ldopv2SV(u32 v) {
    D_W(9, (u32)(int32_t)SH(v, 0));
    D_W(10, (u32)(int32_t)SH(v, 2));
    D_W(11, (u32)(int32_t)SH(v, 4));
}

void port_gte_lddp(u32 p) { D_W(8, p); }
void port_gte_ldrgb(u32 c) { D_W(6, W(c, 0)); }

void port_gte_ldrgb3(u32 c0, u32 c1, u32 c2) {
    D_W(20, W(c0, 0));
    D_W(21, W(c1, 0));
    D_W(22, W(c2, 0));
    D_W(6, W(c2, 0));
}

void port_gte_ldsxy3(u32 sxy0, u32 sxy1, u32 sxy2) {
    D_W(12, sxy0);
    D_W(14, sxy2);
    D_W(13, sxy1);
}

void port_gte_ldsz3(u32 sz1, u32 sz2, u32 sz3) {
    D_W(17, sz1);
    D_W(18, sz2);
    D_W(19, sz3);
}

void port_gte_ldsz4(u32 sz0, u32 sz1, u32 sz2, u32 sz3) {
    D_W(16, sz0);
    port_gte_ldsz3(sz1, sz2, sz3);
}

void port_gte_stflg(u32 out) { W(out, 0) = C_R(31); }
void port_gte_stlvnl(u32 out) {
    W(out, 0) = D_R(25);
    W(out, 4) = D_R(26);
    W(out, 8) = D_R(27);
}
void port_gte_stopz(u32 out) { W(out, 0) = D_R(24); }
void port_gte_stotz(u32 out) { W(out, 0) = D_R(7); }
void port_gte_strgb(u32 out) { W(out, 0) = D_R(22); }

void port_gte_strgb3(u32 c0, u32 c1, u32 c2) {
    W(c0, 0) = D_R(20);
    W(c1, 0) = D_R(21);
    W(c2, 0) = D_R(22);
}

void port_gte_strgb3_gt3(u32 poly) { port_gte_strgb3(poly + 4, poly + 16, poly + 28); }

void port_gte_stsv(u32 v) {
    H(v, 0) = (uint16_t)D_R(9);
    H(v, 2) = (uint16_t)D_R(10);
    H(v, 4) = (uint16_t)D_R(11);
}

void port_gte_stsxy(u32 out) { W(out, 0) = D_R(14); }

void port_gte_stsxy3(u32 p0, u32 p1, u32 p2) {
    W(p0, 0) = D_R(12);
    W(p1, 0) = D_R(13);
    W(p2, 0) = D_R(14);
}

void port_gte_stsxy3c(u32 out) { port_gte_stsxy3(out, out + 4, out + 8); }
void port_gte_stsxy3_ft3(u32 poly) { port_gte_stsxy3(poly + 8, poly + 16, poly + 24); }
void port_gte_stsxy3_gt3(u32 poly) { port_gte_stsxy3(poly + 8, poly + 20, poly + 32); }

void port_gte_stsz(u32 out) { W(out, 0) = D_R(19); }

void port_gte_stsz3(u32 p1, u32 p2, u32 p3) {
    W(p1, 0) = D_R(17);
    W(p2, 0) = D_R(18);
    W(p3, 0) = D_R(19);
}

void port_gte_stsz3c(u32 out) { port_gte_stsz3(out, out + 4, out + 8); }

/* SZ3 shifted right by 2, as the macro's sra does (SZ3 is 16 bits, so the shift is the same). */
void port_gte_stszotz(u32 out) { W(out, 0) = (u32)((int32_t)D_R(19) >> 2); }

/* src/field/fe_object1.c's gte_nclip: NCLIP of three screen points, and MAC0. */
int32_t port_gte_nclip_xy(u32 sxy0, u32 sxy1, u32 sxy2) {
    port_gte_ldsxy3(sxy0, sxy1, sxy2);
    port_gte_nclip();
    return (int32_t)D_R(24);
}

/* src/menu/menumain/menumain2b.c's gte_ldrgbc and gte_getrgb2: RGBC from a value, and RGB2. */
void port_gte_ldrgbc(u32 rgb) {
    D_W(6, rgb);
}

u32 port_gte_getrgb2(void) {
    return D_R(22);
}
