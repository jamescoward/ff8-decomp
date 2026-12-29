/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * The GTE macros of include/psxsdk/libgte.h and inline_c.h, and the game's own in
 * include/effect/gte_func_*.h, as calls. On the PS1 each macro is
 * inline COP2 code. Here each one calls port_gte_<name>, which passes its arguments on as
 * 32-bit words (pointers fit: both targets are 32-bit). The port's GTE implements them.
 */
#ifndef PORT_GTE_H
#define PORT_GTE_H

#include "psxsdk/libgte.h"
#include "psxsdk/inline_c.h"
#include "effect/gte_func_801A00DC.h"
#include "effect/gte_func_801934CC.h"
#include "effect/gte_func_8019A970.h"
#include "effect/gte_func_801A0138.h"
#include "effect/gte_func_801A0370.h"
#include "effect/gte_func_801A0774.h"
#include "effect/gte_func_801A119C.h"
#include "effect/gte_func_801A187C.h"
#include "effect/gte_func_801A2144.h"
#include "effect/gte_func_801A459C.h"
#include "effect/gte_func_801A70DC.h"
#include "effect/gte_func_801ABBD8.h"
#include "world/gte_func_800C3674.h"

#undef gte_mvmva_core

void port_gte_avsz3(void);
void port_gte_avsz4(void);
void port_gte_dpcs(void);
void port_gte_dpct(void);
void port_gte_gpf1(void);
void port_gte_gpl1(void);
void port_gte_intpl(void);
void port_gte_ldbkdir(u32, u32, u32);
void port_gte_ldclmv(u32);
void port_gte_ldcv(u32);
void port_gte_lddp(u32);
void port_gte_ldfc(u32);
void port_gte_ldfcb(u32, u32, u32);
void port_gte_ldlv0(u32);
void port_gte_ldlvl(u32);
void port_gte_ldlzc(u32);
void port_gte_ldopv1(u32);
void port_gte_ldopv1SV(u32);
void port_gte_ldopv2(u32);
void port_gte_ldopv2SV(u32);
void port_gte_ldrgb(u32);
void port_gte_ldrgb3(u32, u32, u32);
void port_gte_ldsv(u32);
void port_gte_ldsz3(u32, u32, u32);
void port_gte_ldsz4(u32, u32, u32, u32);
void port_gte_ldsxy3(u32, u32, u32);
void port_gte_ldtr(u32, u32, u32);
void port_gte_ldv0(u32);
void port_gte_ldv1(u32);
void port_gte_ldv2(u32);
void port_gte_ldv3(u32, u32, u32);
void port_gte_ldv3c(u32);
void port_gte_MulMatrix0(u32, u32, u32);
void port_gte_mvlvtr(void);
void port_gte_mvmva(u32, u32, u32, u32, u32);
void port_gte_nclip(void);
void port_gte_nccs(void);
void port_gte_ncct(void);
void port_gte_op0(void);
void port_gte_op12(void);
void port_gte_ReadRotMatrix(u32);
void port_gte_rt(void);
void port_gte_rtir(void);
void port_gte_rtps(void);
void port_gte_rtpt(void);
void port_gte_SetColorMatrix(u32);
void port_gte_SetFarColor(u32, u32, u32);
void port_gte_SetLightMatrix(u32);
void port_gte_SetRotMatrix(u32);
void port_gte_SetTransMatrix(u32);
void port_gte_SetTransVector(u32);
void port_gte_SQR(u32);
void port_gte_stclmv(u32);
void port_gte_stcv(u32);
void port_gte_stdp(u32);
void port_gte_stflg(u32);
void port_gte_stlvl(u32);
void port_gte_stlvnl(u32);
void port_gte_stlzc(u32);
void port_gte_stopz(u32);
void port_gte_stotz(u32);
void port_gte_strgb(u32);
void port_gte_strgb3(u32, u32, u32);
void port_gte_strgb3_gt3(u32);
void port_gte_stsv(u32);
void port_gte_stsxy(u32);
void port_gte_stsxy3(u32, u32, u32);
void port_gte_stsxy3_ft3(u32);
void port_gte_stsxy3_gt3(u32);
void port_gte_stsxy3c(u32);
void port_gte_stsz(u32);
void port_gte_stsz3(u32, u32, u32);
void port_gte_stsz3c(u32);
void port_gte_stszotz(u32);
void port_gte_sttr(u32);

#undef gte_avsz3
#define gte_avsz3() port_gte_avsz3()
#undef gte_avsz4
#define gte_avsz4() port_gte_avsz4()
#undef gte_dpcs
#define gte_dpcs() port_gte_dpcs()
#undef gte_dpct
#define gte_dpct() port_gte_dpct()
#undef gte_gpf1
#define gte_gpf1() port_gte_gpf1()
#undef gte_gpl1
#define gte_gpl1() port_gte_gpl1()
#undef gte_intpl
#define gte_intpl() port_gte_intpl()
#undef gte_ldbkdir
#define gte_ldbkdir(r0, r1, r2) port_gte_ldbkdir((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_ldclmv
#define gte_ldclmv(r0) port_gte_ldclmv((u32)(r0))
#undef gte_ldcv
#define gte_ldcv(r0) port_gte_ldcv((u32)(r0))
#undef gte_lddp
#define gte_lddp(r0) port_gte_lddp((u32)(r0))
#undef gte_ldfc
#define gte_ldfc(r0) port_gte_ldfc((u32)(r0))
#undef gte_ldfcb
#define gte_ldfcb(r0, r1, r2) port_gte_ldfcb((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_ldlv0
#define gte_ldlv0(r0) port_gte_ldlv0((u32)(r0))
#undef gte_ldlvl
#define gte_ldlvl(r0) port_gte_ldlvl((u32)(r0))
#undef gte_ldlzc
#define gte_ldlzc(r0) port_gte_ldlzc((u32)(r0))
#undef gte_ldopv1
#define gte_ldopv1(r0) port_gte_ldopv1((u32)(r0))
#undef gte_ldopv1SV
#define gte_ldopv1SV(r0) port_gte_ldopv1SV((u32)(r0))
#undef gte_ldopv2
#define gte_ldopv2(r0) port_gte_ldopv2((u32)(r0))
#undef gte_ldopv2SV
#define gte_ldopv2SV(r0) port_gte_ldopv2SV((u32)(r0))
#undef gte_ldrgb
#define gte_ldrgb(r0) port_gte_ldrgb((u32)(r0))
#undef gte_ldrgb3
#define gte_ldrgb3(r0, r1, r2) port_gte_ldrgb3((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_ldsv
#define gte_ldsv(r0) port_gte_ldsv((u32)(r0))
#undef gte_ldsxy3
#define gte_ldsxy3(r0, r1, r2) port_gte_ldsxy3((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_ldtr
#define gte_ldtr(x, y, z) port_gte_ldtr((u32)(x), (u32)(y), (u32)(z))
#undef gte_ldtr0
#define gte_ldtr0() port_gte_ldtr(0, 0, 0)
#undef gte_ldv0
#define gte_ldv0(r0) port_gte_ldv0((u32)(r0))
#undef gte_ldv1
#define gte_ldv1(r0) port_gte_ldv1((u32)(r0))
#undef gte_ldv2
#define gte_ldv2(r0) port_gte_ldv2((u32)(r0))
#undef gte_ldv3
#define gte_ldv3(r0, r1, r2) port_gte_ldv3((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_ldv3c
#define gte_ldv3c(r0) port_gte_ldv3c((u32)(r0))
#undef gte_MulMatrix0
#define gte_MulMatrix0(r1, r2, r3) port_gte_MulMatrix0((u32)(r1), (u32)(r2), (u32)(r3))
#undef gte_mvlvtr
#define gte_mvlvtr() port_gte_mvlvtr()
#undef gte_mvmva
#define gte_mvmva(sf, mx, v, cv, lm) port_gte_mvmva((u32)(sf), (u32)(mx), (u32)(v), (u32)(cv), (u32)(lm))
#undef gte_nclip
#define gte_nclip() port_gte_nclip()
#undef gte_nccs
#define gte_nccs() port_gte_nccs()
#undef gte_ncct
#define gte_ncct() port_gte_ncct()
#undef gte_nop
#define gte_nop() ((void)0)
#undef gte_op0
#define gte_op0() port_gte_op0()
#undef gte_op12
#define gte_op12() port_gte_op12()
#undef gte_ReadRotMatrix
#define gte_ReadRotMatrix(r0) port_gte_ReadRotMatrix((u32)(r0))
#undef gte_rt
#define gte_rt() port_gte_rt()
#undef gte_rtir
#define gte_rtir() port_gte_rtir()
#undef gte_rtps
#define gte_rtps() port_gte_rtps()
#undef gte_rtpt
#define gte_rtpt() port_gte_rtpt()
#undef gte_SetColorMatrix
#define gte_SetColorMatrix(r0) port_gte_SetColorMatrix((u32)(r0))
#undef gte_SetFarColor
#define gte_SetFarColor(r0, r1, r2) port_gte_SetFarColor((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_SetLightMatrix
#define gte_SetLightMatrix(r0) port_gte_SetLightMatrix((u32)(r0))
#undef gte_SetRotMatrix
#define gte_SetRotMatrix(r0) port_gte_SetRotMatrix((u32)(r0))
#undef gte_SetTransMatrix
#define gte_SetTransMatrix(r0) port_gte_SetTransMatrix((u32)(r0))
#undef gte_SetTransVector
#define gte_SetTransVector(r0) port_gte_SetTransVector((u32)(r0))
#undef gte_SQR
#define gte_SQR(sf) port_gte_SQR((u32)(sf))
#undef gte_stclmv
#define gte_stclmv(r0) port_gte_stclmv((u32)(r0))
#undef gte_stcv
#define gte_stcv(r0) port_gte_stcv((u32)(r0))
#undef gte_stdp
#define gte_stdp(r0) port_gte_stdp((u32)(r0))
#undef gte_stflg
#define gte_stflg(r0) port_gte_stflg((u32)(r0))
#undef gte_stlvl
#define gte_stlvl(r0) port_gte_stlvl((u32)(r0))
#undef gte_stlvnl
#define gte_stlvnl(r0) port_gte_stlvnl((u32)(r0))
#undef gte_stlzc
#define gte_stlzc(r0) port_gte_stlzc((u32)(r0))
#undef gte_stopz
#define gte_stopz(r0) port_gte_stopz((u32)(r0))
#undef gte_stotz
#define gte_stotz(r0) port_gte_stotz((u32)(r0))
#undef gte_strgb
#define gte_strgb(r0) port_gte_strgb((u32)(r0))
#undef gte_strgb3
#define gte_strgb3(r0, r1, r2) port_gte_strgb3((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_strgb3_gt3
#define gte_strgb3_gt3(r0) port_gte_strgb3_gt3((u32)(r0))
#undef gte_stsv
#define gte_stsv(r0) port_gte_stsv((u32)(r0))
#undef gte_stsxy
#define gte_stsxy(r0) port_gte_stsxy((u32)(r0))
#undef gte_stsxy3
#define gte_stsxy3(r0, r1, r2) port_gte_stsxy3((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_stsxy3_ft3
#define gte_stsxy3_ft3(r0) port_gte_stsxy3_ft3((u32)(r0))
#undef gte_stsxy3_gt3
#define gte_stsxy3_gt3(r0) port_gte_stsxy3_gt3((u32)(r0))
#undef gte_stsxy3c
#define gte_stsxy3c(r0) port_gte_stsxy3c((u32)(r0))
#undef gte_stsz
#define gte_stsz(r0) port_gte_stsz((u32)(r0))
#undef gte_stsz3c
#define gte_stsz3c(r0) port_gte_stsz3c((u32)(r0))
#undef gte_stszotz
#define gte_stszotz(r0) port_gte_stszotz((u32)(r0))
#undef gte_sttr
#define gte_sttr(r0) port_gte_sttr((u32)(r0))
#undef gte_ldsz3
#define gte_ldsz3(r0, r1, r2) port_gte_ldsz3((u32)(r0), (u32)(r1), (u32)(r2))
#undef gte_ldsz4
#define gte_ldsz4(r0, r1, r2, r3) port_gte_ldsz4((u32)(r0), (u32)(r1), (u32)(r2), (u32)(r3))
#undef gte_stsz3
#define gte_stsz3(r0, r1, r2) port_gte_stsz3((u32)(r0), (u32)(r1), (u32)(r2))

/* include/effect/gte_func_*.h */
void port_gte_func_801A00DC(u32);
void port_gte_func_801A0138_ldrot(void);
void port_gte_func_801A0138_nq(u32, u32, u32, u32);
void port_gte_func_801A0138_nt(u32, u32, u32, u32);
void port_gte_func_801A0138_stbk(u32);
void port_gte_func_801A0370_ld(u32, u32);
u32 port_gte_func_801A0370_st(u32); /* the next SVECTOR */
void port_gte_func_801A0774(u32);
void port_gte_func_801A119C_ldcm(u32);
void port_gte_func_801A119C_rt(u32, u32); /* the addresses of both pointers */
void port_gte_func_801A187C(u32);
void port_gte_func_801A2144_ld(u32);
void port_gte_func_801A2144_st(u32);
void port_gte_func_800C3674(u32);
void port_gte_func_801934CC(void);
void port_gte_func_8019A970(u32);
void port_gte_func_801A459C(u32);
void port_gte_func_801A70DC_ld(u32);
void port_gte_func_801A70DC_st(u32);
void port_gte_func_801ABBD8_ldbk(u32);
void port_gte_func_801ABBD8_ldrot(u32);
#undef gte_func_801A00DC
#define gte_func_801A00DC(r0) port_gte_func_801A00DC((u32)(r0))
#undef gte_func_801A0138_ldrot
#define gte_func_801A0138_ldrot() port_gte_func_801A0138_ldrot()
#undef gte_func_801A0138_nq
#define gte_func_801A0138_nq(r0, r1, r2, r3) port_gte_func_801A0138_nq((u32)(r0), (u32)(r1), (u32)(r2), (u32)(r3))
#undef gte_func_801A0138_nt
#define gte_func_801A0138_nt(r0, r1, r2, r3) port_gte_func_801A0138_nt((u32)(r0), (u32)(r1), (u32)(r2), (u32)(r3))
#undef gte_func_801A0138_stbk
#define gte_func_801A0138_stbk(r0) port_gte_func_801A0138_stbk((u32)(r0))
#undef gte_func_801A0370_ld
#define gte_func_801A0370_ld(r0, r1) port_gte_func_801A0370_ld((u32)(r0), (u32)(r1))
#undef gte_func_801A0370_st
#define gte_func_801A0370_st(r0) ((r0) = (SVECTOR *)port_gte_func_801A0370_st((u32)(r0)))
#undef gte_func_801A0774
#define gte_func_801A0774(r0) port_gte_func_801A0774((u32)(r0))
#undef gte_func_801A119C_ldcm
#define gte_func_801A119C_ldcm(r0) port_gte_func_801A119C_ldcm((u32)(r0))
#undef gte_func_801A119C_rt
#define gte_func_801A119C_rt(r0, r1) port_gte_func_801A119C_rt((u32)&(r0), (u32)&(r1))
#undef gte_func_801A187C
#define gte_func_801A187C(r0) port_gte_func_801A187C((u32)(r0))
#undef gte_func_801A2144_ld
#define gte_func_801A2144_ld(r0) port_gte_func_801A2144_ld((u32)(r0))
#undef gte_func_801A2144_st
#define gte_func_801A2144_st(r0) port_gte_func_801A2144_st((u32)(r0))
#undef gte_func_800C3674
#define gte_func_800C3674(r0) port_gte_func_800C3674((u32)(r0))
#undef gte_func_801934CC
#define gte_func_801934CC() port_gte_func_801934CC()
#undef gte_func_8019A970
#define gte_func_8019A970(r0) port_gte_func_8019A970((u32)(r0))
#undef gte_func_801A459C
#define gte_func_801A459C(r0) port_gte_func_801A459C((u32)(r0))
#undef gte_func_801A70DC_ld
#define gte_func_801A70DC_ld(r0) port_gte_func_801A70DC_ld((u32)(r0))
#undef gte_func_801A70DC_st
#define gte_func_801A70DC_st(r0) port_gte_func_801A70DC_st((u32)(r0))
#undef gte_func_801ABBD8_ldbk
#define gte_func_801ABBD8_ldbk(r0) port_gte_func_801ABBD8_ldbk((u32)(r0))
#undef gte_func_801ABBD8_ldrot
#define gte_func_801ABBD8_ldrot(r0) port_gte_func_801ABBD8_ldrot((u32)(r0))

/* GTE macros that src/ files define for themselves (port/config/patches.txt) */
s32 port_gte_nclip_xy(u32 sxy0, u32 sxy1, u32 sxy2); /* NCLIP of three screen points: MAC0 */
void port_gte_ldfcdir(u32 r, u32 g, u32 b); /* the far colour registers, unscaled */
void port_gte_ldrgbc(u32 rgb); /* RGBC from a value */
u32 port_gte_getrgb2(void); /* RGB2 */

#endif
