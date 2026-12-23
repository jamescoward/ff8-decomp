#include "common.h"
#include "psxsdk/libc.h"
#include "gamestate.h"
#include "world.h"
#include "world/script_op.h"
#include "world/we_object5.h"
#include "world/we_object9.h"
#include "world/we_object3.h"
#include "world/we_object1.h"
#include "world/we_object6.h"
#include "world/we_object10.h"
#include "world/we_object11.h"
#include "world/we_object2.h"
#include "peripherals/vibration.h"
#include "psxsdk/inline_c.h"



#define SPAWN_FLAG_LIFETIME_JITTER 1
#define SPAWN_FLAG_SIZE_JITTER     2

/**
 * The type byte of a command descriptor packed as type | flag << 8 | param << 16.
 * The match needs the mask written out at every test, because reading the type
 * byte once into its own local compiles differently.
 */
#define CMD_TYPE(code) ((code) & 0xFF)

#define TEMPLATE_CODE_0A 0x0A
#define TEMPLATE_CODE_FF 0xFF
#define TEMPLATE_CODE_20 0x20

#define FUNC_800BC218_KIND_BASE 0x40
#define FUNC_800BC218_GATE_ARG 0x84
#define FUNC_800BC218_DY_LIMIT 200
#define FUNC_800BC218_ANGLE_LIMIT 0x80

#define FUNC_800BA870_UNK38_STEP 0x400
#define FUNC_800BA870_UNK38_LIMIT 0x6000
#define FUNC_800BA870_DEPTH_LIMIT 0x2000

#define FUNC_800BAC84_Y_OFFSET 200
#define FUNC_800BAC84_TIP_Y_OFFSET 512

/**
 * The second projection in func_800BA870 loads three vectors starting at unk0[3], so its
 * third vector is the first bytes of unk28. One struct keeps the two arrays adjacent.
 */
typedef struct {
    /** 0x00 */ SVECTOR unk0[FUNC_800BA870_UNK38_COUNT];
    /** 0x28 */ s32 unk28[6];
} func_800BA870_stack;

#ifdef NON_MATCHING
s32 func_800BA870(func_800BA870_arg0 *arg0) {
    func_800BA870_stack st;
    s32 sz[4];
    VECTOR far;
    s32 ret;
    s32 i;
    s32 j;
    s32 t;
    s32 idx;
    s32 z;
    SVECTOR *cur;
    SVECTOR *next;
    LINE_G2 *line;
    DR_TPAGE *tpage;

    ret = 0;
    SetRotMatrix(&D_800C9838);
    SetTransMatrix(&D_800C9838);
    for (i = 0; i < FUNC_800BA870_RECORD_COUNT; i++) {
        line = D_800DD0D8[(D_800D244C != &D_800CA040) ? i : i + FUNC_800BA870_RECORD_COUNT];
        for (j = 0; j < FUNC_800BA870_UNK38_COUNT; j++) {
            arg0[i].unk38[j] += FUNC_800BA870_UNK38_STEP;
        }
        for (j = 0; j < FUNC_800BA870_UNK38_COUNT; j++) {
            t = arg0[i].unk38[j];
            if (t < 0) {
                t = 0;
            }
            if (t > FUNC_800BA870_UNK38_LIMIT) {
                t = FUNC_800BA870_UNK38_LIMIT;
                ret = 1;
            }
            idx = t / ONE;
            cur = &arg0[i].unk0[idx];
            if (idx < FUNC_800BA870_UNK0_COUNT - 1) {
                next = &arg0[i].unk0[idx + 1];
            } else {
                next = cur;
            }
            far.vx = next->vx;
            far.vy = next->vy;
            far.vz = next->vz;
            gte_ldfc(&far);
            gte_lddp(t & (ONE - 1));
            gte_ldsv(cur);
            gte_intpl();
            gte_stsv(&st.unk0[j]);
        }
        // Two passes of three vertices each: the second one runs past unk0, see the struct.
        for (j = 0; j < 2; j++) {
            gte_ldv3c(&st.unk0[j * 3]);
            gte_rtpt();
            gte_stsxy3c(&st.unk28[j * 3]);
        }
        gte_stsz3c(sz);
        if (sz[0] < sz[1]) {
            z = (sz[0] < sz[2]) ? sz[0] : sz[2];
        } else {
            z = (sz[1] < sz[2]) ? sz[1] : sz[2];
        }
        z >>= 2;
        if ((u32)z < FUNC_800BA870_DEPTH_LIMIT) {
            for (j = 0; j < FUNC_800BA870_LINE_COUNT; j++) {
                line[j].r0 = (FUNC_800BA870_LINE_COUNT - j) << 5;
                line[j].b0 = (FUNC_800BA870_LINE_COUNT - j) << 5;
                line[j].r1 = (FUNC_800BA870_LINE_COUNT - 1 - j) << 5;
                line[j].b1 = (FUNC_800BA870_LINE_COUNT - 1 - j) << 5;
                // libgpu.h has no setLineG2
                setlen(&line[j], 4);
                setcode(&line[j], 0x50);
                setSemiTrans(&line[j], 1);
                line[j].g0 = 0;
                line[j].g1 = 0;
                *(s32 *)&line[j].x0 = st.unk28[j];
                *(s32 *)&line[j].x1 = st.unk28[j + 1];
                addPrim(&D_800D244C->primList[z >> 1], &line[j]);
            }
            tpage = &D_800DD5D8[(D_800D244C == &D_800CA040) ? i + FUNC_800BA870_RECORD_COUNT : i];
            setDrawTPage(tpage, 0, 1, 0x20);
            addPrim(&D_800D244C->primList[z >> 1], tpage);
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object9", func_800BA870);
#endif

#ifdef NON_MATCHING
void func_800BAC84(func_800BA870_arg0 *arg0) {
    SVECTOR top;
    SVECTOR tip;
    SVECTOR rot;
    SVECTOR dir;
    VECTOR out;
    SVECTOR step0;
    SVECTOR step1;
    MATRIX m;
    SVECTOR tmp;
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    s32 i;
    s32 j;
    SVECTOR *dst;

    memset(&rot, 0, sizeof(rot));
    memset(&dir, 0, sizeof(dir));
    top = D_800DBFB8[D_800C5C18].unk1C;
    top.vy -= FUNC_800BAC84_Y_OFFSET;
    for (i = 0; i < FUNC_800BA870_RECORD_COUNT; i++) {
        rot.vy = (i << 9) + func_8009CC3C();
        arg0[i].unk0[FUNC_800BA870_UNK0_COUNT - 1] = top;
        arg0[i].unk0[FUNC_800BA870_UNK0_COUNT - 1].vx += func_8009CC3C() >> 3;
        arg0[i].unk0[FUNC_800BA870_UNK0_COUNT - 1].vy += func_8009CC3C() >> 3;
        arg0[i].unk0[FUNC_800BA870_UNK0_COUNT - 1].vz += func_8009CC3C() >> 3;
        dir.vz = (func_8009CC3C() >> 2) + 100;
        RotMatrix(&rot, &m);
        gte_SetRotMatrix(&m);
        // The casts make the components go into the GTE sign-extended, as in the original.
        gte_ldtr((s32)top.vx, (s32)top.vy, (s32)top.vz);
        gte_ldv0(&dir);
        gte_rt();
        gte_stlvnl(&out);
        arg0[i].unk0[0].vx = out.vx;
        arg0[i].unk0[0].vy = out.vy;
        arg0[i].unk0[0].vz = out.vz;
        arg0[i].unk0[0].vy += FUNC_800BAC84_Y_OFFSET;
        dir.vz += func_8009CC3C() - 50;
        gte_ldv0(&dir);
        gte_rt();
        gte_stlvnl(&out);
        tip.vx = out.vx;
        tip.vy = out.vy;
        tip.vz = out.vz;
        tip.vy -= FUNC_800BAC84_TIP_Y_OFFSET;
        step0.vx = tip.vx - arg0[i].unk0[0].vx;
        step0.vy = tip.vy - arg0[i].unk0[0].vy;
        step0.vz = tip.vz - arg0[i].unk0[0].vz;
        step0.vx >>= 2;
        step0.vy >>= 2;
        step0.vz >>= 2;
        step1.vx = top.vx - tip.vx;
        step1.vy = top.vy - tip.vy;
        step1.vz = top.vz - tip.vz;
        step1.vx >>= 2;
        step1.vy >>= 2;
        step1.vz >>= 2;
        dst = arg0[i].unk0;
        for (j = 0; j < FUNC_800BA870_UNK38_COUNT; j++) {
            tmp = step0;
            tmp.vx *= j;
            tmp.vy *= j;
            tmp.vz *= j;
            a.vx = arg0[i].unk0[0].vx + tmp.vx;
            a.vy = arg0[i].unk0[0].vy + tmp.vy;
            a.vz = arg0[i].unk0[0].vz + tmp.vz;
            tmp = step1;
            tmp.vx *= j;
            tmp.vy *= j;
            tmp.vz *= j;
            b.vx = tip.vx + tmp.vx;
            b.vy = tip.vy + tmp.vy;
            b.vz = tip.vz + tmp.vz;
            c.vx = b.vx - a.vx;
            c.vy = b.vy - a.vy;
            c.vz = b.vz - a.vz;
            c.vx >>= 2;
            c.vy >>= 2;
            c.vz >>= 2;
            c.vx *= j;
            c.vy *= j;
            c.vz *= j;
            dst++;
            dst->vx = a.vx + c.vx;
            dst->vy = a.vy + c.vy;
            dst->vz = a.vz + c.vz;
        }
    }
}
#else
INCLUDE_ASM("asm/ovl/world/nonmatchings/we_object9", func_800BAC84);
#endif

static inline u8 *func_800BB150_inline(u8 *arg0, s32 arg1, u8 *arg2, u8 *arg3, u8 *arg4, u8 *arg5) {
    TemplateTable *tpl;
    u8 *src;
    s32 pos = 0;

    arg0[0] = 0;
    tpl = D_800C9FE8;
    src = (u8 *)tpl + tpl->offsets[arg1];
    while (src[pos] != TEMPLATE_CODE_0A || src[pos + 1] != TEMPLATE_CODE_FF) {
        if (src[pos] == TEMPLATE_CODE_0A) {
            pos++;
            if (src[pos] >= TEMPLATE_CODE_20) {
                s32 code = src[pos] - TEMPLATE_CODE_20;

                if (code == 0) {
                    if (arg2 != NULL) {
                        strcat(arg0, arg2);
                    }
                } else if (code == 1) {
                    if (arg3 != NULL) {
                        strcat(arg0, arg3);
                    }
                } else if (code == 2) {
                    if (arg4 != NULL) {
                        strcat(arg0, arg4);
                    }
                } else if (code == 3) {
                    if (arg5 != NULL) {
                        strcat(arg0, arg5);
                    }
                }
            }
        } else {
            u8 c = src[pos];
            StringTable *chtable = D_800C97D4;
            s32 *offsets = chtable->first;
            u8 *s = (u8 *)chtable + offsets[c];
            s32 len = 0;
            s32 j;

            if (arg0[0] != 0) {
                do {
                    len++;
                } while (arg0[len] != 0);
            }
            for (j = 0; (arg0[len] = s[j]) != 0; j++) {
                len++;
            }
        }
        pos++;
    }
    return arg0;
}

s32 func_800BB150(Slot *slot) {
    // The compiled code only matches with this unused array in the stack frame.
    u8 *strs[4];
    s32 i;
    s32 id;
    s32 count;

    if (D_800C5D84 > 0) {
        if (D_800C4D4C != 0) {
            D_800C5D84--;
        }
    } else {
        func_8009D8A8(1);
    }
    if (!((u32)(D_800C4D38 - 0x22) < 7 || D_800C4D38 == 0x20) || D_800D23D8.header[0] != 0) {
        return 0;
    }
    if (slot->unk70 > 0x1FFFF) {
        GameState *gs = &g_gameState;

        ConvertModelIdToVehicleId(D_800DBFB8[D_800C5C18].marker);
        D_800DBFA4 = -1;
        D_800DBFA8 = 0;
        for (i = 0; i < ITEM_SLOT_COUNT; i++) {
            id = gs->mainData.itemSlots[i].id;
            count = gs->mainData.itemSlots[i].count;
            if (id == ITEM_ID_A2 && count > 0) {
                D_800DBFA4 = i;
                gs->mainData.itemSlots[i].count--;
                D_800DBFA8 = gs->mainData.itemSlots[D_800DBFA4].count;
                break;
            }
        }
        if (D_800DBFA8 > 0) {
            D_800DCC78[0] = 0;
            func_800BCE74(D_800DCC78, ITEM_ID_A2);
            D_800DCCF8[0] = 0;
            func_800BC974(D_800DCCF8, D_800DBFA8);
            func_800BB150_inline(D_800DCB78, 0, D_800DCC78, D_800DCCF8, NULL, NULL);
            func_8009B358(1, -2, D_800DCB78);
        } else {
            func_8009B358(1, 0x2B, NULL);
        }
        slot->unk70 = 0;
        D_800C5D84 = 30;
    } else if (func_800BED90(NULL, NULL) != 0) {
        slot->unk70 += func_800BD7A4(D_800C4D38, D_800C4D4C);
    }
} // The original returns no value on these paths.

void func_800BB4E8(void) {
    u32 code;
    /**
     * activeCode packs the same way as code, but the match needs it kept out of
     * code's saved register. The match also needs the tests against types 8, 0x1B
     * and 0x1C to read D_800C4D64->type directly instead of going through CMD_TYPE.
     */
    u32 activeCode;
    s32 pos;
    s32 hit;

    if ((D_800C4D38 >= VEHICLE_ON_FOOT && D_800C4D38 <= VEHICLE_UNK09) || D_800C4D38 == VEHICLE_UNK80) {
        code = D_800C4D64->groundType | (D_800C4D64->textureFlags << 8) | (D_800C4D64->walkabilityFlags << 16);
        if (D_800C4D54 == D_800C4D54_STATE_1) {
            pos = func_800BE158(D_800C5C18);
            hit = func_800BDA78(pos, D_800C5D88);
            if (hit >= 0 && (CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_09 || CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_0B || CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_11)) {
                func_800BDB5C(&D_800DBFB8[D_800C5C18], hit, 0);
            }
            if (func_800BDAE4(pos, 4) >= 0 &&
                ((CMD_TYPE(code) >= POLYGON_GROUND_TYPE_UNK_1E && CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_22) ||
                 (CMD_TYPE(code) >= POLYGON_GROUND_TYPE_UNK_0A && CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_0B))) {
                func_800BDBE0(&D_800DBFB8[D_800C5C18], 1);
            }
        }
        if (CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_05) {
            func_800BE1A8(&D_800DBFB8[D_800C5C18], CMD_TYPE(code), D_800C4D4C * 8);
        }
        if (D_800C4D78 >= 0 && D_800C4D78 < D_800C5B50 && D_800C4D78 != D_800C5D90) {
            if (D_800DBFB8[D_800C4D78].marker == SLOT_MARKER_UNK5D) {
                func_800BE3D0(&D_800DBFB8[D_800C5C18], &D_800DBFB8[D_800C4D78]);
            }
        }
        D_800C5D90 = D_800C4D78;
    }

    if (D_800C4D38 == VEHICLE_CHOCOBO || D_800C5BFC == D_800C5BFC_STATE_4) {
        code = D_800C4D68->groundType | (D_800C4D68->textureFlags << 8) | (D_800C4D68->walkabilityFlags << 16);
        if (D_800C5C38 == D_800C5C38_STATE_1) {
            pos = func_800BE158(D_800C5C1C);
            hit = func_800BDA78(pos, D_800C5D8A);
            if (hit >= 0 && (CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_09 || CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_0B || CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_11)) {
                func_800BDB5C(&D_800DBFB8[D_800C5C1C], hit, 1);
            }
            if (func_800BDAE4(pos, 4) >= 0 &&
                ((CMD_TYPE(code) >= POLYGON_GROUND_TYPE_UNK_1E && CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_22) ||
                 (CMD_TYPE(code) >= POLYGON_GROUND_TYPE_UNK_0A && CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_0B))) {
                func_800BDBE0(&D_800DBFB8[D_800C5C1C], 2);
            }
        }
        if (CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_05) {
            func_800BE1A8(&D_800DBFB8[D_800C5C1C], CMD_TYPE(code), D_800C4D4C * 8);
        }
        if (D_800C5C20 >= 0) {
            code = D_800C4D6C->groundType | (D_800C4D6C->textureFlags << 8) | (D_800C4D6C->walkabilityFlags << 16);
            if (D_800C5C3C == D_800C5C3C_STATE_1) {
                pos = func_800BE158(D_800C5C20);
                hit = func_800BDA78(pos, D_800C5D8C);
                if (hit >= 0 && (CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_09 || CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_0B || CMD_TYPE(code) == POLYGON_GROUND_TYPE_UNK_11)) {
                    func_800BDB5C(&D_800DBFB8[D_800C5C20], hit, 2);
                }
                if (func_800BDAE4(pos, 4) >= 0 &&
                    ((CMD_TYPE(code) >= POLYGON_GROUND_TYPE_UNK_1E && CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_22) ||
                     (CMD_TYPE(code) >= POLYGON_GROUND_TYPE_UNK_0A && CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_0B))) {
                    func_800BDBE0(&D_800DBFB8[D_800C5C20], 1);
                }
            }
            if (CMD_TYPE(code) <= POLYGON_GROUND_TYPE_UNK_05) {
                func_800BE1A8(&D_800DBFB8[D_800C5C20], CMD_TYPE(code), D_800C4D4C * 8);
            }
        }
    }

    if ((D_800C4D38 >= VEHICLE_CAR && D_800C4D38 <= VEHICLE_UNK28) || D_800C4D38 == VEHICLE_UNK84) {
        activeCode = D_800C4D64->groundType | (D_800C4D64->textureFlags << 8) | (D_800C4D64->walkabilityFlags << 16);
        if (D_800C4D64->groundType == POLYGON_GROUND_TYPE_UNK_08) {
            func_800BDC94(&D_800DBFB8[D_800C5C28]);
        } else if ((CMD_TYPE(activeCode) >= POLYGON_GROUND_TYPE_UNK_1E && CMD_TYPE(activeCode) <= POLYGON_GROUND_TYPE_UNK_22) ||
                   (CMD_TYPE(activeCode) >= POLYGON_GROUND_TYPE_UNK_0A && CMD_TYPE(activeCode) <= POLYGON_GROUND_TYPE_UNK_0B)) {
            if (D_800C4D4C != 0) {
                func_800BDBE0(&D_800DBFB8[D_800C5C28], 1);
            }
        } else if (D_800C4D64->groundType != POLYGON_GROUND_TYPE_UNK_1B && D_800C4D64->groundType != POLYGON_GROUND_TYPE_UNK_1C &&
                   !(D_800C4D38 >= VEHICLE_UNK27 && D_800C4D38 <= VEHICLE_UNK28)) {
            // The original passes 0 as a second argument that func_800BDDC4 never reads.
            func_800BDDC4(&D_800DBFB8[D_800C5C28], 0);
        }
        if (D_800C5D94 == 0 && D_800C4D4C != 0) {
            if (D_800C5D98 < 0 || isVibrationPlaying(D_800C5D98) == 0) {
                D_800C5D98 = startVibration(D_800C9E84, 1, 0xFF);
            }
        }
        D_800C5D94 = D_800C4D4C;
    }

    if (D_800C4D38 == VEHICLE_BALAMB_GARDEN) {
        activeCode = D_800C4D64->groundType | (D_800C4D64->textureFlags << 8) | (D_800C4D64->walkabilityFlags << 16);
        if (D_800C4D64->groundType == POLYGON_GROUND_TYPE_UNK_08) {
            func_800BBD74(&D_800DBFB8[D_800C5C2C], D_800C4D4C);
        } else if ((CMD_TYPE(activeCode) >= POLYGON_GROUND_TYPE_UNK_1E && CMD_TYPE(activeCode) <= POLYGON_GROUND_TYPE_UNK_22) ||
                   (CMD_TYPE(activeCode) >= POLYGON_GROUND_TYPE_UNK_0A && CMD_TYPE(activeCode) <= POLYGON_GROUND_TYPE_UNK_0B)) {
            func_800BDEF4(&D_800DBFB8[D_800C5C2C], 0, 0);
        }
    }

    if (D_800C4D38 == VEHICLE_RAGNAROK) {
        activeCode = D_800C4D64->groundType | (D_800C4D64->textureFlags << 8) | (D_800C4D64->walkabilityFlags << 16);
        if (D_800C4D64->groundType == POLYGON_GROUND_TYPE_UNK_08) {
            func_800BBD74(&D_800DBFB8[D_800C5C24], D_800C4D4C);
        } else if ((CMD_TYPE(activeCode) >= POLYGON_GROUND_TYPE_UNK_1E && CMD_TYPE(activeCode) <= POLYGON_GROUND_TYPE_UNK_22) ||
                   (CMD_TYPE(activeCode) >= POLYGON_GROUND_TYPE_UNK_0A && CMD_TYPE(activeCode) <= POLYGON_GROUND_TYPE_UNK_0B)) {
            func_800BBF0C(&D_800DBFB8[D_800C5C24]);
        } else if (CMD_TYPE(activeCode) == POLYGON_GROUND_TYPE_UNK_09 || CMD_TYPE(activeCode) == POLYGON_GROUND_TYPE_UNK_11) {
            func_800BC09C(&D_800DBFB8[D_800C5C24]);
        }
        if (D_800D23D8.header[0] != D_800D23D8_STATE_5 && D_800D23D8.header[0] != D_800D23D8_STATE_6) {
            func_800BE284(&D_800DBFB8[D_800C5C24]);
        }
    }

    if (D_800C4D38 >= VEHICLE_BOAT && D_800C4D38 <= VEHICLE_UNK42) {
        func_800BE040();
    }
    SetRotMatrix(&D_800C9838);
    SetTransMatrix(&D_800C9838);
}

/**
 * @brief Spawn a mirrored particle pair (type 0x13) at ±0x320 angle offsets if visible.
 *
 * Reads world camera angle from D_800C97F4 and computes angular delta dx to the
 * source's position.half. If (rnd + dx/4) < visRange AND |dx| < 0x258, emits two
 * particles via func_800AC0A0 with symmetric angle offsets and per-axis RNG jitter.
 * Overwrites the local copy's 4-byte pos slot with the current world camera word
 * before each spawn, so emitted particles share the world's current frame.
 *
 * @param src Particle source (position descriptor + velocity template).
 * @param visRange Visibility threshold (higher = farther allowed).
 */
void func_800BBD74(SlotEntry *src, s32 visRange) {
    SVECTOR localVel;
    VECTOR  localPos;
    s32      jitter;
    s32      absdx;
    s16      dx;
    u32      worldCam;

    worldCam = D_800C97F4;
    localPos = src->position;
    dx       = ((u16) D_800C97F4) - (u16)src->position.vy;
    localPos.vy = worldCam;
    if ((func_8009CC3C() + (dx >> 2)) >= visRange) return;
    absdx = (dx >= 0) ? dx : -dx;
    if (absdx >= 0x258) return;

    /* Left-side spawn: +0x320 angle offset + RNG jitter on angle/height */
    localVel = src->vec;
    localVel.vy += 0x320;
    jitter = (func_8009CC3C() - 0x80) * 8;
    localVel.vy += jitter;
    jitter = (func_8009CC3C() - 0x80) * 4;
    localVel.vz += jitter;
    func_800AC0A0(0x13, &localPos, &localVel,
                  SPAWN_FLAG_SIZE_JITTER | SPAWN_FLAG_LIFETIME_JITTER);

    /* Right-side spawn: -0x320 angle offset + RNG jitter on angle/height */
    localVel = src->vec;
    localVel.vy -= 0x320;
    jitter = (func_8009CC3C() - 0x80) * 8;
    localVel.vy += jitter;
    jitter = (func_8009CC3C() - 0x80) * 4;
    localVel.vz += jitter;
    func_800AC0A0(0x13, &localPos, &localVel,
                  SPAWN_FLAG_SIZE_JITTER | SPAWN_FLAG_LIFETIME_JITTER);
}

void func_800BBF0C(SlotEntry *src) {
    SVECTOR localVel;
    VECTOR localPos;
    s32 jitter;
    s16 dx;
    u32 worldCam;

    worldCam = D_800C97F4;
    localPos = src->position;
    dx = D_800C97F4 - src->position.vy;
    localPos.vy = worldCam;
    if (D_800C4D4C <= (func_8009CC3C() + (dx >> 2))) return;
    if (abs(dx) >= 420) return;

    localVel = src->vec;
    localVel.vy += 800;
    jitter = (func_8009CC3C() - 0x80) * 8;
    localVel.vy += jitter;
    localVel.vz += func_8009CC3C() - 0x80;
    func_800AC0A0(0xF, &localPos, &localVel,
        SPAWN_FLAG_SIZE_JITTER | SPAWN_FLAG_LIFETIME_JITTER);

    localVel = src->vec;
    localVel.vy -= 800;
    jitter = (func_8009CC3C() - 0x80) * 8;
    localVel.vy += jitter;
    localVel.vz += func_8009CC3C() - 0x80;
    func_800AC0A0(0xF, &localPos, &localVel,
        SPAWN_FLAG_SIZE_JITTER | SPAWN_FLAG_LIFETIME_JITTER);
}

/**
 * @brief Spawn a mirrored particle pair (type 0x14) gated on a word-angle delta.
 *
 * Sibling of @c func_800BBD74 but with word-scale angle math instead of
 * halfword: computes @c (D_800C97F4 - src->position.vy) >> 4 and
 * rejects the spawn when @c (rnd + delta) >= @c (D_800C4D4C / 2). When
 * the visibility gate opens, emits two particles via @c func_800AC0A0
 * with symmetric ±0x320 angle offsets and RNG jitter on angle/height.
 *
 * @note Purpose uncertain — differs from @c func_800BBD74 in particle type
 *       (0x14 vs 0x13), delta scaling (word >> 4 vs half >> 2), threshold
 *       source (global @c D_800C4D4C/2 vs caller-supplied @c visRange), and
 *       the absence of an absolute-delta bound check.
 *
 * @param src Particle source (position descriptor + velocity template).
 */
void func_800BC09C(SlotEntry *src) {
    SVECTOR localVel;
    VECTOR  localPos;
    s32      jitter;
    s32      threshold;
    u32      worldCam;

    worldCam = D_800C97F4;
    localPos = src->position;
    threshold = D_800C4D4C >> 1;
    localPos.vy = worldCam;
    if ((func_8009CC3C() + ((s32)(D_800C97F4 - src->position.vy) >> 4)) >= threshold) return;

    /* Left-side spawn: +0x320 angle offset + RNG jitter on angle/height */
    localVel = src->vec;
    localVel.vy += 0x320;
    jitter = (func_8009CC3C() - 0x80) * 8;
    localVel.vy += jitter;
    jitter = (func_8009CC3C() - 0x80) * 4;
    localVel.vz += jitter;
    func_800AC0A0(0x14, &localPos, &localVel, 3);

    /* Right-side spawn: -0x320 angle offset + RNG jitter on angle/height */
    localVel = src->vec;
    localVel.vy -= 0x320;
    jitter = (func_8009CC3C() - 0x80) * 8;
    localVel.vy += jitter;
    jitter = (func_8009CC3C() - 0x80) * 4;
    localVel.vz += jitter;
    func_800AC0A0(0x14, &localPos, &localVel, 3);
}


s32 func_800BC218(s32 arg0, VECTOR *arg1, SVECTOR *arg2) {
    SVECTOR localOff;
    SVECTOR offset;
    GlyphQuery query;
    MATRIX rotation;
    AngleSlot screen;
    WorldBlockPolygon *glyph;
    s32 dy;
    s32 angle;
    s32 clamped;
    s16 result;
    u32 key;

    memset(&offset, 0, sizeof(offset));
    offset.vx = (s16)D_800C5C44[arg0 - FUNC_800BC218_KIND_BASE].unk0 >> 1;
    localOff = offset;

    RotMatrix(arg2, &rotation);
    gte_SetRotMatrix(&rotation);
    gte_SetTransVector(arg1);
    gte_ldv0(&localOff);
    gte_mvmva(1, 0, 0, 0, 0);
    gte_stlvnl(&query.pos);

    query.buf.angle = worldPosToCell(&query.pos, &query.buf.proj);
    gte_ldtr(0, 0, 0);
    glyph = glyphAt(&query, &screen);

    gte_SetRotMatrix(&D_800C9838);
    gte_SetTransMatrix(&D_800C9838);

    // An s16 local here compiles differently, so the s32 local takes a cast.
    dy = (s16)(arg1->vy - screen.half);
    if ((dy < 0 ? -dy : dy) >= FUNC_800BC218_DY_LIMIT) {
        result = 0;
    } else {
        key = glyph->groundType | (glyph->textureFlags << 8) | (glyph->walkabilityFlags << 16);
        if (func_800A45D8(key, FUNC_800BC218_GATE_ARG) != 0) {
            angle = ratan2(-dy, localOff.vx);
            clamped = angle >> 1;
            /**
             * The tests read clamped as an s16 but the value kept is the full
             * word. Neither an s16 local nor the plain if/else-if clamp
             * matches the original.
             */
            if ((s16)clamped >= -FUNC_800BC218_ANGLE_LIMIT) {
                if ((s16)clamped > FUNC_800BC218_ANGLE_LIMIT) {
                    clamped = FUNC_800BC218_ANGLE_LIMIT;
                }
            } else {
                clamped = -FUNC_800BC218_ANGLE_LIMIT;
            }
            result = clamped;
        } else {
            result = 0;
        }
    }
    return result;
}


/**
 * @brief Thin wrapper that forwards to func_800BFFEC with no arguments.
 *
 * @note Purpose uncertain — appears to be a dispatch hook into another
 *       subsystem, possibly for resetting or (re)initializing state
 *       owned by func_800BFFEC's module.
 */
void func_800BC44C(void) {
    func_800BFFEC();
}


/**
 * @brief Walk the cmd-stream at @c D_800C96D0 to extract a halfword into @p out.
 *
 * Gated on @c (D_800C4D64->flag & 0x8): returns 0 immediately if the flag
 * is clear. Calls @c func_800AF004(D_800C96D0, 0) to get a pointer into
 * the stream, then interprets each halfword opcode:
 *   - @c 0xFF05 — end of stream; stop.
 *   - @c 0xFF0E — follow a link: jump to @c (D_800C96D0 + stream[1]).
 *   - otherwise — record @c stream[1] into @c *out, set @c found, advance.
 *
 * Returns 1 if any value was recorded, 0 otherwise.
 */
s32 func_800BC46C(u16 *out) {
    ScriptOp *stream;
    s32 found = 0;

    if ((D_800C4D64->textureFlags & POLYGON_TEXTURE_UNK_08) == 0) return 0;

    stream = func_800AF004(D_800C96D0, 0);
    if (stream != 0) {
        while (1) {
            if (stream->op == SCRIPT_OP_CODE_END) break;
            if (stream->op == SCRIPT_OP_CODE_GOTO) {
                stream = (ScriptOp *)(D_800C96D0 + stream->param);
            } else {
                found = 1;
                *out = stream->param;
                stream++;
            }
        }
    }
    return found;
}

/** Copies and negates vector components (rotation variant A). */
void func_800BC51C(VECTOR *src, VECTOR *dst) {
    dst->vx = src->vx;
    dst->vy = -src->vz;
    dst->vz = src->vy;
}

/** Copies and negates vector components (rotation variant B). */
void func_800BC544(VECTOR *src, VECTOR *dst) {
    dst->vx = src->vx;
    dst->vy = src->vz;
    dst->vz = -src->vy;
}



/**
 * @brief Dispatch to @c func_800C2C00 with the current two-word state blob.
 *
 * Packs @c D_800C9718 / @c D_800C9710 into a pair of 8-byte buffers on the
 * caller stack; forwards @p arg1..@p arg3 alongside @c D_800C96CC and the
 * magic @c 0x80122000 command code. The same pointer is passed as @c arg6
 * and @c arg8, with @c 0 as @c arg7 — @c func_800C2C00 reads both slots.
 */
void func_800BC570(D_800D2290_Struct *arg1, D_800D2130_Struct *arg2, s8 *arg3) {
    U64 buf;
    U64 tmp;

    tmp.a = D_800C9718;
    tmp.b = D_800C9710;
    buf = tmp;

    func_800C2C00(arg3, D_800C96CC, PSX_RAM(s32, 0x80122000), arg2, arg1, &buf, 0, &buf);
}

/**
 * @brief Map an @p arg0 slot kind (via @c ConvertModelIdToVehicleId) into a hover/offset value.
 *
 * Runs the arg through @c ConvertModelIdToVehicleId to get an inner code, then returns
 * one of: @c -0x800, @c -0x400, @c 0x400, @c 0x800, or @c 0 based on
 * combined @p arg0 / inner-code membership:
 *   - inner code < 10 → @c -0x800 (too low)
 *   - inner code == 0x80 or @p arg0 in {2, 3} → @c -0x800
 *   - inner code in [0x20, 0x28] or == 0x84 → @c -0x400
 *   - inner code == 0x32 → @c 0x800
 *   - inner code == 0x30 or @p arg0 == 0x4F → @c 0x400
 *   - @p arg0 == 0x50 → @c 0x800
 *   - otherwise → @c 0
 *
 * @note Purpose uncertain — appears to be a UI hover-offset or similar
 *       lookup that shifts display based on slot type.
 */
s32 func_800BC5E0(s32 arg0) {
    s32 v = ConvertModelIdToVehicleId(arg0);

    if ((u32)v < 0xA) return -0x800;
    if (v == 0x80 || arg0 == 2 || arg0 == 3) return -0x800;
    if ((u32)(v - 0x20) < 9 || v == 0x84) return -0x400;
    if (v == 0x32) return 0x800;
    if (v != 0x30 && arg0 != 0x4F) {
        return (arg0 == 0x50) << 11;
    }
    return 0x400;
}

/**
 * @brief Linear scan of @c D_800DBFB8 starting at @p start for a slot whose
 *        @c marker equals @p key.
 *
 * Returns the matching slot index on hit, or -1 on miss / when @p start is
 * already past @c D_800C5B50.
 *
 * @param key Marker byte value to search for.
 * @param start First index to scan.
 * @return Matching slot index, or -1 on no match.
 */
s32 func_800BC688(s32 key, s32 start) {
    s32 i;

    for (i = start; i < D_800C5B50; i++) {
        if (key == D_800DBFB8[i].marker) {
            return i;
        }
    }
    return -1;
}

/* StringTable and D_800C97D4 are declared in world.h. */

/**
 * @brief Copy a null-terminated string from the first offset table to @p dst.
 *
 * Looks up the byte offset for string @p idx in @c table->first, computes the
 * string's address (@c table + offset), and copies the null-terminated bytes
 * into @p dst.
 *
 * @param dst Destination buffer (must have room for the string + null).
 * @param idx Index into @c table->first.
 * @return @p dst (unchanged).
 */
u8 *func_800BC6E8(u8 *dst, s32 idx) {
    StringTable *table = D_800C97D4;
    s32 *offsets = table->first;
    u8 *src = (u8 *)table + offsets[idx];
    s32 i;

    i = 0;
    while ((dst[i] = src[i]) != 0) {
        i++;
    }
    return dst;
}

/**
 * @brief Append the string at @c table->first[idx] to the end of @p dst.
 *
 * Finds the null terminator of the existing @p dst string, then copies the
 * table-indexed string over it. Mirrors the idiom used by @c func_800BCE74.
 */
u8 *func_800BC744(u8 *dst, s32 idx) {
    StringTable *table = D_800C97D4;
    s32 *offsets = table->first;
    u8 *src = (u8 *)table + offsets[idx];
    s32 len;
    s32 i;
    u8 c;
    u8 new_var;

    len = 0;
    if (dst[0] != 0) {
        do {
            len++;
        } while (dst[len] != 0);
    }

    c = src[0];
    dst[len] = c;
    new_var = c != 0;
    i = 0;
    if (c != 0) {
        do {
            len++;
            i++;
            new_var = src[i];
            c = new_var;
            dst[len] = c;
        } while (new_var);
        len--;
    }
    return dst;
}

/**
 * @brief Copy a null-terminated string from the second offset table to @p dst.
 *
 * Variant of @c func_800BC6E8 that indexes @c table->second (the second
 * offset array, starting 0x78 bytes into the blob) instead of @c first.
 */
u8 *func_800BC7D0(u8 *dst, s32 idx) {
    StringTable *table = D_800C97D4;
    u8 *src = (u8 *)table + *(table->second + idx);
    s32 i;

    i = 0;
    while ((dst[i] = src[i]) != 0) {
        i++;
    }
    return dst;
}

/**
 * @brief Append a string from the second offset table to @p dst (strcat variant).
 *
 * Computes the length of the existing null-terminated string in @p dst, looks
 * up the source string at @c table->second[idx], and appends it (including the
 * terminating null) to @p dst.
 *
 * @param dst Destination buffer with an existing null-terminated string.
 * @param idx Index into @c table->second.
 * @return @p dst (unchanged).
 */
u8 *func_800BC82C(u8 *dst, s32 idx) {
    u8 new_var;
    StringTable *table = D_800C97D4;
    u8 *src = (u8 *)table + *(table->second + idx);
    s32 len;
    s32 i;
    u8 c;

    len = 0;
    if (dst[0] != 0) {
        do {
            len++;
        } while (dst[len] != 0);
    }

    c = src[0];
    dst[len] = c;
    new_var = c != 0;
    if (c != 0) {
        i = 0;
        do {
            len++;
            i++;
            new_var = src[i];
            c = new_var;
            dst[len] = c;
        } while (new_var);
    }
    return dst;
}


/**
 * @brief Zero-terminate buf and fill it with a magic spell's display name.
 *
 * Clears the first byte of @p buf before delegating to func_800BC8D8, which
 * resolves the magic name (via getMagicNamePtr) and copies glyphs into @p buf.
 *
 * @param buf Destination string buffer; first byte is zeroed before filling.
 * @param magicId Magic spell ID whose name to look up.
 */
void func_800BC8B8(u8 *buf, s32 magicId) {
    buf[0] = 0;
    func_800BC8D8(buf, magicId);
}

/**
 * @brief Append a magic-name string to @p dst (strcat variant).
 *
 * Looks up the magic name pointer via @c getMagicNamePtr and appends it
 * (including terminating null) to the existing null-terminated string in
 * @p dst.
 *
 * @param dst     Destination buffer with an existing null-terminated string.
 * @param magicId Magic ID to look up via @c getMagicNamePtr.
 * @return @p dst (unchanged).
 */
u8 *func_800BC8D8(u8 *dst, s32 magicId) {
    u8 new_var;
    u8 *src = getMagicNamePtr(magicId);
    s32 len;
    s32 i;
    u8 c;

    len = 0;
    if (dst[0] != 0) {
        do {
            len++;
        } while (dst[len] != 0);
    }

    c = src[0];
    dst[len] = c;
    new_var = c != 0;
    i = 0;
    if (c != 0) {
        do {
            len++;
            i++;
            new_var = src[i];
            c = new_var;
            dst[len] = c;
        } while (new_var);
        len--;
    }
    return dst;
}

/**
 * @brief Append the decimal string of @p num to @p dst.
 *
 * Converts @p num to its decimal digits, looks up the digit-0 character from
 * @c table->first[29] (the game's digit-character base), and appends the
 * digits (most significant first) to the null-terminated string in @p dst.
 * Null-terminates the result.
 *
 * @param dst Destination buffer with an existing null-terminated string.
 * @param num Integer to convert to decimal.
 * @return @p dst (unchanged).
 */
u8 *func_800BC974(u8 *dst, s32 num) {
    StringTable *table = D_800C97D4;
    u8 *digitBase = (u8 *)table + table->first[29];
    u8 digits[8];
    s32 len;
    s32 count;

    len = 0;
    if (dst[0] != 0) {
        do {
            len++;
        } while (dst[len] != 0);
    }

    count = 0;
    if (num != 0) {
        do {
            digits[count++] = num % 10;
            num /= 10;
        } while (num != 0);
    }

    if (count == 0) {
        digits[0] = 0;
        count = 1;
    }

    for (count--; count >= 0; count--, len++) {
        dst[len] = digitBase[0] + digits[count];
    }

    dst[len] = 0;
    return dst;
}


/**
 * @brief Zero-terminate buf and fill it with a name string via func_800BC974.
 *
 * Mirrors func_800BC8B8 but forwards to a different name resolver
 * (func_800BC974 reads from the table referenced by D_800C97D4).
 *
 * @param buf Destination string buffer; first byte is zeroed before filling.
 * @param id Identifier whose name to look up.
 */
void func_800BCA54(u8 *buf, s32 id) {
    buf[0] = 0;
    func_800BC974(buf, id);
}



/**
 * @brief Format a template string with up to four parameter substitutions.
 *
 * Fetches the template at @c D_800C9FE8 index @p idx and walks it character
 * by character. Each byte that isn't an @c 0x0A marker is looked up in the
 * @c D_800C97D4 character table and appended to @p dst. The two-byte sequence
 * @c 0x0A/0xFF terminates the template. When the byte following an @c 0x0A
 * is in the range @c 0x20..0x23, the corresponding parameter
 * (@p p1 / @p p2 / @p p3 / @p p4) is appended via @c strcat.
 *
 * @param dst Destination buffer.
 * @param idx Template index into @c D_800C9FE8.
 * @param p1  Substitution string for marker @c 0x0A @c 0x20.
 * @param p2  Substitution string for marker @c 0x0A @c 0x21.
 * @param p3  Substitution string for marker @c 0x0A @c 0x22.
 * @param p4  Substitution string for marker @c 0x0A @c 0x23.
 * @return @p dst (unchanged).
 */
u8 *func_800BCA74(u8 *dst, s32 idx, u8 *p1, u8 *p2, u8 *p3, u8 *p4) {
    TemplateTable *tpl = D_800C9FE8;
    s32 *toff = (s32 *)tpl;
    u8 *src = (u8 *)tpl + toff[idx];
    s32 i = 0;

    while (src[i] != 0x0A || src[i + 1] != 0xFF) {
        if (src[i] == 0x0A) {
            i++;
            if (src[i] >= 0x20) {
                s32 code = src[i] - 0x20;
                if (code == 0) {
                    if (p1 != NULL) strcat(dst, p1);
                } else if (code == 1) {
                    if (p2 != NULL) strcat(dst, p2);
                } else if (code == 2) {
                    if (p3 != NULL) strcat(dst, p3);
                } else if (code == 3) {
                    if (p4 != NULL) strcat(dst, p4);
                }
            }
        } else {
            u8 c = src[i];
            StringTable *chtable = D_800C97D4;
            s32 *offsets = chtable->first;
            u8 *s = (u8 *)chtable + offsets[c];
            s32 len = 0;
            s32 j;
            u8 ch;
            if (dst[0] != 0) {
                len = 1;
                len--;
                do {
                    len++;
                } while (dst[len] != 0);
            }
            j = 0;
            do {
                ch = s[j];
                dst[len] = s[j];
                if (ch == 0) break;
                len++;
                j++;
            } while (1);
        }
        i++;
    }
    return dst;
}

/**
 * @brief Variant of @c func_800BCA74 that clears @c dst[0] before formatting.
 *
 * Identical to @c func_800BCA74 except it writes @c '\0' to @p dst before
 * walking the template, so the destination starts empty regardless of any
 * prior contents.
 */
u8 *func_800BCC70(u8 *dst, s32 idx, u8 *p1, u8 *p2, u8 *p3, u8 *p4) {
    TemplateTable *tpl;
    s32 *toff;
    u8 *src;
    s32 i = 0;

    dst[0] = 0;
    tpl = D_800C9FE8;
    toff = (s32 *)tpl;
    src = (u8 *)tpl + toff[idx];

    while (src[i] != 0x0A || src[i + 1] != 0xFF) {
        if (src[i] == 0x0A) {
            i++;
            if (src[i] >= 0x20) {
                s32 code = src[i] - 0x20;
                if (code == 0) {
                    if (p1 != NULL) strcat(dst, p1);
                } else if (code == 1) {
                    if (p2 != NULL) strcat(dst, p2);
                } else if (code == 2) {
                    if (p3 != NULL) strcat(dst, p3);
                } else if (code == 3) {
                    if (p4 != NULL) strcat(dst, p4);
                }
            }
        } else {
            u8 c = src[i];
            StringTable *chtable = D_800C97D4;
            s32 *offsets = chtable->first;
            u8 *s = (u8 *)chtable + offsets[c];
            s32 len = 0;
            s32 j;
            u8 ch;
            if (dst[0] != 0) {
                len = 1;
                len--;
                do {
                    len++;
                } while (dst[len] != 0);
            }
            j = 0;
            do {
                ch = s[j];
                dst[len] = s[j];
                if (ch == 0) break;
                len++;
                j++;
            } while (1);
        }
        i++;
    }
    return dst;
}


/**
 * @brief Append an item name to @p dst (strcat variant).
 *
 * Looks up the item name via @c getItemName and appends it (including the
 * terminating null) to the existing null-terminated string in @p dst.
 *
 * @param dst    Destination buffer with an existing null-terminated string.
 * @param itemId Item ID passed to @c getItemName.
 * @return @p dst (unchanged).
 */
u8 *func_800BCE74(u8 *dst, s32 itemId) {
    u8 new_var;
    u8 *src = getItemName(itemId);
    s32 len;
    s32 i;
    u8 c;

    len = 0;
    if (dst[0] != 0) {
        do {
            len++;
        } while (dst[len] != 0);
    }

    c = src[0];
    dst[len] = c;
    new_var = c != 0;
    i = 0;
    if (c != 0) {
        do {
            len++;
            i++;
            new_var = src[i];
            c = new_var;
            dst[len] = c;
        } while (new_var);
        len--;
    }
    return dst;
}


/**
 * @brief Zero-terminate buf and fill it with an item name via func_800BCE74.
 *
 * Mirrors func_800BC8B8 / func_800BCA54 but targets the item-name resolver
 * (func_800BCE74 dispatches to getItemName internally).
 *
 * @param buf Destination string buffer; first byte is zeroed before filling.
 * @param statId Item whose name to look up.
 */
void func_800BCF10(u8 *buf, s32 statId) {
    buf[0] = 0;
    func_800BCE74(buf, statId);
}


/**
 * @brief Convert a 16-bit angle into a Vec3 position on a 128x48 tile grid.
 *
 * Treats @p angle as a signed 16-bit value and splits it into a section
 * index (angle / 128) and an offset within the section (angle % 128).
 * Writes the resulting world-space coordinates to @p out:
 *   - @c x = (offset - 0x40) * 2048     (centered, shifted by 11 bits)
 *   - @c z = (0x30 - section) * 2048
 *   - @c y = 0                          (flat on the XZ plane)
 *
 * Returns silently when @p out is NULL.
 *
 * @note @c angle is declared s32 (not s16) and the @c section=angle prelude
 *       is deliberate — it steers gcc's register allocation to match the
 *       target's @c v1/@c a0 pattern.
 *
 * @param angle s16-style angle (low 16 bits are significant).
 * @param out Output position vector; no-op when NULL.
 */
void func_800BCF30(s32 angle, Vec3 *out) {
    s32 section;
    s32 a;
    s16 offset;
    section = angle;
    if (out != 0) {
        a = (s16)section;
        section = a / 128;
        offset = a - section * 128;
        out->x = (offset - 0x40) << 11;
        out->z = (0x30 - section) << 11;
        out->y = 0;
    }
}



/**
 * @brief Look up an (id, param) pair in a scattered multi-subtable index.
 *
 * Uses the 5-bit scatter key at @c D_800D23D8.unk68 to select up to 4 sub-ranges
 * from @c D_800C5D70. For each non-negative sub-range index, searches the
 * corresponding entry pool for a matching (id, param) pair.
 *
 * @param id Entry id to match (compared as halfword).
 * @param param Entry param byte to match.
 * @return Entry index (offset from pool base, divided by entry stride) on match,
 *         or -1 if no matching entry was found in any scanned sub-range.
 */
s32 func_800BCF84(s32 id, s32 param) {
    s8 *scatter = D_800C5D70[D_800D23D8.unk68 & 0x1F].ranges;
    LookupBlob *blob = D_800C96F8;
    u8 *pool_base;
    u8 *entry_base = (u8 *)blob + blob->entry_base_off;
    s32 i;
    s32 t;
    LookupEntry *e;
    LookupEntry *e_end;

    pool_base = (u8 *)blob;
    for (i = 0; i < 4; i++) {
        t = scatter[i];
        if (t < 0) break;
        e = (LookupEntry *)(pool_base + (&blob->ranges[t])->start_off);
        e_end = (LookupEntry *)(pool_base + (&blob->ranges[t])->end_off);
        while (e < e_end) {
            if (id == e->id && param == e->param) {
                return ((u8 *)e - entry_base) >> 2;
            }
            e++;
        }
    }
    return -1;
}


/** Checks if a counter has reached threshold 0xBB8. */
s32 func_800BD040(s32 unused) {
    return g_gameState.mainData.party.gil >= 0xBB8;
}

/**
 * @brief Subtract a clamped value from the HP-like counter at g_gameState+0xB0C.
 */
s32 func_800BD058(s32 amount) {
    s32 base = (s32)&g_gameState;
    s32 max;

    if (amount >= 0) {
        max = *(s32 *)(base + 0xB0C);
        if ((u32)max < (u32)amount) {
            amount = max;
        }
    } else {
        amount = 0;
    }
    *(s32 *)(base + 0xB0C) = *(s32 *)(base + 0xB0C) - amount;
    return amount;
}



/**
 * @brief Test if a candidate slot fits the current polygon and insert it.
 *
 * Rejects the slot early when its @c angle is more than 0xC8 away from the
 * world camera @p worldAngle. Then requires both cmd-tag checks (against
 * @p arg1 and @c D_800C4D38) to pass via @c func_800A4670. On all checks
 * passing, dispatches @c ConvertModelIdToVehicleId on the slot's marker and forwards
 * the result to @c func_800A358C for insertion. Returns 1 when insertion
 * reports "not already present" (negative), 0 otherwise.
 *
 * @note Purpose uncertain — the return semantic is inverted from the
 * surrounding early-exit 0s, suggesting @c func_800A358C returns a
 * negative sentinel for "new".
 *
 * @param slot Candidate slot entry (read-only in this function).
 * @param arg1 First tag selector passed to the cmd check.
 * @param poly World block polygon.
 * @param worldAngle Current world camera angle for proximity test.
 * @return 1 if the slot was newly inserted, 0 otherwise or on rejection.
 */
s32 func_800BD09C(SlotEntry *slot, s32 arg1, WorldBlockPolygon *poly, s32 worldAngle) {
    s32 delta = slot->position.vy - worldAngle;
    s32 insertResult;
    s32 trigger;

    if (delta > 0) {
        if (delta >= 0xC8) return 0;
    } else if (worldAngle - slot->position.vy >= 0xC8) {
        return 0;
    }

    trigger = 1;
    if (func_800A4670(poly->groundType | (poly->textureFlags << 8) | (poly->walkabilityFlags << 16), arg1) == 0) {
        return 0;
    }
    if (func_800A4670(poly->groundType | (poly->textureFlags << 8) | (poly->walkabilityFlags << 16), D_800C4D38) == 0) {
        if (trigger) return 0;
    }
    insertResult = func_800A358C(ConvertModelIdToVehicleId(slot->marker), &slot->position, &slot->vec, trigger);
    if (insertResult < 0) return trigger;
    return 0;
}



/**
 * @brief Initialize scene-relative state from the template at @c D_800DD680 et al.
 *
 * No-op when the @c D_800C4DC8 flag is zero. Otherwise copies:
 *   - @c D_800DD698 → @c D_800C4D38 (primary cmd byte)
 *   - @c D_800DD680.vx → @c D_800C9868.vx
 *   - @c D_800DD680.vy → @c D_800C9868.vz  (Y/Z swap for PS1 coord system)
 *   - -@c D_800DD680.vz → @c D_800C9868.vy (Z negated)
 *   - @c D_800DD690[0..8] → @c D_800C9770[1] (the rotation slot)
 *   - @c D_800DD69C → @c D_800C4D3C (secondary cmd byte)
 * and calls @c worldPosToCell with the source vector and @c D_800C9770 buffer.
 */
void func_800BD180(void) {
    if (D_800C4DC8 != 0) {
        D_800C4D38 = D_800DD698;
        D_800C9868.vx = D_800DD680.vx;
        D_800C9868.vz = D_800DD680.vy;
        D_800C9868.vy = -D_800DD680.vz;
        worldPosToCell(&D_800DD680, D_800C9770);
        memcpy(&D_800C9770[1], D_800DD690, 8);
        D_800C4D3C = D_800DD69C;
    }
}

/**
 * @brief Arm scene state: stash source data into @c D_800DD680.. for later apply.
 *
 * Counterpart to @c func_800BD180. Sets the "armed" flag at @c D_800C4DC8,
 * copies the caller's 16-byte vector block into @c D_800DD680, the 8-byte
 * rotation blob into @c D_800DD690 (unaligned), and the two cmd bytes into
 * @c D_800DD698 / @c D_800DD69C. @c func_800BD180 consumes this state on
 * its next call.
 *
 * @param src 16-byte vector block (@c x, @c y, @c z, @c pad0C).
 * @param rot 8-byte rotation blob (caller may pass an unaligned address).
 * @param cmd Primary cmd byte, stored at @c D_800DD698.
 * @param cmd2 Secondary cmd byte, stored at @c D_800DD69C.
 */
void func_800BD22C(VECTOR *src, u8 *rot, s32 cmd, s32 cmd2) {
    D_800C4DC8 = 1;
    D_800DD698 = cmd;
    D_800DD680 = *src;
    memcpy(D_800DD690, rot, 8);
    D_800DD69C = cmd2;
}



/**
 * @brief Compute two coarse-angle outputs for the current active slot.
 *
 * Looks up the active slot index at @c D_800C5C2C; returns 0 if no slot
 * is active (index < 0). Otherwise converts the slot's (x, -z) pair to an
 * angle via @c func_800A5DC8, then splits the s16 result into a "fine"
 * (mod 128, doubled) and "coarse" (div 128, doubled) halfword output.
 * Either output pointer may be NULL to skip that write.
 *
 * @param outLow  Destination for the fine angle component (may be NULL).
 * @param outHigh Destination for the coarse angle component (may be NULL).
 * @return 1 when the slot is active, 0 otherwise.
 */
s32 func_800BD2A0(s16 *outLow, s16 *outHigh) {
    s32 slotIdx = D_800C5C2C;
    s32 vec[3];
    s32 angle;
    s16 s16angle;
    s32 result = 0;

    if (slotIdx >= 0) {
        SlotEntry *slot = &D_800DBFB8[slotIdx];
        s32 *vp;
        vec[0] = slot->position.vx;
        vp = vec;
        vp[1] = -slot->position.vz;
        vp[2] = slot->position.vy;
        angle = func_800A5DC8(vec[0], vec[1]);

        s16angle = (s16)angle;
        if (outLow != 0) {
            s16angle = (s16)angle;
            *outLow = (s16angle % 128) << 1;
        }
        if (outHigh != 0) {
            *outHigh = (s16angle / 128) << 1;
        }
        result = 1;
    }
    return result;
}


/**
 * @brief Twin of @c func_800BD2A0 that reads the secondary slot index.
 *
 * Identical logic to @c func_800BD2A0 except the slot index is sourced
 * from @c D_800C5C28 (vs @c D_800C5C2C). Used for the companion slot in
 * the dual-slot tracking scheme.
 *
 * @param outLow  Destination for the fine angle component (may be NULL).
 * @param outHigh Destination for the coarse angle component (may be NULL).
 * @return 1 when the slot is active, 0 otherwise.
 */
s32 func_800BD380(s16 *outLow, s16 *outHigh) {
    s32 slotIdx = D_800C5C28;
    s32 vec[3];
    s32 angle;
    s16 s16angle;
    s32 result = 0;

    if (slotIdx >= 0) {
        SlotEntry *slot = &D_800DBFB8[slotIdx];
        s32 *vp;
        vec[0] = slot->position.vx;
        vp = vec;
        vp[1] = -slot->position.vz;
        vp[2] = slot->position.vy;
        angle = func_800A5DC8(vec[0], vec[1]);

        s16angle = (s16)angle;
        if (outLow != 0) {
            s16angle = (s16)angle;
            *outLow = (s16angle % 128) << 1;
        }
        if (outHigh != 0) {
            *outHigh = (s16angle / 128) << 1;
        }
        result = 1;
    }
    return result;
}


/**
 * @brief Third variant of the slot angle splitter, sourcing @c D_800C5C24.
 *
 * Same logic as @c func_800BD2A0 / @c func_800BD380 but reads the slot
 * index from @c D_800C5C24.
 */
s32 func_800BD460(s16 *outLow, s16 *outHigh) {
    s32 slotIdx = D_800C5C24;
    s32 vec[3];
    s32 angle;
    s16 s16angle;
    s32 result = 0;

    if (slotIdx >= 0) {
        SlotEntry *slot = &D_800DBFB8[slotIdx];
        s32 *vp;
        vec[0] = slot->position.vx;
        vp = vec;
        vp[1] = -slot->position.vz;
        vp[2] = slot->position.vy;
        angle = func_800A5DC8(vec[0], vec[1]);

        s16angle = (s16)angle;
        if (outLow != 0) {
            s16angle = (s16)angle;
            *outLow = (s16angle % 128) << 1;
        }
        if (outHigh != 0) {
            *outHigh = (s16angle / 128) << 1;
        }
        result = 1;
    }
    return result;
}


/**
 * @brief Populate @c field46 from one of two selector tables based on mode.
 *
 * When @c D_800C971C is non-zero, picks from a 4-entry "zone" table using
 * @c (sel69 & 3); otherwise picks from a 5-entry table using
 * @c (sel68 & 0x1F). The final post-pass ORs in 0x40 when the matching
 * @c flag66 bit is set (0x10 in mode A, 0x08 in mode B). Entries outside
 * the covered range leave @c field46 untouched.
 *
 * @note The 5-case switch emits @c jtbl_80098770 at overlay offset 0x770
 *       (mid-rodata between @c we_dispatch and @c we_dispatch2 subsegments
 *       — see @c world.ovl.yaml).
 */
void func_800BD540(Entity *e) {
    if (D_800C971C != 0) {
        switch (e->sel69 & 3) {
            case 0: e->field46 = 0x3F;  break;
            case 1: e->field46 = 0x23E; break;
            case 2: e->field46 = 0x3E;  break;
        }
        if ((e->flag66 & 0x10) != 0) {
            e->field46 |= 0x40;
        }
    } else {
        switch (e->sel68 & 0x1F) {
            case 0: e->field46 = 0x11D; break;
            case 1: e->field46 = 0x10D; break;
            case 2: e->field46 = 0x101; break;
            case 3: e->field46 = 0x100; break;
            case 4: e->field46 = 0x180; break;
        }
        if ((e->flag66 & 0x8) != 0) {
            e->field46 |= 0x40;
        }
    }
}


/**
 * @brief Classify a @c ActorRecord against an expected @p kind.
 *
 * Returns a small result code:
 *   - -1: @p kind is 0xFF, mismatch, or out-of-zone.
 *   - For @p kind == 0: 0 when @c unk1F == 1; 1 when @c flag1E == -1 && @c unk1F == 0.
 *   - For @p kind == 1: 2 when @c unk1F == 1.
 *   - Any other @p kind: -1.
 *
 * The @c byte3 "zone" byte must be 1 or 2 for any non-default return.
 */
s32 func_800BD640(u8 kind, ActorRecord *t) {
    s32 result = -1;

    if (kind == 0xFF) {
        return -1;
    }
    if (kind == 0) {
        if ((t->unk03 - 1) < 2U) {
            s32 tmp = t->unk1F;
            if (tmp == 1) {
                result = 0;
            } else if (t->flag1E == -1 && tmp == 0) {
                result = 1;
            }
        }
    } else if (kind == 1) {
        if ((t->unk03 - 1) < 2U && t->unk1F == 1) {
            result = 2;
        }
    }
    return result;
}
