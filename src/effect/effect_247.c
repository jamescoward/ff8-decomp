/**
 * @file effect_247.c
 * @brief BGH251F2 Death
 */
#include "common.h"
#include "effect/effect_247.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801F0888_FLAG_80 0x80

#define D_801F0888_VALUE_FF 0xFF

void func_801AD604(void);

void func_801AD3B8(void);

void func_801AB36C(void);

void func_801AD9D4(void);

s32 func_801AC3F8(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801F16C4;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A008C);

static void func_801A00DC(void) {
    D_801F07E4->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AE838;
    s32 i;


    for (i = 0; i < D_801AE838_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801F0888;

search:
    val = list[i];
    if (val == D_801F0888_VALUE_FF) {
        return;
    }
    if ((val & ~D_801F0888_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801F0888_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_801A114C(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801F0888;

loop:
    val = list[i];
    if (val == 0xFF) {
        list[i] = arg0;
        return;
    }
    if ((val & 0x7F) == arg0) {
        return;
    }
    i++;
    goto loop;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801F07E4->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801F07E4->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801F07EC_Struct *p = D_801F07EC;
    RECT *rect = D_801F1448;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801F07E4->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801F07E4->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A321C);

void func_801A3410(void) {
    D_801F07F8_Struct *temp = D_801F07F8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801F07F8_Struct *temp = D_801F07F8;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A387C);

void func_801A3978(void) {
    D_801F07F8_Struct *temp = D_801F07F8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A39A0(void) {
}

void func_801A39A8(void) {
}

void func_801A39B0(void) {
}

void func_801A39B8(void) {
}

void func_801A39C0(void) {
}

void func_801A39C8(void) {
}

void func_801A39D0(void) {
}

void func_801A39D8(void) {
}

void func_801A39E0(void) {
}

void func_801A39E8(void) {
}

void func_801A39F0(void) {
}

void func_801A39F8(void) {
}

void func_801A3A00(void) {
}

void func_801A3A08(void) {
}

void func_801A3A10(void) {
}

void func_801A3A18(void) {
}

void func_801A3A20(void) {
}

void func_801A3A28(void) {
}

void func_801A3A30(void) {
}

void func_801A3A38(void) {
}

void func_801A3A40(void) {
}

void func_801A3A48(void) {
}

void func_801A3A50(void) {
}

void func_801A3A58(void) {
}

void func_801A3A60(void) {
}

void func_801A3A68(void) {
}

void func_801A3A70(void) {
}

void func_801A3A78(void) {
    D_801F07FC += 4;
}

void func_801A3A90(void) {
}

void func_801A3A98(void) {
}

void func_801A3AA0(void) {
}

void func_801A3AA8(void) {
}

void func_801A3AB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A3AB8);

void func_801A3F58(void) {
}

void func_801A3F60(void) {
}

void func_801A3F68(void) {
}

void func_801A3F70(void) {
}

void func_801A3F78(void) {
}

void func_801A3F80(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A3F88);

void func_801A3FEC(void) {
}

void func_801A3FF4(void) {
}

void func_801A3FFC(void) {
}

void func_801A4004(void) {
}

void func_801A400C(void) {
}

void func_801A4014(void) {
}

void func_801A401C(void) {
}

void func_801A4024(void) {
}

void func_801A402C(void) {
}

void func_801A4034(void) {
}

void func_801A403C(void) {
}

void func_801A4044(void) {
}

void func_801A404C(void) {
}

void func_801A4054(void) {
}

void func_801A405C(void) {
}

void func_801A4064(void) {
}

void func_801A406C(void) {
}

void func_801A4074(void) {
}

void func_801A407C(void) {
}

void func_801A4084(void) {
}

void func_801A408C(void) {
}

void func_801A4094(void) {
}

void func_801A409C(void) {
}

void func_801A40A4(void) {
}

void func_801A40AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A40B4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A40F8);

void func_801A4300(void) {
}

void func_801A4308(void) {
}

void func_801A4310(void) {
}

void func_801A4318(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A4320);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A4368);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A43B0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A4438);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A451C);

void func_801A45A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A45AC);

void func_801A4E68(void) {
}

void func_801A4E70(void) {
}

void func_801A4E78(void) {
}

void func_801A4E80(void) {
}

void func_801A4E88(void) {
}

void func_801A4E90(void) {
}

void func_801A4E98(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A4EA0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A5064);

void func_801A5238(void) {
}

void func_801A5240(void) {
}

void func_801A5248(void) {
}

void func_801A5250(void) {
}

void func_801A5258(void) {
}

void func_801A5260(void) {
}

void func_801A5268(void) {
}

void func_801A5270(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A5278);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A5458);

void func_801A563C(void) {
}

void func_801A5644(void) {
}

void func_801A564C(void) {
}

void func_801A5654(void) {
}

void func_801A565C(void) {
}

void func_801A5664(void) {
}

void func_801A566C(void) {
}

void func_801A5674(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A567C);

void func_801A573C(void) {
}

void func_801A5744(void) {
}

void func_801A574C(void) {
}

void func_801A5754(void) {
}

void func_801A575C(void) {
}

void func_801A5764(void) {
}

void func_801A576C(void) {
}

void func_801A5774(void) {
}

void func_801A577C(void) {
}

void func_801A5784(void) {
}

void func_801A578C(void) {
}

void func_801A5794(void) {
}

void func_801A579C(void) {
}

void func_801A57A4(void) {
}

void func_801A57AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A57B4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A57F0);

void func_801A5898(void) {
}

void func_801A58A0(void) {
}

void func_801A58A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A58B0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A596C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A5A20);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A5AD8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A5CB4);

void func_801A6018(void) {
}

void func_801A6020(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6028);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A60D4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A628C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6738);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6788);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A684C);

void func_801A6A00(void) {
    D_801F07DC_Struct_Unk44 *unk44;

    unk44 = D_801F07DC->unk44;
    unk44->unk0 = 0;
    D_801F07FC = NULL;
    D_801F07E0->unk3E = D_801F07DC->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A6A38(void) {
    D_801F07E0->unk3E = (D_801F07E0->unk4A >> 8) << 7;
    D_801F07FC++;
}

void func_801A6A64(void) {

    D_801F07FC = (s16 *)((u8 *)D_801F07FC + D_801F07FC[1]);
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6A84);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6AE8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6BAC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6CE4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6D60);

void func_801A6E08(void) {
    D_801F07DC->unk44->unk37 = 2;
    D_801F07FC++;
}

void func_801A6E38(void) {
    D_801F07DC->unk44->unk37 = 3;
    D_801F07F8->unkB6 = D_801F07FC[1];
    D_801F07FC += 2;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6E70);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6F10);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6F64);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A6FB8);

void func_801A7030(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801F07FC[1] < value) {
        D_801F07FC += 3;
    } else {
        // The offset is in bytes.
        value = D_801F07FC[2];
        D_801F07FC = (s16 *)((u8 *)D_801F07FC + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A708C);

void func_801A7120(void) {
    D_801F07DC->unk44->unk34 = 0x7F80;
    D_801F07FC++;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7148);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7218);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7298);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7358);

void func_801A73EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A73F4);

void func_801A75AC(void) {
    D_801F07FC++;
}

void func_801A75C4(void) {

    D_801F07FC = (s16 *)((u8 *)D_801F07FC + D_801F07FC[1]);
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A75E4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A764C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A76A8);

void func_801A76E8(void) {
    D_801F07FC += 2;
}

void func_801A7700(void) {
    D_801F07FC += 2;
}

void func_801A7718(void) {
    s32 value = D_801F07FC[2];

    ((D_801F07EC_Struct *)((u8 *)D_801F07EC + D_801F07FC[1]))->unk14 = value;
    D_801F07FC += 3;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A774C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A77AC);

void func_801A780C(void) {
    D_801F07F8->unk12 = D_801F07FC[1];
    D_801F07FC += 2;
}

void func_801A7830(void) {
    D_801F07F8->unk12 = D_801F07FC[1] + D_801F07F8->unk1B;
    D_801F07FC += 2;
}

void func_801A785C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801F07FC[1] < value) {
        D_801F07FC += 3;
    } else {
        // The offset is in bytes.
        value = D_801F07FC[2];
        D_801F07FC = (s16 *)((u8 *)D_801F07FC + value);
    }
}

void func_801A78B8(void) {
}

void func_801A78C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A78C8);

void func_801A7970(void) {
    D_801F07FC++;
}

void func_801A7988(void) {
    D_801F07F4->unk6 = D_801F07FC[1];
    D_801F07FC += 2;
}

void func_801A79B8(void) {
    D_801F07F8->unk48 = D_801F07FC[1];
    D_801F07FC += 2;
}

void func_801A79DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A79E4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7A4C);

void func_801A7AAC(void) {
}

void func_801A7AB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7ABC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7BFC);

void func_801A7CF0(void) {
    s16 *p = D_801F07FC;
    s32 value = p[1];

    p += 2;
    D_801F07FC = p;
    value <<= 16;
    D_801F07E4->unk74 = D_801F07E4->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7D20);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7E20);

void func_801A7EC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7ECC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A7F48);

void func_801A80FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8104);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8368);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A83B0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8418);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8454);

void func_801A861C(void) {
    D_801F16C4 = 0;
}

void func_801A8628(void) {
    // The script holds a single byte at this position.
    D_801F07E4->unkA2 = ((u8 *)D_801F07FC)[2];
    D_801F07FC += 2;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8658);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A86C8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8728);

void func_801A87A0(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801F07FC++;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A87C4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8884);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8920);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8998);

void func_801A89F8(void) {
    D_801F07FC += 2;
}

void func_801A8A10(void) {
    D_801F07FC += 3;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8A28);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8AB4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8B28);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8C38);

void func_801A8CB4(void) {
}

void func_801A8CBC(void) {
}

void func_801A8CC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8CCC);

static void func_801A8DDC(void) {
    s32 value = D_801F07F8->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801F07FC[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801F07E0->unk4A >> 12) {
    case 5:
        if (value & mask) {
            break;
        }
        goto set_unk3E;
    case 4:
        if (value & mask) {
            goto set_unk3E;
        }
        break;
    case 3:
        if (value & mask) {
            goto skip;
        }
        goto jump;
    case 2:
        if (value & mask) {
            goto jump;
        }
        goto skip;
    case 1:
        mask = ~mask;
        value &= mask;
        D_801F07F8->unk4A = value;
        break;
    default:
        value |= mask;
        D_801F07F8->unk4A = value;
        break;
    jump:
        value = D_801F07FC[2];
        D_801F07FC = (s16 *)((u8 *)D_801F07FC + value);
        return;
    skip:
        D_801F07FC += 3;
        return;
    set_unk3E:
        D_801F07E0->unk3E = D_801F07F8->unkC8;
        return;
    }
    D_801F07FC += 2;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8EF8);

void func_801A8FA4(void) {
    D_801F07FC += 2;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A8FBC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9010);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9064);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A90EC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9158);

void func_801A91B8(void) {
}

void func_801A91C0(void) {
    D_801F07FC++;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A91D8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A924C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A92CC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9720);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9818);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9898);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9938);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9988);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9A98);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9BA8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9C64);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9D0C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9DB4);

void func_801A9E48(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9E50);

void func_801A9EC8(void) {
}

void func_801A9ED0(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9ED8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801A9F20);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA018);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA114);

void func_801AA1F8(void) {
}

void func_801AA200(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA208);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA3DC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA5F8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA640);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA790);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA8B4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AA994);

void func_801AAA48(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AAA50);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AAC08);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AAC84);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AAD2C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AADE0);

void func_801AAE3C(void) {
    s32 value = D_801F07FC[1];

    D_801F07FC++;
    D_801F07F8->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AAE60);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB070);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB0B0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB160);

void func_801AB1A8(void) {
}

void func_801AB1B0(void) {
    s32 index = D_801F07DC->unkF0;

    D_801F07F8->unkC[index] = 0;
    D_801F07F8->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB1DC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB25C);

void func_801AB364(void) {
}

void func_801AB36C(void) {
    func_801A17B8(D_801F07FC[1]);
    D_801F07F8->unk1E = 1;
    D_801F07FC += 2;
}

void func_801AB3C0(void) {
    func_801AB36C();
    D_801F07F8->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB3EC);

void func_801AB434(void) {
    func_801AB36C();
    D_801F07F8->unk1E = D_801F07E0->unk4A >> 12;
}

void func_801AB46C(void) {
    func_801AB36C();
    D_801F07F8->unk1E = 9;
}

void func_801AB498(void) {
    func_801AB36C();
    D_801F07F8->unk1C = 5;
}

void func_801AB4C4(void) {
    func_801AB36C();
    D_801F07F8->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB4F0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB530);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB590);

void func_801AB5D4(void) {
    D_801F07F8->unkCA |= D_801F07F8_STRUCT_UNKCA_FLAG_8000;
    D_801F07FC++;
}

void func_801AB5FC(void) {
    D_801F07F8->unkCA &= ~D_801F07F8_STRUCT_UNKCA_FLAG_8000;
    D_801F07FC++;
}

void func_801AB624(void) {
    func_801A10EC(D_801F07E0->unk42);
    D_801F07FC++;
}

void func_801AB660(void) {
    func_801A10EC(D_801F07E0->unk42);
    D_801F07FC++;
}

void func_801AB69C(void) {
    func_801A114C(D_801F07E0->unk42);
    D_801F07FC++;
}

void func_801AB6D8(void) {
    D_801F07F8->unkCA = D_801F07FC[1];
    D_801F07FC += 2;
}

void func_801AB6FC(void) {
}

void func_801AB704(void) {
}

void func_801AB70C(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB714);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB7C0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB8A0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AB92C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ABA50);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ABB2C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ABBC0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ABC08);

void func_801ABD80(void) {
}

void func_801ABD88(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ABD90);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ABE78);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ABF40);

void func_801ABFCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ABFD4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC040);

static void func_801AC18C(s32 arg0) {
    func_801AC3F8(arg0);
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC1AC);

void func_801AC21C(void) {
    D_801F07FC += 4;
}

void func_801AC234(void) {
    D_801F07FC += 3;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC24C);

void func_801AC264(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC26C);

void func_801AC314(void) {
    D_801F07F8->unk92 = D_801F07FC[1];
    D_801F07F8->unk9A = D_801F07FC[2];
    D_801F07FC += 3;
}

void func_801AC344(void) {
}

void func_801AC34C(void) {
}

void func_801AC354(void) {
}

void func_801AC35C(void) {
}

void func_801AC364(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC36C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC3F8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC498);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC51C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC5F0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC6A8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC75C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC830);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC910);

void func_801AC9A0(void) {
    D_801F07FC += 2;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AC9B8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ACAB0);

void func_801ACB6C(void) {
    s32 value = D_801F07FC[1];

    D_801F07FC += 2;
    D_801F07F8->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ACB90);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ACCD4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ACDB0);

void func_801ACE7C(void) {
}

void func_801ACE84(void) {
}

void func_801ACE8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ACE94);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ACF1C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD038);

void func_801AD3A8(void) {
}

void func_801AD3B0(void) {
}

void func_801AD3B8(void) {
    D_801F07F8->unkBC = NULL;
    D_801F07F8->unkCC &= 0x2FFFFFF;
    D_801F07F8->unkD8 = func_801A16FC(D_801F07FC[1]);
    func_801A1188(1);
    D_801F07FC += 2;
}

void func_801AD434(void) {
    func_801AD3B8();
    D_801F07F8->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD460);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD4A8);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD540);

void func_801AD5C8(void) {
    D_801F07F8->unkBC = D_801F07FC + 1;
    D_801F07FC += 4;
}

void func_801AD5EC(void) {
}

void func_801AD5F4(void) {
}

void func_801AD5FC(void) {
}

void func_801AD604(void) {
    D_801F07F8_Struct *temp;

    D_801F07F8->unkB8 = D_801F07FC[1];
    func_801A1188(2);
    temp = D_801F07F8;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801F07FC += 2;
}

void func_801AD66C(void) {
    func_801AD604();
    D_801F07F8->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD698);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD710);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD7D8);

void func_801AD8A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD8AC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD8EC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD954);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD9BC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AD9D4);

void func_801ADC00(void) {
    D_801F07F4->unk0 = 1;
    func_801AD9D4();
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ADC2C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ADD3C);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ADDA0);

void func_801ADE14(void) {
    s32 *unk8 = &D_801F07F4->unk8; // a D_801F07F4_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801F07F4->unk0 = 0;
    D_801F07EC->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ADE34);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801ADF40);

void func_801AE138(void) {
    D_801F07E0->unk3E = (D_801F07E0->unk4A >> 9) << 7;
    D_801F07FC++;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE164);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE260);

void func_801AE2C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE2CC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE324);

void func_801AE37C(void) {
    D_801F07FC += 2;
}

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE394);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE3EC);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE460);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE4B0);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE4F4);

INCLUDE_ASM("asm/ovl/effect_247/nonmatchings/effect_247", func_801AE6E4);
