/**
 * @file effect_248.c
 * @brief Soldier Entrance After BGH251F2 Death
 */
#include "common.h"
#include "effect/effect_248.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801C8D7C_FLAG_80 0x80

#define D_801C8D7C_VALUE_FF 0xFF

void func_801AD018(void);

void func_801ACCE4(void);

void func_801AAC98(void);

void func_801AD3E8(void);

s32 func_801ABD24(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801C9BB8;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A008C);

static void func_801A00DC(void) {
    D_801C8CD8->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AE1F4;
    s32 i;


    for (i = 0; i < D_801AE1F4_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C8D7C;

search:
    val = list[i];
    if (val == D_801C8D7C_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C8D7C_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C8D7C_VALUE_FF) {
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
    list = D_801C8D7C;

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

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801C8CD8->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C8CD8->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801C8CE0_Struct *p = D_801C8CE0;
    RECT *rect = D_801C993C;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801C8CD8->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C8CD8->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A321C);

void func_801A3410(void) {
    D_801C8CEC_Struct *temp = D_801C8CEC;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801C8CEC_Struct *temp = D_801C8CEC;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A387C);

void func_801A3978(void) {
    D_801C8CEC_Struct *temp = D_801C8CEC;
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
    D_801C8CF0 += 4;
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

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A3AB8);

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

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A3F88);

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

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A40B4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A40F8);

void func_801A4300(void) {
}

void func_801A4308(void) {
}

void func_801A4310(void) {
}

void func_801A4318(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A4320);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A4368);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A43B0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A4438);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A451C);

void func_801A45A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A45AC);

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

void func_801A4EA0(void) {
}

void func_801A4EA8(void) {
}

void func_801A4EB0(void) {
}

void func_801A4EB8(void) {
}

void func_801A4EC0(void) {
}

void func_801A4EC8(void) {
}

void func_801A4ED0(void) {
}

void func_801A4ED8(void) {
}

void func_801A4EE0(void) {
}

void func_801A4EE8(void) {
}

void func_801A4EF0(void) {
}

void func_801A4EF8(void) {
}

void func_801A4F00(void) {
}

void func_801A4F08(void) {
}

void func_801A4F10(void) {
}

void func_801A4F18(void) {
}

void func_801A4F20(void) {
}

void func_801A4F28(void) {
}

void func_801A4F30(void) {
}

void func_801A4F38(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A4F40);

void func_801A5000(void) {
}

void func_801A5008(void) {
}

void func_801A5010(void) {
}

void func_801A5018(void) {
}

void func_801A5020(void) {
}

void func_801A5028(void) {
}

void func_801A5030(void) {
}

void func_801A5038(void) {
}

void func_801A5040(void) {
}

void func_801A5048(void) {
}

void func_801A5050(void) {
}

void func_801A5058(void) {
}

void func_801A5060(void) {
}

void func_801A5068(void) {
}

void func_801A5070(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A5078);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A50B4);

void func_801A515C(void) {
}

void func_801A5164(void) {
}

void func_801A516C(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A5174);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A5230);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A52E4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A539C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A5578);

void func_801A58DC(void) {
}

void func_801A58E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A58EC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A5998);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A5B50);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A5FFC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A604C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6110);

void func_801A62C4(void) {
    D_801C8CD0_Struct_Unk44 *unk44;

    unk44 = D_801C8CD0->unk44;
    unk44->unk0 = 0;
    D_801C8CF0 = NULL;
    D_801C8CD4->unk3E = D_801C8CD0->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A62FC(void) {
    D_801C8CD4->unk3E = (D_801C8CD4->unk4A >> 8) << 7;
    D_801C8CF0++;
}

void func_801A6328(void) {

    D_801C8CF0 = (s16 *)((u8 *)D_801C8CF0 + D_801C8CF0[1]);
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6348);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A63AC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6470);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A65A8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6624);

void func_801A66CC(void) {
    D_801C8CD0->unk44->unk37 = 2;
    D_801C8CF0++;
}

void func_801A66FC(void) {
    D_801C8CD0->unk44->unk37 = 3;
    D_801C8CEC->unkB6 = D_801C8CF0[1];
    D_801C8CF0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6734);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A67D4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6828);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A687C);

void func_801A68F4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C8CF0[1] < value) {
        D_801C8CF0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C8CF0[2];
        D_801C8CF0 = (s16 *)((u8 *)D_801C8CF0 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6950);

void func_801A69E4(void) {
    D_801C8CD0->unk44->unk34 = 0x7F80;
    D_801C8CF0++;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6A0C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6ADC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6B5C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6C1C);

void func_801A6CB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6CB8);

void func_801A6E70(void) {
    D_801C8CF0++;
}

void func_801A6E88(void) {

    D_801C8CF0 = (s16 *)((u8 *)D_801C8CF0 + D_801C8CF0[1]);
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6EA8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6F10);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A6F6C);

void func_801A6FAC(void) {
    D_801C8CF0 += 2;
}

void func_801A6FC4(void) {
    D_801C8CF0 += 2;
}

void func_801A6FDC(void) {
    s32 value = D_801C8CF0[2];

    ((D_801C8CE0_Struct *)((u8 *)D_801C8CE0 + D_801C8CF0[1]))->unk14 = value;
    D_801C8CF0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7010);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7070);

void func_801A70D0(void) {
    D_801C8CEC->unk12 = D_801C8CF0[1];
    D_801C8CF0 += 2;
}

void func_801A70F4(void) {
    D_801C8CEC->unk12 = D_801C8CF0[1] + D_801C8CEC->unk1B;
    D_801C8CF0 += 2;
}

void func_801A7120(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C8CF0[1] < value) {
        D_801C8CF0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C8CF0[2];
        D_801C8CF0 = (s16 *)((u8 *)D_801C8CF0 + value);
    }
}

void func_801A717C(void) {
}

void func_801A7184(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A718C);

void func_801A7234(void) {
    D_801C8CF0++;
}

void func_801A724C(void) {
    D_801C8CE8->unk6 = D_801C8CF0[1];
    D_801C8CF0 += 2;
}

void func_801A727C(void) {
    D_801C8CEC->unk48 = D_801C8CF0[1];
    D_801C8CF0 += 2;
}

void func_801A72A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A72A8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7310);

void func_801A7370(void) {
}

void func_801A7378(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7380);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A74C0);

void func_801A75B4(void) {
    s16 *p = D_801C8CF0;
    s32 value = p[1];

    p += 2;
    D_801C8CF0 = p;
    value <<= 16;
    D_801C8CD8->unk74 = D_801C8CD8->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A75E4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A76E4);

void func_801A7788(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7790);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A780C);

void func_801A79C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A79C8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7C2C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7C74);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7CDC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7D18);

void func_801A7EE0(void) {
    D_801C9BB8 = 0;
}

void func_801A7EEC(void) {
    // The script holds a single byte at this position.
    D_801C8CD8->unkA2 = ((u8 *)D_801C8CF0)[2];
    D_801C8CF0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7F1C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7F8C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A7FEC);

void func_801A8064(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C8CF0++;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8088);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8148);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A81E4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A825C);

void func_801A82BC(void) {
    D_801C8CF0 += 2;
}

void func_801A82D4(void) {
    D_801C8CF0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A82EC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8378);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A83EC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A84FC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8578);

void func_801A85E8(void) {
}

void func_801A85F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A85F8);

static void func_801A8708(void) {
    s32 value = D_801C8CEC->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C8CF0[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C8CD4->unk4A >> 12) {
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
        D_801C8CEC->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C8CEC->unk4A = value;
        break;
    jump:
        value = D_801C8CF0[2];
        D_801C8CF0 = (s16 *)((u8 *)D_801C8CF0 + value);
        return;
    skip:
        D_801C8CF0 += 3;
        return;
    set_unk3E:
        D_801C8CD4->unk3E = D_801C8CEC->unkC8;
        return;
    }
    D_801C8CF0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8824);

void func_801A88D0(void) {
    D_801C8CF0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A88E8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A893C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8990);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8A18);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8A84);

void func_801A8AE4(void) {
}

void func_801A8AEC(void) {
    D_801C8CF0++;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8B04);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8B78);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A8BF8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A904C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9144);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A91C4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9264);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A92B4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A93C4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A94D4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9590);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9638);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A96E0);

void func_801A9774(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A977C);

void func_801A97F4(void) {
}

void func_801A97FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9804);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A984C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9944);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9A40);

void func_801A9B24(void) {
}

void func_801A9B2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9B34);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9D08);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9F24);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801A9F6C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA0BC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA1E0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA2C0);

void func_801AA374(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA37C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA534);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA5B0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA658);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA70C);

void func_801AA768(void) {
    s32 value = D_801C8CF0[1];

    D_801C8CF0++;
    D_801C8CEC->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA78C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA99C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AA9DC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AAA8C);

void func_801AAAD4(void) {
}

void func_801AAADC(void) {
    s32 index = D_801C8CD0->unkF0;

    D_801C8CEC->unkC[index] = 0;
    D_801C8CEC->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AAB08);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AAB88);

void func_801AAC90(void) {
}

void func_801AAC98(void) {
    func_801A17B8(D_801C8CF0[1]);
    D_801C8CEC->unk1E = 1;
    D_801C8CF0 += 2;
}

void func_801AACEC(void) {
    func_801AAC98();
    D_801C8CEC->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AAD18);

void func_801AAD60(void) {
    func_801AAC98();
    D_801C8CEC->unk1E = D_801C8CD4->unk4A >> 12;
}

void func_801AAD98(void) {
    func_801AAC98();
    D_801C8CEC->unk1E = 9;
}

void func_801AADC4(void) {
    func_801AAC98();
    D_801C8CEC->unk1C = 5;
}

void func_801AADF0(void) {
    func_801AAC98();
    D_801C8CEC->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AAE1C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AAE5C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AAEBC);

void func_801AAF00(void) {
    D_801C8CEC->unkCA |= D_801C8CEC_STRUCT_UNKCA_FLAG_8000;
    D_801C8CF0++;
}

void func_801AAF28(void) {
    D_801C8CEC->unkCA &= ~D_801C8CEC_STRUCT_UNKCA_FLAG_8000;
    D_801C8CF0++;
}

void func_801AAF50(void) {
    func_801A10EC(D_801C8CD4->unk42);
    D_801C8CF0++;
}

void func_801AAF8C(void) {
    func_801A10EC(D_801C8CD4->unk42);
    D_801C8CF0++;
}

void func_801AAFC8(void) {
    func_801A114C(D_801C8CD4->unk42);
    D_801C8CF0++;
}

void func_801AB004(void) {
    D_801C8CEC->unkCA = D_801C8CF0[1];
    D_801C8CF0 += 2;
}

void func_801AB028(void) {
}

void func_801AB030(void) {
}

void func_801AB038(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB040);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB0EC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB1CC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB258);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB37C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB458);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB4EC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB534);

void func_801AB6AC(void) {
}

void func_801AB6B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB6BC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB7A4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB86C);

void func_801AB8F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB900);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AB96C);

static void func_801ABAB8(s32 arg0) {
    func_801ABD24(arg0);
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABAD8);

void func_801ABB48(void) {
    D_801C8CF0 += 4;
}

void func_801ABB60(void) {
    D_801C8CF0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABB78);

void func_801ABB90(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABB98);

void func_801ABC40(void) {
    D_801C8CEC->unk92 = D_801C8CF0[1];
    D_801C8CEC->unk9A = D_801C8CF0[2];
    D_801C8CF0 += 3;
}

void func_801ABC70(void) {
}

void func_801ABC78(void) {
}

void func_801ABC80(void) {
}

void func_801ABC88(void) {
}

void func_801ABC90(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABC98);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABD24);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABDC4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABE48);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABF1C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ABFD4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC088);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC15C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC23C);

void func_801AC2CC(void) {
    D_801C8CF0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC2E4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC3DC);

void func_801AC498(void) {
    s32 value = D_801C8CF0[1];

    D_801C8CF0 += 2;
    D_801C8CEC->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC4BC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC600);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC6DC);

void func_801AC7A8(void) {
}

void func_801AC7B0(void) {
}

void func_801AC7B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC7C0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC848);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AC964);

void func_801ACCD4(void) {
}

void func_801ACCDC(void) {
}

void func_801ACCE4(void) {
    D_801C8CEC->unkBC = NULL;
    D_801C8CEC->unkCC &= 0x2FFFFFF;
    D_801C8CEC->unkD8 = func_801A16FC(D_801C8CF0[1]);
    func_801A1188(1);
    D_801C8CF0 += 2;
}

void func_801ACD60(void) {
    func_801ACCE4();
    D_801C8CEC->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ACD8C);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ACDD4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ACE6C);

void func_801ACEF4(void) {
    D_801C8CEC->unkBC = D_801C8CF0 + 1;
    D_801C8CF0 += 4;
}

void func_801ACF18(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ACF20);

void func_801AD010(void) {
}

void func_801AD018(void) {
    D_801C8CEC_Struct *temp;

    D_801C8CEC->unkB8 = D_801C8CF0[1];
    func_801A1188(2);
    temp = D_801C8CEC;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C8CF0 += 2;
}

void func_801AD080(void) {
    func_801AD018();
    D_801C8CEC->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD0AC);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD124);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD1EC);

void func_801AD2B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD2C0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD300);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD368);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD3D0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD3E8);

void func_801AD614(void) {
    D_801C8CE8->unk0 = 1;
    func_801AD3E8();
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD640);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD750);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD7B4);

void func_801AD828(void) {
    s32 *unk8 = &D_801C8CE8->unk8; // a D_801C8CE8_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C8CE8->unk0 = 0;
    D_801C8CE0->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD848);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AD954);

void func_801ADB4C(void) {
    D_801C8CD4->unk3E = (D_801C8CD4->unk4A >> 9) << 7;
    D_801C8CF0++;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADB78);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADC74);

void func_801ADCD8(void) {
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADCE0);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADD38);

void func_801ADD90(void) {
    D_801C8CF0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADDA8);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADE00);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADE74);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADEC4);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801ADF08);

INCLUDE_ASM("asm/ovl/effect_248/nonmatchings/effect_248", func_801AE0F8);
