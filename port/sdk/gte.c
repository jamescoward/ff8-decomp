/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The GTE macros of port/include/port_gte.h, on PSY-Z's software GTE. Each function does what the
 * macro's COP2 code does on the PS1 (include/psxsdk/libgte.h and inline_c.h), one register move or
 * command at a time, through PSY-Z's register interface: lwc2 and mtc2 are D_W, swc2 and mfc2 D_R,
 * ctc2 C_W, cfc2 C_R, and a command word goes to Psyz_GteCommand. The macros that run thousands of
 * times a frame go to PSY-Z's own version of the macro, which moves the registers directly.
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
#define P(type, address) ((type *)(uintptr_t)(address))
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
#define OP_NCCS 0x4B08041Bu
#define OP_NCCT 0x4B18043Fu

/* Five words of a MATRIX's 3x3 into five control registers from `first` on. */
static void load_matrix(u32 m, unsigned first) {
    unsigned i;
    for (i = 0; i < 5; i++) {
        C_W(first + i, W(m, 4 * i));
    }
}

void port_gte_avsz3(void) { Psyz_GteAvsz3(); }
void port_gte_avsz4(void) { Psyz_GteAvsz4(); }
void port_gte_dpcs(void) { CMD(OP_DPCS); }
void port_gte_dpct(void) { CMD(OP_DPCT); }
void port_gte_gpf1(void) { CMD(OP_GPF1); }
void port_gte_gpl1(void) { CMD(OP_GPL1); }
void port_gte_intpl(void) { CMD(OP_INTPL); }
void port_gte_nclip(void) { Psyz_GteNclip(); }
void port_gte_nccs(void) { CMD(OP_NCCS); }
void port_gte_ncct(void) { CMD(OP_NCCT); }
void port_gte_op0(void) { CMD(OP_OP0); }
void port_gte_op12(void) { CMD(OP_OP12); }
/* While a battle is drawn, port/runtime/smooth.c hears where the points are. */
extern int port_smooth_catches;
void port_smooth_catch(int points);
void port_gte_rtps(void) {
    Psyz_GteRtps();
    if (port_smooth_catches) {
        port_smooth_catch(1);
    }
}
void port_gte_rtpt(void) {
    Psyz_GteRtpt();
    if (port_smooth_catches) {
        port_smooth_catch(3);
    }
}
long __real_RotTransPers(SVECTOR *v, int *sxy, int *p, int *flag);
long __wrap_RotTransPers(SVECTOR *v, int *sxy, int *p, int *flag);
long __wrap_RotTransPers(SVECTOR *v, int *sxy, int *p, int *flag) {
    const long z = __real_RotTransPers(v, sxy, p, flag);
    if (port_smooth_catches) {
        port_smooth_catch(1);
    }
    return z;
}
void port_gte_SQR(u32 sf) { CMD(OP_SQR | sf << 19); }

void port_gte_mvmva(u32 sf, u32 mx, u32 v, u32 cv, u32 lm) {
    CMD(OP_MVMVA | sf << 19 | mx << 17 | v << 15 | cv << 13 | lm << 10);
}
void port_gte_rt(void) { port_gte_mvmva(1, 0, 0, 0, 0); }
void port_gte_rtir(void) { port_gte_mvmva(1, 0, 3, 3, 0); }

void port_gte_SetRotMatrix(u32 m) { SetRotMatrix(P(MATRIX, m)); }
void port_gte_SetLightMatrix(u32 m) { load_matrix(m, 8); }
void port_gte_SetColorMatrix(u32 m) { load_matrix(m, 16); }

void port_gte_SetTransMatrix(u32 m) {
    SetTransMatrix(P(MATRIX, m));
}

void port_gte_SetTransVector(u32 v) {
    SetTransVector(P(VECTOR, v));
}

void port_gte_ReadRotMatrix(u32 m) {
    unsigned i;
    for (i = 0; i < 8; i++) {
        W(m, 4 * i) = C_R(i);
    }
}

void port_gte_sttr(u32 v) {
    Psyz_GteSttr(P(VECTOR, v));
}

void port_gte_ldtr(u32 x, u32 y, u32 z) {
    Psyz_GteLdTr(x, y, z);
}

void port_gte_mvlvtr(void) { port_gte_ldtr(D_R(25), D_R(26), D_R(27)); }

void port_gte_ldbkdir(u32 r, u32 g, u32 b) {
    C_W(13, r);
    C_W(14, g);
    C_W(15, b);
}

/* IR1 alone, as a word. */
void port_gte_func_801A00DC(u32 out) { W(out, 0) = (u32)(int32_t)(int16_t)D_R(9); }

/* r0 - r1 to IR1 to IR3. On the PS1 r1 stays in registers until the store. */
static uint16_t kept[3];
void port_gte_func_801A0370_ld(u32 r0, u32 r1) {
    unsigned i;
    for (i = 0; i < 3; i++) {
        kept[i] = H(r1, 2 * i);
        D_W(9 + i, (u32)H(r0, 2 * i) - kept[i]);
    }
}

/* IR1 to IR3 plus what the load kept. */
u32 port_gte_func_801A0370_st(u32 out) {
    unsigned i;
    for (i = 0; i < 3; i++) {
        H(out, 2 * i) = (uint16_t)(D_R(9 + i) + kept[i]);
    }
    return out + 8;
}

/* V0 = 0. */
void port_gte_func_801934CC(void) {
    D_W(0, 0);
    D_W(1, 0);
}

/* V0 from three halfwords, which may not be word aligned. */
void port_gte_func_801A459C(u32 v) {
    D_W(0, H(v, 0) | ((u32)H(v, 2) << 16));
    D_W(1, H(v, 4));
}

/* The x and y of V0; its z stays as it is. */
void port_gte_func_801A70DC_ld(u32 v) {
    D_W(0, W(v, 0));
}

/* IR1 and IR2 as two halfwords. */
void port_gte_func_801A70DC_st(u32 out) {
    H(out, 0) = (uint16_t)D_R(9);
    H(out, 2) = (uint16_t)D_R(10);
}

/* RBK, GBK and BBK from a MATRIX's t. */
void port_gte_func_801ABBD8_ldbk(u32 m) {
    unsigned i;
    for (i = 0; i < 3; i++) {
        C_W(13 + i, W(m, 20 + 4 * i));
    }
}

/* The rotation matrix with one scale on the diagonal. Writing R33 as a zero-extended word is what the
 * original does. */
void port_gte_func_801ABBD8_ldrot(u32 scale) {
    scale &= 0xFFFF;
    C_W(0, scale);
    C_W(2, scale);
    C_W(4, scale);
    C_W(1, 0);
    C_W(3, 0);
}

/* The diagonal of the rotation matrix alone, each word written as above. */
void port_gte_func_8019A970(u32 scale) {
    scale &= 0xFFFF;
    C_W(0, scale);
    C_W(2, scale);
    C_W(4, scale);
}

/* IR0 from a halfword. */
void port_gte_func_801A187C(u32 v) {
    D_W(8, (u32)(int32_t)SH(v, 0));
}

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
    Psyz_GteLdv0(P(SVECTOR, v));
}

void port_gte_ldv1(u32 v) {
    D_W(2, W(v, 0));
    D_W(3, W(v, 4));
}

void port_gte_ldv2(u32 v) {
    D_W(4, W(v, 0));
    D_W(5, W(v, 4));
}

void port_gte_func_800C3674(u32 xy) {
    D_W(0, xy);
}

void port_gte_ldv3(u32 v0, u32 v1, u32 v2) {
    Psyz_GteLdv3(P(SVECTOR, v0), P(SVECTOR, v1), P(SVECTOR, v2));
}

void port_gte_ldv3c(u32 v) { Psyz_GteLdv3c(P(SVECTOR, v)); }

void port_gte_ldlv0(u32 v) {
    D_W(0, (u32)H(v, 0) | (u32)H(v, 4) << 16);
    D_W(1, W(v, 8));
}

void port_gte_ldsv(u32 v) {
    D_W(9, H(v, 0));
    D_W(10, H(v, 2));
    D_W(11, H(v, 4));
}

void port_gte_ldcv(u32 v) {
    const u8 *c = P(u8, v);
    D_W(9, c[0]);
    D_W(10, c[1]);
    D_W(11, c[2]);
}

void port_gte_ldclmv(u32 m) {
    Psyz_GteLdClmv(P(void, m));
}

void port_gte_stclmv(u32 m) {
    Psyz_GteStClmv(P(void, m));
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

/* LZCS and LZCR. PSY-Z has neither: LZCR is how many of LZCS's top bits equal its sign bit, 1 to 32. */
static u32 lzcs;

void port_gte_ldlzc(u32 value) { lzcs = value; }

void port_gte_stlzc(u32 out) {
    u32 bits = lzcs & 0x80000000u ? ~lzcs : lzcs;
    W(out, 0) = bits != 0 ? (u32)__builtin_clz(bits) : 32;
}

void port_gte_ldrgb(u32 c) { Psyz_GteLdRgb(P(CVECTOR, c)); }

void port_gte_ldrgb3(u32 c0, u32 c1, u32 c2) {
    D_W(20, W(c0, 0));
    D_W(21, W(c1, 0));
    D_W(22, W(c2, 0));
    D_W(6, W(c2, 0));
}

void port_gte_ldsxy3(u32 sxy0, u32 sxy1, u32 sxy2) {
    Psyz_GteLdsxy3(sxy0, sxy1, sxy2);
}

void port_gte_ldsz3(u32 sz1, u32 sz2, u32 sz3) {
    Psyz_GteLdSz3(sz1, sz2, sz3);
}

void port_gte_ldsz4(u32 sz0, u32 sz1, u32 sz2, u32 sz3) {
    D_W(16, sz0);
    port_gte_ldsz3(sz1, sz2, sz3);
}

void port_gte_stcv(u32 out) {
    u8 *c = P(u8, out);
    c[0] = (u8)D_R(9);
    c[1] = (u8)D_R(10);
    c[2] = (u8)D_R(11);
}

void port_gte_stdp(u32 out) { W(out, 0) = D_R(8); }
void port_gte_stflg(u32 out) { W(out, 0) = C_R(31); }
void port_gte_stlvl(u32 out) {
    Psyz_GteStlvl(P(VECTOR, out));
}
void port_gte_stlvnl(u32 out) {
    Psyz_GteStlvnl(P(VECTOR, out));
}
void port_gte_stopz(u32 out) { Psyz_GteStopz(P(int, out)); }
void port_gte_stotz(u32 out) { Psyz_GteStotz(P(unsigned int, out)); }
void port_gte_strgb(u32 out) { W(out, 0) = D_R(22); }

void port_gte_strgb3(u32 c0, u32 c1, u32 c2) {
    Psyz_GteStRgb3(P(CVECTOR, c0), P(CVECTOR, c1), P(CVECTOR, c2));
}

void port_gte_strgb3_gt3(u32 poly) { port_gte_strgb3(poly + 4, poly + 16, poly + 28); }

void port_gte_stsv(u32 v) {
    H(v, 0) = (uint16_t)D_R(9);
    H(v, 2) = (uint16_t)D_R(10);
    H(v, 4) = (uint16_t)D_R(11);
}

void port_gte_stsxy(u32 out) { Psyz_GteStsxy2(P(unsigned int, out)); }

void port_gte_stsxy3(u32 p0, u32 p1, u32 p2) {
    Psyz_GteStsxy3(P(unsigned int, p0), P(unsigned int, p1), P(unsigned int, p2));
}

void port_gte_stsxy3c(u32 out) { Psyz_GteStsxy3c(P(unsigned int, out)); }
void port_gte_stsxy3_ft3(u32 poly) { port_gte_stsxy3(poly + 8, poly + 16, poly + 24); }
void port_gte_stsxy3_gt3(u32 poly) { port_gte_stsxy3(poly + 8, poly + 20, poly + 32); }

void port_gte_stsz(u32 out) { Psyz_GteStsz(P(unsigned int, out)); }

void port_gte_stsz3(u32 p1, u32 p2, u32 p3) {
    Psyz_GteStsz3(P(unsigned int, p1), P(unsigned int, p2), P(unsigned int, p3));
}

void port_gte_stsz3c(u32 out) { Psyz_GteStsz3c(P(unsigned int, out)); }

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

/* The normal of the triangle r0, r1, r2 to IR1 to IR3. On the way each corner less the point at p goes
 * to a row of the light matrix, and its distance from p squared to RBK, GBK or BBK. */
void port_gte_func_801A0138_nt(u32 r0, u32 r1, u32 r2, u32 p) {
    const u32 corner[3] = {r0, r1, r2};
    uint16_t rows[9];
    unsigned i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            u32 d = (u32)(int32_t)SH(corner[i], 2 * j) - W(p, 4 * j);
            rows[3 * i + j] = (uint16_t)d;
            D_W(9 + j, d);
        }
        CMD(OP_SQR);
        C_W(13 + i, D_R(25) + D_R(26) + D_R(27));
    }
    for (i = 0; i < 4; i++) {
        C_W(8 + i, rows[2 * i] | (u32)rows[2 * i + 1] << 16);
    }
    C_W(12, (u32)(int32_t)(int16_t)rows[8]);
    for (j = 0; j < 3; j++) {
        C_W(2 * j, (u32)(int32_t)SH(r2, 2 * j) - (u32)(int32_t)SH(r1, 2 * j));
        D_W(9 + j, (u32)(int32_t)SH(r1, 2 * j) - (u32)(int32_t)SH(r0, 2 * j));
    }
    CMD(OP_OP0);
}

/* The same, with the normal stored over r0. */
void port_gte_func_801A0138_nq(u32 r0, u32 r1, u32 r2, u32 p) {
    port_gte_func_801A0138_nt(r0, r1, r2, p);
    port_gte_stsv(r0);
}

/* RBK, GBK and BBK to a VECTOR. */
void port_gte_func_801A0138_stbk(u32 out) {
    unsigned i;
    for (i = 0; i < 3; i++) {
        W(out, 4 * i) = C_R(13 + i);
    }
}

/* The rotation matrix's diagonal from the first three words of the colour matrix. */
void port_gte_func_801A0138_ldrot(void) {
    unsigned i;
    for (i = 0; i < 3; i++) {
        C_W(2 * i, C_R(16 + i));
    }
}

/* A MATRIX's first, third and fifth word to the first three words of the colour matrix. */
void port_gte_func_801A119C_ldcm(u32 m) {
    unsigned i;
    for (i = 0; i < 3; i++) {
        C_W(16 + i, W(m, 8 * i));
    }
}

/* Rotate and move a counted run of vertices. in and out are the addresses of the two pointers. */
void port_gte_func_801A119C_rt(u32 in, u32 out) {
    u32 v = W(in, 0), to = W(out, 0);
    u32 n = H(v, 0);
    for (v += 2; n != 0; n--, v += 6, to += 8) {
        port_gte_func_801A2144_ld(v);
        port_gte_rt();
        port_gte_func_801A2144_st(to);
    }
    W(in, 0) = v;
    W(out, 0) = to;
}
