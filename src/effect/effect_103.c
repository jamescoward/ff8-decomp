/**
 * @file effect_103.c
 * @brief Blizzara
 */
#include "common.h"
#include "effect.h"
#include "effect/effect_103.h"
#include "effect/effect_103_10B4.h"
#include "effect/lib/emit_common.h"
#include "psxsdk/inline_c.h"

typedef struct {
    /** 0x00 */ u32 tag;
    /** 0x04 */ u32 unk4;
    /** 0x08 */ u16 unk8;
    /** 0x0A */ u16 unkA;
    /** 0x0C */ u32 unkC;
    /** 0x10 */ u32 unk10;
    /** 0x14 */ u16 unk14;
    /** 0x16 */ u16 unk16;
    /** 0x18 */ u32 unk18;
    /** 0x1C */ u32 unk1C;
    /** 0x20 */ u16 unk20;
    /** 0x22 */ u16 unk22;
    /** 0x24 */ u32 unk24;
} func_801A0160_packet;

static void *func_801A0000(EffectAnimSet *arg0) {
    return func_801A2C90(arg0);
}

static void *func_801A0020(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = arg0->unkC + (*arg0->unkC * 3 + 1);
    return arg3;
}

static void *func_801A0050(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = arg0->unkC + (*arg0->unkC * 3 + 1);
    return arg3;
}

static void *func_801A0080(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = arg0->unkC + (*arg0->unkC * 5 + 1);
    arg0->unk10 = arg0->unk10 + (*arg0->unk10 * 5 + 1);
    return arg3;
}

static void *func_801A00D0(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = arg0->unkC + (*arg0->unkC * 6 + 1);
    return arg3;
}

static void *func_801A0100(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = arg0->unkC + (*arg0->unkC * 5 + 1);
    return arg3;
}

static void *func_801A0130(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = arg0->unkC + (*arg0->unkC * 6 + 1);
    return arg3;
}

static void *func_801A0160(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    func_801A0160_rec *rec;
    func_801A0160_rec2 *rec2;
    func_801A0160_packet *p;
    func_801A0160_packet *poly;
    POLY_FT3 *ft3;
    POLY_F3 *f3;
    DR_TWIN *window;
    DR_TPAGE *tpage;
    u32 *ot;
    s32 *verts;
    s32 *data;
    s32 *data2;
    s32 count;
    s32 clip;
    s32 i;
    s32 u0;
    s32 u1;
    s32 u2;
    s32 v0;
    s32 v1;
    s32 v2;

    data2 = arg0->unk10;
    data = arg0->unkC;
    arg0->unk10 = data2 + 1;
    rec2 = (func_801A0160_rec2 *)arg0->unk10;
    count = *data;
    arg0->unkC = data + 1;
    rec = (func_801A0160_rec *)arg0->unkC;
    p = arg3;
    for (i = 0; i < count; i++, rec++, rec2++) {
        verts = arg0->unk8;
        gte_ldv3(&verts[rec->unk4], &verts[rec->unk6], &verts[rec->unk8]);
        gte_rtpt();
        setlen(p, 9);
        p->unk4 = rec->unk0.word;
        p->unkC = rec->unkC + arg0->unk14;
        p->unk18 = rec->unk10 + arg0->unk14;
        p->unk24 = rec->unkA + arg0->unk14;
        gte_stflg(&arg0->unk3C);
        if (arg0->unk3C & (EFFECT_GTE_UNK20000 | EFFECT_GTE_UNK40000)) {
            continue;
        }
        gte_nclip();
        clip = 0;
        gte_stopz(&arg0->unk30);
        if (arg0->unk30 < 0 && !(arg0->unk18 & FUNC_801A0864_ARG0_UNK18_FLAG_20) && rec->unk14.cv.cd == 0) {
            continue;
        }
        gte_stsxy3(&p->unk8, &p->unk14, &p->unk20);
        gte_avsz3();
        if (p->unk8 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X0;
        }
        if (p->unk14 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X1;
        }
        if (p->unk20 >= EFFECT_EMIT_CLIP_X) {
            clip |= EFFECT_CLIP_X2;
        }
        if (p->unkA >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y0;
        }
        if (p->unk16 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y1;
        }
        if (p->unk22 >= EFFECT_EMIT_CLIP_Y) {
            clip |= EFFECT_CLIP_Y2;
        }
        if ((clip & EFFECT_CLIP_TRI_X) == EFFECT_CLIP_TRI_X || (clip & EFFECT_CLIP_TRI_Y) == EFFECT_CLIP_TRI_Y) {
            continue;
        }
        gte_stotz(&arg0->unk38);
        p->unk10 = rec->unk14.word;
        p->unk1C = rec->unk18.word;
        poly = p;
        p++;
        ot = &arg1[arg0->unk38 >> arg2];
        if ((arg0->unk18 & FUNC_801A0864_ARG0_UNK18_FLAG_2000) && rec->unk18.cv.cd != 0) {
            ft3 = (POLY_FT3 *)p;
            p = (func_801A0160_packet *)(ft3 + 1);
            *(u32 *)&ft3->x0 = *(u32 *)&poly->unk8;
            *(u32 *)&ft3->x1 = *(u32 *)&poly->unk14;
            *(u32 *)&ft3->x2 = *(u32 *)&poly->unk20;
            ft3->r0 = ft3->g0 = ft3->b0 = rec->unk18.cv.cd;
            *(u32 *)&ft3->u0 = rec2->unkC;
            *(u32 *)&ft3->u1 = rec2->unk10;
            *(u32 *)&ft3->u2 = rec2->unk8 >> 16;
            if (arg0->unk18 & FUNC_801A0864_ARG0_UNK18_FLAG_20000) {
                window = (DR_TWIN *)p;
                p = (func_801A0160_packet *)(window + 1);
                setTexWindow(window, &arg0->unk20);
                addPrim(ot, window);
                u0 = ft3->u0 + arg0->unk1C;
                u1 = ft3->u1 + arg0->unk1C;
                u2 = ft3->u2 + arg0->unk1C;
                if ((u0 | u1 | u2) >= 256) {
                    ft3->u0 = u0 - arg0->unk28.w;
                    ft3->u1 = u1 - arg0->unk28.w;
                    ft3->u2 = u2 - arg0->unk28.w;
                } else {
                    ft3->u0 = u0;
                    ft3->u1 = u1;
                    ft3->u2 = u2;
                }
                v0 = ft3->v0 + arg0->unk1E;
                v1 = ft3->v1 + arg0->unk1E;
                v2 = ft3->v2 + arg0->unk1E;
                if ((v0 | v1 | v2) >= 256) {
                    ft3->v0 = v0 - arg0->unk28.h;
                    ft3->v1 = v1 - arg0->unk28.h;
                    ft3->v2 = v2 - arg0->unk28.h;
                } else {
                    ft3->v0 = v0;
                    ft3->v1 = v1;
                    ft3->v2 = v2;
                }
                setlen(ft3, 7);
                setcode(ft3, 0x26);
                addPrim(ot, ft3);
                window = (DR_TWIN *)p;
                p = (func_801A0160_packet *)(window + 1);
                setTexWindow(window, &arg0->unk28);
                addPrim(ot, window);
            } else {
                setlen(ft3, 7);
                setcode(ft3, 0x26);
                addPrim(ot, ft3);
            }
        }
        addPrim(ot, poly);
        if ((arg0->unk18 & FUNC_801A0864_ARG0_UNK18_FLAG_40) && rec->unk14.cv.cd != 0) {
            f3 = (POLY_F3 *)p;
            p = (func_801A0160_packet *)(f3 + 1);
            *(u32 *)&f3->x0 = *(u32 *)&poly->unk8;
            *(u32 *)&f3->x1 = *(u32 *)&poly->unk14;
            *(u32 *)&f3->x2 = *(u32 *)&poly->unk20;
            f3->r0 = f3->g0 = f3->b0 = rec->unk14.cv.cd;
            setlen(f3, 4);
            setcode(f3, 0x22);
            addPrim(ot, f3);
            tpage = (DR_TPAGE *)p;
            p = (func_801A0160_packet *)(tpage + 1);
            setDrawTPage(tpage, 0, 1, getTPage(0, 2, 0, 0));
            addPrim(ot, tpage);
        }
    }
    arg0->unkC = (s32 *)rec;
    arg0->unk10 = (s32 *)rec2;
    return p;
}

static void *func_801A0834(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = arg0->unkC + (*arg0->unkC * 9 + 1);
    return arg3;
}

void *func_801A0864(func_801A0864_arg0 *arg0, u32 *arg1, s32 arg2, void *arg3) {
    arg0->unkC = (s32 *)((u8 *)arg0->unk0 + arg0->unk0[0]); // unk0[0] is an offset in bytes
    arg0->unk10 = (s32 *)((u8 *)arg0->unk4 + arg0->unk4[0]) + 2;
    if (!(arg0->unk18 & FUNC_801A0864_ARG0_UNK18_FLAG_1000)) {
        arg0->unk14 = 0;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0020(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0050(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0080(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A00D0(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0100(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0130(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0160(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    if (*arg0->unkC != 0) {
        arg3 = func_801A0834(arg0, arg1, arg2, arg3);
    } else {
        arg0->unkC++;
    }
    return arg3;
}

static u8 *func_801A0A78(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 3 + 1);
    return arg2;
}

static u8 *func_801A0AA8(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 3 + 1);
    return arg2;
}

static u8 *func_801A0AD8(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 5 + 1);
    return arg2;
}

static u8 *func_801A0B08(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 6 + 1);
    return arg2;
}

static u8 *func_801A0B38(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 5 + 1);
    return arg2;
}

static u8 *func_801A0B68(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 6 + 1);
    return arg2;
}

static u8 *func_801A0B98(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    func_801A0160_rec *rec;
    SVECTOR *vert;
    s32 count;
    s32 i;

    vert = (SVECTOR *)arg2;
    count = *arg0->unk20;
    arg0->unk20++;
    rec = (func_801A0160_rec *)arg0->unk20;
    for (i = 0; i < count; i++, rec++) {
        *vert = *(SVECTOR *)&arg0->unk04[rec->unk4];
        rec->unk4 = (u32 *)vert - arg1;
        vert++;
        *vert = *(SVECTOR *)&arg0->unk04[rec->unk6];
        rec->unk6 = (u32 *)vert - arg1;
        vert++;
        *vert = *(SVECTOR *)&arg0->unk04[rec->unk8];
        rec->unk8 = (u32 *)vert - arg1;
        vert++;
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK01) {
            rec->unk0.word |= EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK04) {
            rec->unk0.word &= ~EFFECT_PRIM_CODE(2);
        }
        if (arg0->flags & BATTLE_EFFECT_PRIM_FLAG_UNK80) {
            gte_ldfcb(arg0->unk08.bytes.bgR, arg0->unk08.bytes.bgG, arg0->unk08.bytes.bgB);
            gte_ldrgb3(&rec->unk14, &rec->unk18, &rec->unk0.word);
            gte_lddp(arg0->depth);
            gte_dpct();
            gte_strgb3(&rec->unk14, &rec->unk18, &rec->unk0.word);
        }
    }
    arg0->unk20 = (s32 *)rec;
    return (u8 *)vert;
}

static u8 *func_801A0D80(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    arg0->unk20 = arg0->unk20 + (*arg0->unk20 * 9 + 1);
    return arg2;
}

u8 *func_801A0DB0(BattleEffectPrim *arg0, u32 *arg1, u8 *arg2) {
    u32 *base = (u32 *)arg2;

    arg0->unk04 = (s32 *)arg1 + 2;
    arg0->unk20 = (s32 *)((u8 *)arg0->dispatch + arg0->dispatch[0]); // dispatch[0] is an offset in bytes
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0A78(arg0, base, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0AA8(arg0, base, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0AD8(arg0, base, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0B08(arg0, base, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0B38(arg0, base, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0B68(arg0, base, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0B98(arg0, base, arg2);
    } else {
        arg0->unk20++;
    }
    if (*arg0->unk20 != 0) {
        arg2 = func_801A0D80(arg0, base, arg2);
    } else {
        arg0->unk20++;
    }
    return arg2;
}

s32 *func_801A0F74(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 *data;
    s32 count;

    data = (s32 *)((u8 *)arg1 + arg1[0]); // arg1[0] is an offset in bytes
    count = *data++;
    if (arg0 != 0) {
        data += count * 3;
        count = *data++;
        if (arg0 != 1) {
            data += count * 3;
            count = *data++;
            if (arg0 != 2) {
                data += count * 5;
                count = *data++;
                if (arg0 != 3) {
                    data += count * 6;
                    count = *data++;
                    if (arg0 != 4) {
                        data += count * 5;
                        count = *data++;
                        if (arg0 != 5) {
                            data += count * 6;
                            count = *data++;
                            if (arg0 != 6) {
                                data += count * 7;
                                count = *data++;
                                if (arg0 != 7) {
                                    if (arg2 != NULL) {
                                        *arg2 = 0;
                                    }
                                    return NULL;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (arg2 != NULL) {
        *arg2 = count;
    }
    return data;
}
