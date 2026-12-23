/**
 * @file effect_253.c
 * @brief Twin Homing Laser
 */
#include "common.h"
#include "effect/effect_253.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801D4228_FLAG_80 0x80

#define D_801D4228_VALUE_FF 0xFF

void func_801AEB18(void);

void func_801AE8CC(void);

void func_801AC754(void);

void func_801AEEE8(void);

s32 func_801AD7E0(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801D5064;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A008C);

static void func_801A00DC(void) {
    D_801D4184->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AFD44;
    s32 i;


    for (i = 0; i < D_801AFD44_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801D4228;

search:
    val = list[i];
    if (val == D_801D4228_VALUE_FF) {
        return;
    }
    if ((val & ~D_801D4228_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801D4228_VALUE_FF) {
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
    list = D_801D4228;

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

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801D4184->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801D4184->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801D418C_Struct *p = D_801D418C;
    RECT *rect = D_801D4DE8;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801D4184->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801D4184->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A321C);

void func_801A3410(void) {
    D_801D4198_Struct *temp = D_801D4198;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801D4198_Struct *temp = D_801D4198;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A387C);

void func_801A3978(void) {
    D_801D4198_Struct *temp = D_801D4198;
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
    D_801D419C += 4;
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

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A3AB8);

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

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A3F88);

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

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A406C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A4EFC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A4F60);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A50A0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A5130);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A51C4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A5380);

void func_801A5628(void) {
}

void func_801A5630(void) {
}

void func_801A5638(void) {
}

void func_801A5640(void) {
}

void func_801A5648(void) {
}

void func_801A5650(void) {
}

void func_801A5658(void) {
}

void func_801A5660(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A5668);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A56AC);

void func_801A58B4(void) {
}

void func_801A58BC(void) {
}

void func_801A58C4(void) {
}

void func_801A58CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A58D4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A591C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A5964);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A59EC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A5AD0);

void func_801A5B58(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A5B60);

void func_801A641C(void) {
}

void func_801A6424(void) {
}

void func_801A642C(void) {
}

void func_801A6434(void) {
}

void func_801A643C(void) {
}

void func_801A6444(void) {
}

void func_801A644C(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6454);

void func_801A6618(void) {
}

void func_801A6620(void) {
}

void func_801A6628(void) {
}

void func_801A6630(void) {
}

void func_801A6638(void) {
}

void func_801A6640(void) {
}

void func_801A6648(void) {
}

void func_801A6650(void) {
}

void func_801A6658(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6660);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6840);

void func_801A6A24(void) {
}

void func_801A6A2C(void) {
}

void func_801A6A34(void) {
}

void func_801A6A3C(void) {
}

void func_801A6A44(void) {
}

void func_801A6A4C(void) {
}

void func_801A6A54(void) {
}

void func_801A6A5C(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6A64);

void func_801A6B24(void) {
}

void func_801A6B2C(void) {
}

void func_801A6B34(void) {
}

void func_801A6B3C(void) {
}

void func_801A6B44(void) {
}

void func_801A6B4C(void) {
}

void func_801A6B54(void) {
}

void func_801A6B5C(void) {
}

void func_801A6B64(void) {
}

void func_801A6B6C(void) {
}

void func_801A6B74(void) {
}

void func_801A6B7C(void) {
}

void func_801A6B84(void) {
}

void func_801A6B8C(void) {
}

void func_801A6B94(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6B9C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6BD8);

void func_801A6C80(void) {
}

void func_801A6C88(void) {
}

void func_801A6C90(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6C98);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6D54);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6E08);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A6EC0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A709C);

void func_801A7400(void) {
}

void func_801A7408(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A7410);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A74BC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A7674);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A7B20);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A7B70);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A7C34);

void func_801A7DE8(void) {
    D_801D417C_Struct_Unk44 *unk44;

    unk44 = D_801D417C->unk44;
    unk44->unk0 = 0;
    D_801D419C = NULL;
    D_801D4180->unk3E = D_801D417C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A7E20(void) {
    D_801D4180->unk3E = (D_801D4180->unk4A >> 8) << 7;
    D_801D419C++;
}

void func_801A7E4C(void) {

    D_801D419C = (s16 *)((u8 *)D_801D419C + D_801D419C[1]);
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A7E6C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A7ED0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A7F94);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A80CC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8148);

void func_801A81F0(void) {
    D_801D417C->unk44->unk37 = 2;
    D_801D419C++;
}

void func_801A8220(void) {
    D_801D417C->unk44->unk37 = 3;
    D_801D4198->unkB6 = D_801D419C[1];
    D_801D419C += 2;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8258);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A82F8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A834C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A83A0);

void func_801A8418(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D419C[1] < value) {
        D_801D419C += 3;
    } else {
        // The offset is in bytes.
        value = D_801D419C[2];
        D_801D419C = (s16 *)((u8 *)D_801D419C + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8474);

void func_801A8508(void) {
    D_801D417C->unk44->unk34 = 0x7F80;
    D_801D419C++;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8530);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8600);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8680);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8740);

void func_801A87D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A87DC);

void func_801A8994(void) {
    D_801D419C++;
}

void func_801A89AC(void) {

    D_801D419C = (s16 *)((u8 *)D_801D419C + D_801D419C[1]);
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A89CC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8A34);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8A90);

void func_801A8AD0(void) {
    D_801D419C += 2;
}

void func_801A8AE8(void) {
    D_801D419C += 2;
}

void func_801A8B00(void) {
    s32 value = D_801D419C[2];

    ((D_801D418C_Struct *)((u8 *)D_801D418C + D_801D419C[1]))->unk14 = value;
    D_801D419C += 3;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8B34);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8B94);

void func_801A8BF4(void) {
    D_801D4198->unk12 = D_801D419C[1];
    D_801D419C += 2;
}

void func_801A8C18(void) {
    D_801D4198->unk12 = D_801D419C[1] + D_801D4198->unk1B;
    D_801D419C += 2;
}

void func_801A8C44(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D419C[1] < value) {
        D_801D419C += 3;
    } else {
        // The offset is in bytes.
        value = D_801D419C[2];
        D_801D419C = (s16 *)((u8 *)D_801D419C + value);
    }
}

void func_801A8CA0(void) {
}

void func_801A8CA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8CB0);

void func_801A8D58(void) {
    D_801D419C++;
}

void func_801A8D70(void) {
    D_801D4194->unk6 = D_801D419C[1];
    D_801D419C += 2;
}

void func_801A8DA0(void) {
    D_801D4198->unk48 = D_801D419C[1];
    D_801D419C += 2;
}

void func_801A8DC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8DCC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8E34);

void func_801A8E94(void) {
}

void func_801A8E9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8EA4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A8FE4);

void func_801A90D8(void) {
    s16 *p = D_801D419C;
    s32 value = p[1];

    p += 2;
    D_801D419C = p;
    value <<= 16;
    D_801D4184->unk74 = D_801D4184->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9108);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9208);

void func_801A92AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A92B4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9330);

void func_801A94E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A94EC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9750);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9798);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9800);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A983C);

void func_801A9A04(void) {
    D_801D5064 = 0;
}

void func_801A9A10(void) {
    // The script holds a single byte at this position.
    D_801D4184->unkA2 = ((u8 *)D_801D419C)[2];
    D_801D419C += 2;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9A40);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9AB0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9B10);

void func_801A9B88(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801D419C++;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9BAC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9C6C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9D08);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9D80);

void func_801A9DE0(void) {
    D_801D419C += 2;
}

void func_801A9DF8(void) {
    D_801D419C += 3;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9E10);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9E9C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801A9F10);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA020);

void func_801AA09C(void) {
}

void func_801AA0A4(void) {
}

void func_801AA0AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA0B4);

static void func_801AA1C4(void) {
    s32 value = D_801D4198->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801D419C[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801D4180->unk4A >> 12) {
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
        D_801D4198->unk4A = value;
        break;
    default:
        value |= mask;
        D_801D4198->unk4A = value;
        break;
    jump:
        value = D_801D419C[2];
        D_801D419C = (s16 *)((u8 *)D_801D419C + value);
        return;
    skip:
        D_801D419C += 3;
        return;
    set_unk3E:
        D_801D4180->unk3E = D_801D4198->unkC8;
        return;
    }
    D_801D419C += 2;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA2E0);

void func_801AA38C(void) {
    D_801D419C += 2;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA3A4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA3F8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA44C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA4D4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA540);

void func_801AA5A0(void) {
}

void func_801AA5A8(void) {
    D_801D419C++;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA5C0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA634);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AA6B4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AAB08);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AAC00);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AAC80);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AAD20);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AAD70);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AAE80);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AAF90);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB04C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB0F4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB19C);

void func_801AB230(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB238);

void func_801AB2B0(void) {
}

void func_801AB2B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB2C0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB308);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB400);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB4FC);

void func_801AB5E0(void) {
}

void func_801AB5E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB5F0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB7C4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AB9E0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ABA28);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ABB78);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ABC9C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ABD7C);

void func_801ABE30(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ABE38);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ABFF0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC06C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC114);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC1C8);

void func_801AC224(void) {
    s32 value = D_801D419C[1];

    D_801D419C++;
    D_801D4198->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC248);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC458);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC498);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC548);

void func_801AC590(void) {
}

void func_801AC598(void) {
    s32 index = D_801D417C->unkF0;

    D_801D4198->unkC[index] = 0;
    D_801D4198->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC5C4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC644);

void func_801AC74C(void) {
}

void func_801AC754(void) {
    func_801A17B8(D_801D419C[1]);
    D_801D4198->unk1E = 1;
    D_801D419C += 2;
}

void func_801AC7A8(void) {
    func_801AC754();
    D_801D4198->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC7D4);

void func_801AC81C(void) {
    func_801AC754();
    D_801D4198->unk1E = D_801D4180->unk4A >> 12;
}

void func_801AC854(void) {
    func_801AC754();
    D_801D4198->unk1E = 9;
}

void func_801AC880(void) {
    func_801AC754();
    D_801D4198->unk1C = 5;
}

void func_801AC8AC(void) {
    func_801AC754();
    D_801D4198->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC8D8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC918);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AC978);

void func_801AC9BC(void) {
    D_801D4198->unkCA |= D_801D4198_STRUCT_UNKCA_FLAG_8000;
    D_801D419C++;
}

void func_801AC9E4(void) {
    D_801D4198->unkCA &= ~D_801D4198_STRUCT_UNKCA_FLAG_8000;
    D_801D419C++;
}

void func_801ACA0C(void) {
    func_801A10EC(D_801D4180->unk42);
    D_801D419C++;
}

void func_801ACA48(void) {
    func_801A10EC(D_801D4180->unk42);
    D_801D419C++;
}

void func_801ACA84(void) {
    func_801A114C(D_801D4180->unk42);
    D_801D419C++;
}

void func_801ACAC0(void) {
    D_801D4198->unkCA = D_801D419C[1];
    D_801D419C += 2;
}

void func_801ACAE4(void) {
}

void func_801ACAEC(void) {
}

void func_801ACAF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ACAFC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ACBA8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ACC88);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ACD14);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ACE38);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ACF14);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ACFA8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ACFF0);

void func_801AD168(void) {
}

void func_801AD170(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD178);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD260);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD328);

void func_801AD3B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD3BC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD428);

static void func_801AD574(s32 arg0) {
    func_801AD7E0(arg0);
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD594);

void func_801AD604(void) {
    D_801D419C += 4;
}

void func_801AD61C(void) {
    D_801D419C += 3;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD634);

void func_801AD64C(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD654);

void func_801AD6FC(void) {
    D_801D4198->unk92 = D_801D419C[1];
    D_801D4198->unk9A = D_801D419C[2];
    D_801D419C += 3;
}

void func_801AD72C(void) {
}

void func_801AD734(void) {
}

void func_801AD73C(void) {
}

void func_801AD744(void) {
}

void func_801AD74C(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD754);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD7E0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD880);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD904);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AD9D8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ADA90);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ADB44);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ADC18);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ADCF8);

void func_801ADD88(void) {
    D_801D419C += 2;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ADDA0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ADE98);

void func_801ADF54(void) {
    s32 value = D_801D419C[1];

    D_801D419C += 2;
    D_801D4198->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801ADF78);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AE0BC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AE198);

void func_801AE264(void) {
}

void func_801AE26C(void) {
}

void func_801AE274(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AE27C);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AE304);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AE420);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AE790);

void func_801AE8C4(void) {
}

void func_801AE8CC(void) {
    D_801D4198->unkBC = NULL;
    D_801D4198->unkCC &= 0x2FFFFFF;
    D_801D4198->unkD8 = func_801A16FC(D_801D419C[1]);
    func_801A1188(1);
    D_801D419C += 2;
}

void func_801AE948(void) {
    func_801AE8CC();
    D_801D4198->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AE974);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AE9BC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AEA54);

void func_801AEADC(void) {
    D_801D4198->unkBC = D_801D419C + 1;
    D_801D419C += 4;
}

void func_801AEB00(void) {
}

void func_801AEB08(void) {
}

void func_801AEB10(void) {
}

void func_801AEB18(void) {
    D_801D4198_Struct *temp;

    D_801D4198->unkB8 = D_801D419C[1];
    func_801A1188(2);
    temp = D_801D4198;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801D419C += 2;
}

void func_801AEB80(void) {
    func_801AEB18();
    D_801D4198->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AEBAC);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AEC24);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AECEC);

void func_801AEDB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AEDC0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AEE00);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AEE68);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AEED0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AEEE8);

void func_801AF114(void) {
    D_801D4194->unk0 = 1;
    func_801AEEE8();
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF140);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF250);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF2B4);

void func_801AF328(void) {
    s32 *unk8 = &D_801D4194->unk8; // a D_801D4194_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801D4194->unk0 = 0;
    D_801D418C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF348);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF454);

void func_801AF64C(void) {
    D_801D4180->unk3E = (D_801D4180->unk4A >> 9) << 7;
    D_801D419C++;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF678);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF774);

void func_801AF7D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF7E0);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF838);

void func_801AF890(void) {
    D_801D419C += 2;
}

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF8A8);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF900);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF974);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AF9C4);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AFA08);

INCLUDE_ASM("asm/ovl/effect_253/nonmatchings/effect_253", func_801AFBF8);
