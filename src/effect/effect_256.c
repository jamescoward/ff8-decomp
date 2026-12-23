/**
 * @file effect_256.c
 * @brief Sand Shake
 */
#include "common.h"
#include "effect/effect_256.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801C0850_FLAG_80 0x80

#define D_801C0850_VALUE_FF 0xFF

void func_801AD260(void);

void func_801AD014(void);

void func_801AAF78(void);

void func_801AD630(void);

s32 func_801AC054(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801C168C;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A008C);

static void func_801A00DC(void) {
    D_801C07AC->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AE410;
    s32 i;


    for (i = 0; i < D_801AE410_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C0850;

search:
    val = list[i];
    if (val == D_801C0850_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C0850_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C0850_VALUE_FF) {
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
    list = D_801C0850;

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

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801C07AC->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C07AC->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801C07B4_Struct *p = D_801C07B4;
    RECT *rect = D_801C1410;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801C07AC->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C07AC->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A321C);

void func_801A3410(void) {
    D_801C07C0_Struct *temp = D_801C07C0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801C07C0_Struct *temp = D_801C07C0;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A387C);

void func_801A3978(void) {
    D_801C07C0_Struct *temp = D_801C07C0;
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
    D_801C07C4 += 4;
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

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A3AB8);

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

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A3F88);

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

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A4074);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A41DC);

void func_801A43CC(void) {
}

void func_801A43D4(void) {
}

void func_801A43DC(void) {
}

void func_801A43E4(void) {
}

void func_801A43EC(void) {
}

void func_801A43F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A43FC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A4440);

void func_801A4648(void) {
}

void func_801A4650(void) {
}

void func_801A4658(void) {
}

void func_801A4660(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A4668);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A46B0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A46F8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A4780);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A4864);

void func_801A48EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A48F4);

void func_801A51B0(void) {
}

void func_801A51B8(void) {
}

void func_801A51C0(void) {
}

void func_801A51C8(void) {
}

void func_801A51D0(void) {
}

void func_801A51D8(void) {
}

void func_801A51E0(void) {
}

void func_801A51E8(void) {
}

void func_801A51F0(void) {
}

void func_801A51F8(void) {
}

void func_801A5200(void) {
}

void func_801A5208(void) {
}

void func_801A5210(void) {
}

void func_801A5218(void) {
}

void func_801A5220(void) {
}

void func_801A5228(void) {
}

void func_801A5230(void) {
}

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

void func_801A5278(void) {
}

void func_801A5280(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A5288);

void func_801A5348(void) {
}

void func_801A5350(void) {
}

void func_801A5358(void) {
}

void func_801A5360(void) {
}

void func_801A5368(void) {
}

void func_801A5370(void) {
}

void func_801A5378(void) {
}

void func_801A5380(void) {
}

void func_801A5388(void) {
}

void func_801A5390(void) {
}

void func_801A5398(void) {
}

void func_801A53A0(void) {
}

void func_801A53A8(void) {
}

void func_801A53B0(void) {
}

void func_801A53B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A53C0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A53FC);

void func_801A54A4(void) {
}

void func_801A54AC(void) {
}

void func_801A54B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A54BC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A5578);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A562C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A56E4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A58C0);

void func_801A5C24(void) {
}

void func_801A5C2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A5C34);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A5CE0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A5E98);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6344);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6394);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6458);

void func_801A660C(void) {
    D_801C07A4_Struct_Unk44 *unk44;

    unk44 = D_801C07A4->unk44;
    unk44->unk0 = 0;
    D_801C07C4 = NULL;
    D_801C07A8->unk3E = D_801C07A4->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A6644(void) {
    D_801C07A8->unk3E = (D_801C07A8->unk4A >> 8) << 7;
    D_801C07C4++;
}

void func_801A6670(void) {

    D_801C07C4 = (s16 *)((u8 *)D_801C07C4 + D_801C07C4[1]);
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6690);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A66F4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A67B8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A68F0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A696C);

void func_801A6A14(void) {
    D_801C07A4->unk44->unk37 = 2;
    D_801C07C4++;
}

void func_801A6A44(void) {
    D_801C07A4->unk44->unk37 = 3;
    D_801C07C0->unkB6 = D_801C07C4[1];
    D_801C07C4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6A7C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6B1C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6B70);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6BC4);

void func_801A6C3C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C07C4[1] < value) {
        D_801C07C4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C07C4[2];
        D_801C07C4 = (s16 *)((u8 *)D_801C07C4 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6C98);

void func_801A6D2C(void) {
    D_801C07A4->unk44->unk34 = 0x7F80;
    D_801C07C4++;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6D54);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6E24);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6EA4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A6F64);

void func_801A6FF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7000);

void func_801A71B8(void) {
    D_801C07C4++;
}

void func_801A71D0(void) {

    D_801C07C4 = (s16 *)((u8 *)D_801C07C4 + D_801C07C4[1]);
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A71F0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7258);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A72B4);

void func_801A72F4(void) {
    D_801C07C4 += 2;
}

void func_801A730C(void) {
    D_801C07C4 += 2;
}

void func_801A7324(void) {
    s32 value = D_801C07C4[2];

    ((D_801C07B4_Struct *)((u8 *)D_801C07B4 + D_801C07C4[1]))->unk14 = value;
    D_801C07C4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7358);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A73B8);

void func_801A7418(void) {
    D_801C07C0->unk12 = D_801C07C4[1];
    D_801C07C4 += 2;
}

void func_801A743C(void) {
    D_801C07C0->unk12 = D_801C07C4[1] + D_801C07C0->unk1B;
    D_801C07C4 += 2;
}

void func_801A7468(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C07C4[1] < value) {
        D_801C07C4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C07C4[2];
        D_801C07C4 = (s16 *)((u8 *)D_801C07C4 + value);
    }
}

void func_801A74C4(void) {
}

void func_801A74CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A74D4);

void func_801A757C(void) {
    D_801C07C4++;
}

void func_801A7594(void) {
    D_801C07BC->unk6 = D_801C07C4[1];
    D_801C07C4 += 2;
}

void func_801A75C4(void) {
    D_801C07C0->unk48 = D_801C07C4[1];
    D_801C07C4 += 2;
}

void func_801A75E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A75F0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7658);

void func_801A76B8(void) {
}

void func_801A76C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A76C8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7808);

void func_801A78FC(void) {
    s16 *p = D_801C07C4;
    s32 value = p[1];

    p += 2;
    D_801C07C4 = p;
    value <<= 16;
    D_801C07AC->unk74 = D_801C07AC->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A792C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7A2C);

void func_801A7AD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7AD8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7B54);

void func_801A7D08(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7D10);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7F74);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A7FBC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8024);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8060);

void func_801A8228(void) {
    D_801C168C = 0;
}

void func_801A8234(void) {
    // The script holds a single byte at this position.
    D_801C07AC->unkA2 = ((u8 *)D_801C07C4)[2];
    D_801C07C4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8264);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A82D4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8334);

void func_801A83AC(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C07C4++;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A83D0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8490);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A852C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A85A4);

void func_801A8604(void) {
    D_801C07C4 += 2;
}

void func_801A861C(void) {
    D_801C07C4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8634);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A86C0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8734);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8844);

void func_801A88C0(void) {
}

void func_801A88C8(void) {
}

void func_801A88D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A88D8);

static void func_801A89E8(void) {
    s32 value = D_801C07C0->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C07C4[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C07A8->unk4A >> 12) {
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
        D_801C07C0->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C07C0->unk4A = value;
        break;
    jump:
        value = D_801C07C4[2];
        D_801C07C4 = (s16 *)((u8 *)D_801C07C4 + value);
        return;
    skip:
        D_801C07C4 += 3;
        return;
    set_unk3E:
        D_801C07A8->unk3E = D_801C07C0->unkC8;
        return;
    }
    D_801C07C4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8B04);

void func_801A8BB0(void) {
    D_801C07C4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8BC8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8C1C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8C70);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8CF8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8D64);

void func_801A8DC4(void) {
}

void func_801A8DCC(void) {
    D_801C07C4++;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8DE4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8E58);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A8ED8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A932C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9424);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A94A4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9544);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9594);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A96A4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A97B4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9870);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9918);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A99C0);

void func_801A9A54(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9A5C);

void func_801A9AD4(void) {
}

void func_801A9ADC(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9AE4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9B2C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9C24);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9D20);

void func_801A9E04(void) {
}

void func_801A9E0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9E14);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801A9FE8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA204);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA24C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA39C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA4C0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA5A0);

void func_801AA654(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA65C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA814);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA890);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA938);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AA9EC);

void func_801AAA48(void) {
    s32 value = D_801C07C4[1];

    D_801C07C4++;
    D_801C07C0->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AAA6C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AAC7C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AACBC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AAD6C);

void func_801AADB4(void) {
}

void func_801AADBC(void) {
    s32 index = D_801C07A4->unkF0;

    D_801C07C0->unkC[index] = 0;
    D_801C07C0->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AADE8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AAE68);

void func_801AAF70(void) {
}

void func_801AAF78(void) {
    func_801A17B8(D_801C07C4[1]);
    D_801C07C0->unk1E = 1;
    D_801C07C4 += 2;
}

void func_801AAFCC(void) {
    func_801AAF78();
    D_801C07C0->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AAFF8);

void func_801AB040(void) {
    func_801AAF78();
    D_801C07C0->unk1E = D_801C07A8->unk4A >> 12;
}

void func_801AB078(void) {
    func_801AAF78();
    D_801C07C0->unk1E = 9;
}

void func_801AB0A4(void) {
    func_801AAF78();
    D_801C07C0->unk1C = 5;
}

void func_801AB0D0(void) {
    func_801AAF78();
    D_801C07C0->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB0FC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB13C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB19C);

void func_801AB1E0(void) {
    D_801C07C0->unkCA |= D_801C07C0_STRUCT_UNKCA_FLAG_8000;
    D_801C07C4++;
}

void func_801AB208(void) {
    D_801C07C0->unkCA &= ~D_801C07C0_STRUCT_UNKCA_FLAG_8000;
    D_801C07C4++;
}

void func_801AB230(void) {
    func_801A10EC(D_801C07A8->unk42);
    D_801C07C4++;
}

void func_801AB26C(void) {
    func_801A10EC(D_801C07A8->unk42);
    D_801C07C4++;
}

void func_801AB2A8(void) {
    func_801A114C(D_801C07A8->unk42);
    D_801C07C4++;
}

void func_801AB2E4(void) {
    D_801C07C0->unkCA = D_801C07C4[1];
    D_801C07C4 += 2;
}

void func_801AB308(void) {
}

void func_801AB310(void) {
}

void func_801AB318(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB320);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB3CC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB4AC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB538);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB65C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB738);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB7CC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB814);

void func_801AB98C(void) {
}

void func_801AB994(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AB99C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABA84);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABB4C);

void func_801ABBD8(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABBE0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABC4C);

static void func_801ABD98(s32 arg0) {
    func_801AC054(arg0);
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABDB8);

void func_801ABE28(void) {
    D_801C07C4 += 4;
}

void func_801ABE40(void) {
    D_801C07C4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABE58);

void func_801ABE70(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABE78);

void func_801ABF20(void) {
    D_801C07C0->unk92 = D_801C07C4[1];
    D_801C07C0->unk9A = D_801C07C4[2];
    D_801C07C4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABF50);

void func_801ABFA8(void) {
}

void func_801ABFB0(void) {
}

void func_801ABFB8(void) {
}

void func_801ABFC0(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ABFC8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC054);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC0F4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC178);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC24C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC304);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC3B8);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC48C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC56C);

void func_801AC5FC(void) {
    D_801C07C4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC614);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC70C);

void func_801AC7C8(void) {
    s32 value = D_801C07C4[1];

    D_801C07C4 += 2;
    D_801C07C0->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC7EC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AC930);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ACA0C);

void func_801ACAD8(void) {
}

void func_801ACAE0(void) {
}

void func_801ACAE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ACAF0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ACB78);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ACC94);

void func_801AD004(void) {
}

void func_801AD00C(void) {
}

void func_801AD014(void) {
    D_801C07C0->unkBC = NULL;
    D_801C07C0->unkCC &= 0x2FFFFFF;
    D_801C07C0->unkD8 = func_801A16FC(D_801C07C4[1]);
    func_801A1188(1);
    D_801C07C4 += 2;
}

void func_801AD090(void) {
    func_801AD014();
    D_801C07C0->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD0BC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD104);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD19C);

void func_801AD224(void) {
    D_801C07C0->unkBC = D_801C07C4 + 1;
    D_801C07C4 += 4;
}

void func_801AD248(void) {
}

void func_801AD250(void) {
}

void func_801AD258(void) {
}

void func_801AD260(void) {
    D_801C07C0_Struct *temp;

    D_801C07C0->unkB8 = D_801C07C4[1];
    func_801A1188(2);
    temp = D_801C07C0;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C07C4 += 2;
}

void func_801AD2C8(void) {
    func_801AD260();
    D_801C07C0->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD2F4);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD36C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD434);

void func_801AD500(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD508);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD548);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD5B0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD618);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD630);

void func_801AD85C(void) {
    D_801C07BC->unk0 = 1;
    func_801AD630();
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD888);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD998);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AD9FC);

void func_801ADA70(void) {
    s32 *unk8 = &D_801C07BC->unk8; // a D_801C07BC_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C07BC->unk0 = 0;
    D_801C07B4->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ADA90);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ADB9C);

void func_801ADD94(void) {
    D_801C07A8->unk3E = (D_801C07A8->unk4A >> 9) << 7;
    D_801C07C4++;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ADDC0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ADEBC);

void func_801ADF20(void) {
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ADF28);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ADF80);

void func_801ADFD8(void) {
    D_801C07C4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801ADFF0);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AE048);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AE0BC);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AE10C);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AE150);

INCLUDE_ASM("asm/ovl/effect_256/nonmatchings/effect_256", func_801AE340);
