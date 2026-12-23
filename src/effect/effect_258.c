/**
 * @file effect_258.c
 * @brief Mad Cow Special
 */
#include "common.h"
#include "effect/effect_258.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801C7120_FLAG_80 0x80

#define D_801C7120_VALUE_FF 0xFF

void func_801AEA40(void);

void func_801AE7F4(void);

void func_801AC62C(void);

void func_801AEE10(void);

s32 func_801AD708(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801C7F5C;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A008C);

static void func_801A00DC(void) {
    D_801C707C->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AFC0C;
    s32 i;


    for (i = 0; i < D_801AFC0C_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C7120;

search:
    val = list[i];
    if (val == D_801C7120_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C7120_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C7120_VALUE_FF) {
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
    list = D_801C7120;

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

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801C707C->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C707C->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801C7084_Struct *p = D_801C7084;
    RECT *rect = D_801C7CE0;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801C707C->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C707C->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A321C);

void func_801A3410(void) {
    D_801C7090_Struct *temp = D_801C7090;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801C7090_Struct *temp = D_801C7090;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A387C);

void func_801A3978(void) {
    D_801C7090_Struct *temp = D_801C7090;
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
    D_801C7094 += 4;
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

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A3AB8);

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

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A3F88);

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

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A4074);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A41DC);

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

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A43FC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A4440);

void func_801A4648(void) {
}

void func_801A4650(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A4658);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A4CF4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A519C);

void func_801A5230(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A5238);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A5280);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A52C8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A5350);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A5434);

void func_801A54BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A54C4);

void func_801A5D80(void) {
}

void func_801A5D88(void) {
}

void func_801A5D90(void) {
}

void func_801A5D98(void) {
}

void func_801A5DA0(void) {
}

void func_801A5DA8(void) {
}

void func_801A5DB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A5DB8);

void func_801A5F7C(void) {
}

void func_801A5F84(void) {
}

void func_801A5F8C(void) {
}

void func_801A5F94(void) {
}

void func_801A5F9C(void) {
}

void func_801A5FA4(void) {
}

void func_801A5FAC(void) {
}

void func_801A5FB4(void) {
}

void func_801A5FBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A5FC4);

void func_801A61A4(void) {
}

void func_801A61AC(void) {
}

void func_801A61B4(void) {
}

void func_801A61BC(void) {
}

void func_801A61C4(void) {
}

void func_801A61CC(void) {
}

void func_801A61D4(void) {
}

void func_801A61DC(void) {
}

void func_801A61E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A61EC);

void func_801A62AC(void) {
}

void func_801A62B4(void) {
}

void func_801A62BC(void) {
}

void func_801A62C4(void) {
}

void func_801A62CC(void) {
}

void func_801A62D4(void) {
}

void func_801A62DC(void) {
}

void func_801A62E4(void) {
}

void func_801A62EC(void) {
}

void func_801A62F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A62FC);

void func_801A6A54(void) {
}

void func_801A6A5C(void) {
}

void func_801A6A64(void) {
}

void func_801A6A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A6A74);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A6AB0);

void func_801A6B58(void) {
}

void func_801A6B60(void) {
}

void func_801A6B68(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A6B70);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A6C2C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A6CE0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A6D98);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A6F74);

void func_801A72D8(void) {
}

void func_801A72E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A72E8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A7394);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A754C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A79F8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A7A48);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A7B0C);

void func_801A7CC0(void) {
    D_801C7074_Struct_Unk44 *unk44;

    unk44 = D_801C7074->unk44;
    unk44->unk0 = 0;
    D_801C7094 = NULL;
    D_801C7078->unk3E = D_801C7074->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A7CF8(void) {
    D_801C7078->unk3E = (D_801C7078->unk4A >> 8) << 7;
    D_801C7094++;
}

void func_801A7D24(void) {

    D_801C7094 = (s16 *)((u8 *)D_801C7094 + D_801C7094[1]);
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A7D44);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A7DA8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A7E6C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A7FA4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8020);

void func_801A80C8(void) {
    D_801C7074->unk44->unk37 = 2;
    D_801C7094++;
}

void func_801A80F8(void) {
    D_801C7074->unk44->unk37 = 3;
    D_801C7090->unkB6 = D_801C7094[1];
    D_801C7094 += 2;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8130);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A81D0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8224);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8278);

void func_801A82F0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C7094[1] < value) {
        D_801C7094 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C7094[2];
        D_801C7094 = (s16 *)((u8 *)D_801C7094 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A834C);

void func_801A83E0(void) {
    D_801C7074->unk44->unk34 = 0x7F80;
    D_801C7094++;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8408);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A84D8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8558);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8618);

void func_801A86AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A86B4);

void func_801A886C(void) {
    D_801C7094++;
}

void func_801A8884(void) {

    D_801C7094 = (s16 *)((u8 *)D_801C7094 + D_801C7094[1]);
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A88A4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A890C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8968);

void func_801A89A8(void) {
    D_801C7094 += 2;
}

void func_801A89C0(void) {
    D_801C7094 += 2;
}

void func_801A89D8(void) {
    s32 value = D_801C7094[2];

    ((D_801C7084_Struct *)((u8 *)D_801C7084 + D_801C7094[1]))->unk14 = value;
    D_801C7094 += 3;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8A0C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8A6C);

void func_801A8ACC(void) {
    D_801C7090->unk12 = D_801C7094[1];
    D_801C7094 += 2;
}

void func_801A8AF0(void) {
    D_801C7090->unk12 = D_801C7094[1] + D_801C7090->unk1B;
    D_801C7094 += 2;
}

void func_801A8B1C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C7094[1] < value) {
        D_801C7094 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C7094[2];
        D_801C7094 = (s16 *)((u8 *)D_801C7094 + value);
    }
}

void func_801A8B78(void) {
}

void func_801A8B80(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8B88);

void func_801A8C30(void) {
    D_801C7094++;
}

void func_801A8C48(void) {
    D_801C708C->unk6 = D_801C7094[1];
    D_801C7094 += 2;
}

void func_801A8C78(void) {
    D_801C7090->unk48 = D_801C7094[1];
    D_801C7094 += 2;
}

void func_801A8C9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8CA4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8D0C);

void func_801A8D6C(void) {
}

void func_801A8D74(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8D7C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8EBC);

void func_801A8FB0(void) {
    s16 *p = D_801C7094;
    s32 value = p[1];

    p += 2;
    D_801C7094 = p;
    value <<= 16;
    D_801C707C->unk74 = D_801C707C->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A8FE0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A90E0);

void func_801A9184(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A918C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9208);

void func_801A93BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A93C4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9628);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9670);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A96D8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9714);

void func_801A98DC(void) {
    D_801C7F5C = 0;
}

void func_801A98E8(void) {
    // The script holds a single byte at this position.
    D_801C707C->unkA2 = ((u8 *)D_801C7094)[2];
    D_801C7094 += 2;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9918);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9988);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A99E8);

void func_801A9A60(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C7094++;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9A84);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9B44);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9BE0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9C58);

void func_801A9CB8(void) {
    D_801C7094 += 2;
}

void func_801A9CD0(void) {
    D_801C7094 += 3;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9CE8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9D74);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9DE8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9EF8);

void func_801A9F74(void) {
}

void func_801A9F7C(void) {
}

void func_801A9F84(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801A9F8C);

static void func_801AA09C(void) {
    s32 value = D_801C7090->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C7094[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C7078->unk4A >> 12) {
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
        D_801C7090->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C7090->unk4A = value;
        break;
    jump:
        value = D_801C7094[2];
        D_801C7094 = (s16 *)((u8 *)D_801C7094 + value);
        return;
    skip:
        D_801C7094 += 3;
        return;
    set_unk3E:
        D_801C7078->unk3E = D_801C7090->unkC8;
        return;
    }
    D_801C7094 += 2;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA1B8);

void func_801AA264(void) {
    D_801C7094 += 2;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA27C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA2D0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA324);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA3AC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA418);

void func_801AA478(void) {
}

void func_801AA480(void) {
    D_801C7094++;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA498);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA50C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA58C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AA9E0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AAAD8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AAB58);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AABF8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AAC48);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AAD58);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AAE68);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AAF24);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AAFCC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB074);

void func_801AB108(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB110);

void func_801AB188(void) {
}

void func_801AB190(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB198);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB1E0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB2D8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB3D4);

void func_801AB4B8(void) {
}

void func_801AB4C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB4C8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB69C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB8B8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AB900);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ABA50);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ABB74);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ABC54);

void func_801ABD08(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ABD10);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ABEC8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ABF44);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ABFEC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC0A0);

void func_801AC0FC(void) {
    s32 value = D_801C7094[1];

    D_801C7094++;
    D_801C7090->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC120);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC330);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC370);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC420);

void func_801AC468(void) {
}

void func_801AC470(void) {
    s32 index = D_801C7074->unkF0;

    D_801C7090->unkC[index] = 0;
    D_801C7090->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC49C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC51C);

void func_801AC624(void) {
}

void func_801AC62C(void) {
    func_801A17B8(D_801C7094[1]);
    D_801C7090->unk1E = 1;
    D_801C7094 += 2;
}

void func_801AC680(void) {
    func_801AC62C();
    D_801C7090->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC6AC);

void func_801AC6F4(void) {
    func_801AC62C();
    D_801C7090->unk1E = D_801C7078->unk4A >> 12;
}

void func_801AC72C(void) {
    func_801AC62C();
    D_801C7090->unk1E = 9;
}

void func_801AC758(void) {
    func_801AC62C();
    D_801C7090->unk1C = 5;
}

void func_801AC784(void) {
    func_801AC62C();
    D_801C7090->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC7B0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC7F0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC850);

void func_801AC894(void) {
    D_801C7090->unkCA |= D_801C7090_STRUCT_UNKCA_FLAG_8000;
    D_801C7094++;
}

void func_801AC8BC(void) {
    D_801C7090->unkCA &= ~D_801C7090_STRUCT_UNKCA_FLAG_8000;
    D_801C7094++;
}

void func_801AC8E4(void) {
    func_801A10EC(D_801C7078->unk42);
    D_801C7094++;
}

void func_801AC920(void) {
    func_801A10EC(D_801C7078->unk42);
    D_801C7094++;
}

void func_801AC95C(void) {
    func_801A114C(D_801C7078->unk42);
    D_801C7094++;
}

void func_801AC998(void) {
    D_801C7090->unkCA = D_801C7094[1];
    D_801C7094 += 2;
}

void func_801AC9BC(void) {
}

void func_801AC9C4(void) {
}

void func_801AC9CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AC9D4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ACA80);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ACB60);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ACBEC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ACD10);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ACDEC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ACE80);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ACEC8);

void func_801AD040(void) {
}

void func_801AD048(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD050);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD138);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD200);

void func_801AD28C(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD294);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD300);

static void func_801AD44C(s32 arg0) {
    func_801AD708(arg0);
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD46C);

void func_801AD4DC(void) {
    D_801C7094 += 4;
}

void func_801AD4F4(void) {
    D_801C7094 += 3;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD50C);

void func_801AD524(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD52C);

void func_801AD5D4(void) {
    D_801C7090->unk92 = D_801C7094[1];
    D_801C7090->unk9A = D_801C7094[2];
    D_801C7094 += 3;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD604);

void func_801AD65C(void) {
}

void func_801AD664(void) {
}

void func_801AD66C(void) {
}

void func_801AD674(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD67C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD708);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD7A8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD82C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD900);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AD9B8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ADA6C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ADB40);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ADC20);

void func_801ADCB0(void) {
    D_801C7094 += 2;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ADCC8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ADDC0);

void func_801ADE7C(void) {
    s32 value = D_801C7094[1];

    D_801C7094 += 2;
    D_801C7090->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ADEA0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801ADFE4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AE0C0);

void func_801AE18C(void) {
}

void func_801AE194(void) {
}

void func_801AE19C(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AE1A4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AE22C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AE348);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AE6B8);

void func_801AE7EC(void) {
}

void func_801AE7F4(void) {
    D_801C7090->unkBC = NULL;
    D_801C7090->unkCC &= 0x2FFFFFF;
    D_801C7090->unkD8 = func_801A16FC(D_801C7094[1]);
    func_801A1188(1);
    D_801C7094 += 2;
}

void func_801AE870(void) {
    func_801AE7F4();
    D_801C7090->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AE89C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AE8E4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AE97C);

void func_801AEA04(void) {
    D_801C7090->unkBC = D_801C7094 + 1;
    D_801C7094 += 4;
}

void func_801AEA28(void) {
}

void func_801AEA30(void) {
}

void func_801AEA38(void) {
}

void func_801AEA40(void) {
    D_801C7090_Struct *temp;

    D_801C7090->unkB8 = D_801C7094[1];
    func_801A1188(2);
    temp = D_801C7090;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C7094 += 2;
}

void func_801AEAA8(void) {
    func_801AEA40();
    D_801C7090->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AEAD4);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AEB4C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AEC14);

void func_801AECE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AECE8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AED28);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AED90);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AEDF8);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AEE10);

void func_801AF03C(void) {
    D_801C708C->unk0 = 1;
    func_801AEE10();
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF068);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF178);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF1DC);

void func_801AF250(void) {
    s32 *unk8 = &D_801C708C->unk8; // a D_801C708C_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C708C->unk0 = 0;
    D_801C7084->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF270);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF37C);

void func_801AF574(void) {
    D_801C7078->unk3E = (D_801C7078->unk4A >> 9) << 7;
    D_801C7094++;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF5A0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF69C);

void func_801AF700(void) {
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF708);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF760);

void func_801AF7B8(void) {
    D_801C7094 += 2;
}

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF7D0);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF828);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF89C);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF8EC);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AF930);

INCLUDE_ASM("asm/ovl/effect_258/nonmatchings/effect_258", func_801AFB20);
