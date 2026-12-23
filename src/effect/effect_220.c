/**
 * @file effect_220.c
 * @brief Light Pillar
 */
#include "common.h"
#include "effect/effect_220.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801B703C_FLAG_80 0x80

#define D_801B703C_VALUE_FF 0xFF

void func_801ADB2C(void);

void func_801AD8E0(void);

void func_801AB894(void);

void func_801ADEFC(void);

s32 func_801AC920(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801B7E78;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A008C);

static void func_801A00DC(void) {
    D_801B6F98->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AED4C;
    s32 i;


    for (i = 0; i < D_801AED4C_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801B703C;

search:
    val = list[i];
    if (val == D_801B703C_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B703C_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B703C_VALUE_FF) {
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
    list = D_801B703C;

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

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801B6F98->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B6F98->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801B6FA0_Struct *p = D_801B6FA0;
    RECT *rect = D_801B7BFC;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801B6F98->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B6F98->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A321C);

void func_801A3410(void) {
    D_801B6FAC_Struct *temp = D_801B6FAC;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801B6FAC_Struct *temp = D_801B6FAC;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A387C);

void func_801A3978(void) {
    D_801B6FAC_Struct *temp = D_801B6FAC;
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

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A39B8);

void func_801A3B18(void) {
}

void func_801A3B20(void) {
}

void func_801A3B28(void) {
}

void func_801A3B30(void) {
}

void func_801A3B38(void) {
}

void func_801A3B40(void) {
}

void func_801A3B48(void) {
}

void func_801A3B50(void) {
}

void func_801A3B58(void) {
}

void func_801A3B60(void) {
}

void func_801A3B68(void) {
}

void func_801A3B70(void) {
}

void func_801A3B78(void) {
}

void func_801A3B80(void) {
}

void func_801A3B88(void) {
}

void func_801A3B90(void) {
}

void func_801A3B98(void) {
}

void func_801A3BA0(void) {
}

void func_801A3BA8(void) {
}

void func_801A3BB0(void) {
}

void func_801A3BB8(void) {
}

void func_801A3BC0(void) {
}

void func_801A3BC8(void) {
}

void func_801A3BD0(void) {
    D_801B6FB0 += 4;
}

void func_801A3BE8(void) {
}

void func_801A3BF0(void) {
}

void func_801A3BF8(void) {
}

void func_801A3C00(void) {
}

void func_801A3C08(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A3C10);

void func_801A40B0(void) {
}

void func_801A40B8(void) {
}

void func_801A40C0(void) {
}

void func_801A40C8(void) {
}

void func_801A40D0(void) {
}

void func_801A40D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A40E0);

void func_801A4144(void) {
}

void func_801A414C(void) {
}

void func_801A4154(void) {
}

void func_801A415C(void) {
}

void func_801A4164(void) {
}

void func_801A416C(void) {
}

void func_801A4174(void) {
}

void func_801A417C(void) {
}

void func_801A4184(void) {
}

void func_801A418C(void) {
}

void func_801A4194(void) {
}

void func_801A419C(void) {
}

void func_801A41A4(void) {
}

void func_801A41AC(void) {
}

void func_801A41B4(void) {
}

void func_801A41BC(void) {
}

void func_801A41C4(void) {
}

void func_801A41CC(void) {
}

void func_801A41D4(void) {
}

void func_801A41DC(void) {
}

void func_801A41E4(void) {
}

void func_801A41EC(void) {
}

void func_801A41F4(void) {
}

void func_801A41FC(void) {
}

void func_801A4204(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A420C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A4250);

void func_801A4458(void) {
}

void func_801A4460(void) {
}

void func_801A4468(void) {
}

void func_801A4470(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A4478);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A44C0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A4508);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A4590);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A4674);

void func_801A46FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A4704);

void func_801A4FC0(void) {
}

void func_801A4FC8(void) {
}

void func_801A4FD0(void) {
}

void func_801A4FD8(void) {
}

void func_801A4FE0(void) {
}

void func_801A4FE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A4FF0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5184);

void func_801A5348(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5350);

void func_801A5544(void) {
}

void func_801A554C(void) {
}

void func_801A5554(void) {
}

void func_801A555C(void) {
}

void func_801A5564(void) {
}

void func_801A556C(void) {
}

void func_801A5574(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A557C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A575C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5940);

void func_801A5B6C(void) {
}

void func_801A5B74(void) {
}

void func_801A5B7C(void) {
}

void func_801A5B84(void) {
}

void func_801A5B8C(void) {
}

void func_801A5B94(void) {
}

void func_801A5B9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5BA4);

void func_801A5C64(void) {
}

void func_801A5C6C(void) {
}

void func_801A5C74(void) {
}

void func_801A5C7C(void) {
}

void func_801A5C84(void) {
}

void func_801A5C8C(void) {
}

void func_801A5C94(void) {
}

void func_801A5C9C(void) {
}

void func_801A5CA4(void) {
}

void func_801A5CAC(void) {
}

void func_801A5CB4(void) {
}

void func_801A5CBC(void) {
}

void func_801A5CC4(void) {
}

void func_801A5CCC(void) {
}

void func_801A5CD4(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5CDC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5D18);

void func_801A5DC0(void) {
}

void func_801A5DC8(void) {
}

void func_801A5DD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5DD8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5E94);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A5F48);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A6000);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A61DC);

void func_801A6540(void) {
}

void func_801A6548(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A6550);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A65FC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A67B4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A6C60);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A6CB0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A6D74);

void func_801A6F28(void) {
    D_801B6F90_Struct_Unk44 *unk44;

    unk44 = D_801B6F90->unk44;
    unk44->unk0 = 0;
    D_801B6FB0 = NULL;
    D_801B6F94->unk3E = D_801B6F90->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A6F60(void) {
    D_801B6F94->unk3E = (D_801B6F94->unk4A >> 8) << 7;
    D_801B6FB0++;
}

void func_801A6F8C(void) {

    D_801B6FB0 = (s16 *)((u8 *)D_801B6FB0 + D_801B6FB0[1]);
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A6FAC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7010);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A70D4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A720C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7288);

void func_801A7330(void) {
    D_801B6F90->unk44->unk37 = 2;
    D_801B6FB0++;
}

void func_801A7360(void) {
    D_801B6F90->unk44->unk37 = 3;
    D_801B6FAC->unkB6 = D_801B6FB0[1];
    D_801B6FB0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7398);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7438);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A748C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A74E0);

void func_801A7558(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B6FB0[1] < value) {
        D_801B6FB0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B6FB0[2];
        D_801B6FB0 = (s16 *)((u8 *)D_801B6FB0 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A75B4);

void func_801A7648(void) {
    D_801B6F90->unk44->unk34 = 0x7F80;
    D_801B6FB0++;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7670);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7740);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A77C0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7880);

void func_801A7914(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A791C);

void func_801A7AD4(void) {
    D_801B6FB0++;
}

void func_801A7AEC(void) {

    D_801B6FB0 = (s16 *)((u8 *)D_801B6FB0 + D_801B6FB0[1]);
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7B0C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7B74);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7BD0);

void func_801A7C10(void) {
    D_801B6FB0 += 2;
}

void func_801A7C28(void) {
    D_801B6FB0 += 2;
}

void func_801A7C40(void) {
    s32 value = D_801B6FB0[2];

    ((D_801B6FA0_Struct *)((u8 *)D_801B6FA0 + D_801B6FB0[1]))->unk14 = value;
    D_801B6FB0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7C74);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7CD4);

void func_801A7D34(void) {
    D_801B6FAC->unk12 = D_801B6FB0[1];
    D_801B6FB0 += 2;
}

void func_801A7D58(void) {
    D_801B6FAC->unk12 = D_801B6FB0[1] + D_801B6FAC->unk1B;
    D_801B6FB0 += 2;
}

void func_801A7D84(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B6FB0[1] < value) {
        D_801B6FB0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B6FB0[2];
        D_801B6FB0 = (s16 *)((u8 *)D_801B6FB0 + value);
    }
}

void func_801A7DE0(void) {
}

void func_801A7DE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7DF0);

void func_801A7E98(void) {
    D_801B6FB0++;
}

void func_801A7EB0(void) {
    D_801B6FA8->unk6 = D_801B6FB0[1];
    D_801B6FB0 += 2;
}

void func_801A7EE0(void) {
    D_801B6FAC->unk48 = D_801B6FB0[1];
    D_801B6FB0 += 2;
}

void func_801A7F04(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7F0C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7F74);

void func_801A7FD4(void) {
}

void func_801A7FDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A7FE4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8124);

void func_801A8218(void) {
    s16 *p = D_801B6FB0;
    s32 value = p[1];

    p += 2;
    D_801B6FB0 = p;
    value <<= 16;
    D_801B6F98->unk74 = D_801B6F98->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8248);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8348);

void func_801A83EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A83F4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8470);

void func_801A8624(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A862C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8890);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A88D8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8940);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A897C);

void func_801A8B44(void) {
    D_801B7E78 = 0;
}

void func_801A8B50(void) {
    // The script holds a single byte at this position.
    D_801B6F98->unkA2 = ((u8 *)D_801B6FB0)[2];
    D_801B6FB0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8B80);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8BF0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8C50);

void func_801A8CC8(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B6FB0++;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8CEC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8DAC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8E48);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8EC0);

void func_801A8F20(void) {
    D_801B6FB0 += 2;
}

void func_801A8F38(void) {
    D_801B6FB0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8F50);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A8FDC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9050);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9160);

void func_801A91DC(void) {
}

void func_801A91E4(void) {
}

void func_801A91EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A91F4);

static void func_801A9304(void) {
    s32 value = D_801B6FAC->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801B6FB0[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801B6F94->unk4A >> 12) {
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
        D_801B6FAC->unk4A = value;
        break;
    default:
        value |= mask;
        D_801B6FAC->unk4A = value;
        break;
    jump:
        value = D_801B6FB0[2];
        D_801B6FB0 = (s16 *)((u8 *)D_801B6FB0 + value);
        return;
    skip:
        D_801B6FB0 += 3;
        return;
    set_unk3E:
        D_801B6F94->unk3E = D_801B6FAC->unkC8;
        return;
    }
    D_801B6FB0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9420);

void func_801A94CC(void) {
    D_801B6FB0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A94E4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9538);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A958C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9614);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9680);

void func_801A96E0(void) {
}

void func_801A96E8(void) {
    D_801B6FB0++;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9700);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9774);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A97F4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9C48);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9D40);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9DC0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9E60);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9EB0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801A9FC0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA0D0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA18C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA234);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA2DC);

void func_801AA370(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA378);

void func_801AA3F0(void) {
}

void func_801AA3F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA400);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA448);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA540);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA63C);

void func_801AA720(void) {
}

void func_801AA728(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA730);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AA904);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AAB20);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AAB68);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AACB8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AADDC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AAEBC);

void func_801AAF70(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AAF78);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB130);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB1AC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB254);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB308);

void func_801AB364(void) {
    s32 value = D_801B6FB0[1];

    D_801B6FB0++;
    D_801B6FAC->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB388);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB598);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB5D8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB688);

void func_801AB6D0(void) {
}

void func_801AB6D8(void) {
    s32 index = D_801B6F90->unkF0;

    D_801B6FAC->unkC[index] = 0;
    D_801B6FAC->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB704);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB784);

void func_801AB88C(void) {
}

void func_801AB894(void) {
    func_801A17B8(D_801B6FB0[1]);
    D_801B6FAC->unk1E = 1;
    D_801B6FB0 += 2;
}

void func_801AB8E8(void) {
    func_801AB894();
    D_801B6FAC->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AB914);

void func_801AB95C(void) {
    func_801AB894();
    D_801B6FAC->unk1E = D_801B6F94->unk4A >> 12;
}

void func_801AB994(void) {
    func_801AB894();
    D_801B6FAC->unk1E = 9;
}

void func_801AB9C0(void) {
    func_801AB894();
    D_801B6FAC->unk1C = 5;
}

void func_801AB9EC(void) {
    func_801AB894();
    D_801B6FAC->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ABA18);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ABA58);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ABAB8);

void func_801ABAFC(void) {
    D_801B6FAC->unkCA |= D_801B6FAC_STRUCT_UNKCA_FLAG_8000;
    D_801B6FB0++;
}

void func_801ABB24(void) {
    D_801B6FAC->unkCA &= ~D_801B6FAC_STRUCT_UNKCA_FLAG_8000;
    D_801B6FB0++;
}

void func_801ABB4C(void) {
    func_801A10EC(D_801B6F94->unk42);
    D_801B6FB0++;
}

void func_801ABB88(void) {
    func_801A10EC(D_801B6F94->unk42);
    D_801B6FB0++;
}

void func_801ABBC4(void) {
    func_801A114C(D_801B6F94->unk42);
    D_801B6FB0++;
}

void func_801ABC00(void) {
    D_801B6FAC->unkCA = D_801B6FB0[1];
    D_801B6FB0 += 2;
}

void func_801ABC24(void) {
}

void func_801ABC2C(void) {
}

void func_801ABC34(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ABC3C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ABCE8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ABDC8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ABE54);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ABF78);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC054);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC0E8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC130);

void func_801AC2A8(void) {
}

void func_801AC2B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC2B8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC3A0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC468);

void func_801AC4F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC4FC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC568);

static void func_801AC6B4(s32 arg0) {
    func_801AC920(arg0);
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC6D4);

void func_801AC744(void) {
    D_801B6FB0 += 4;
}

void func_801AC75C(void) {
    D_801B6FB0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC774);

void func_801AC78C(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC794);

void func_801AC83C(void) {
    D_801B6FAC->unk92 = D_801B6FB0[1];
    D_801B6FAC->unk9A = D_801B6FB0[2];
    D_801B6FB0 += 3;
}

void func_801AC86C(void) {
}

void func_801AC874(void) {
}

void func_801AC87C(void) {
}

void func_801AC884(void) {
}

void func_801AC88C(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC894);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC920);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AC9C0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ACA44);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ACB18);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ACBD0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ACC84);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ACD58);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ACE38);

void func_801ACEC8(void) {
    D_801B6FB0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ACEE0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ACFD8);

void func_801AD094(void) {
    s32 value = D_801B6FB0[1];

    D_801B6FB0 += 2;
    D_801B6FAC->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AD0B8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AD1FC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AD2D8);

void func_801AD3A4(void) {
}

void func_801AD3AC(void) {
}

void func_801AD3B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AD3BC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AD444);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AD560);

void func_801AD8D0(void) {
}

void func_801AD8D8(void) {
}

void func_801AD8E0(void) {
    D_801B6FAC->unkBC = NULL;
    D_801B6FAC->unkCC &= 0x2FFFFFF;
    D_801B6FAC->unkD8 = func_801A16FC(D_801B6FB0[1]);
    func_801A1188(1);
    D_801B6FB0 += 2;
}

void func_801AD95C(void) {
    func_801AD8E0();
    D_801B6FAC->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AD988);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AD9D0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADA68);

void func_801ADAF0(void) {
    D_801B6FAC->unkBC = D_801B6FB0 + 1;
    D_801B6FB0 += 4;
}

void func_801ADB14(void) {
}

void func_801ADB1C(void) {
}

void func_801ADB24(void) {
}

void func_801ADB2C(void) {
    D_801B6FAC_Struct *temp;

    D_801B6FAC->unkB8 = D_801B6FB0[1];
    func_801A1188(2);
    temp = D_801B6FAC;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B6FB0 += 2;
}

void func_801ADB94(void) {
    func_801ADB2C();
    D_801B6FAC->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADBC0);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADC38);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADD00);

void func_801ADDCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADDD4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADE14);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADE7C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADEE4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801ADEFC);

void func_801AE128(void) {
    D_801B6FA8->unk0 = 1;
    func_801ADEFC();
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE154);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE264);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE2C8);

void func_801AE33C(void) {
    s32 *unk8 = &D_801B6FA8->unk8; // a D_801B6FA8_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B6FA8->unk0 = 0;
    D_801B6FA0->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE35C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE468);

void func_801AE660(void) {
    D_801B6F94->unk3E = (D_801B6F94->unk4A >> 9) << 7;
    D_801B6FB0++;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE68C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE788);

void func_801AE7EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE7F4);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE84C);

void func_801AE8A4(void) {
    D_801B6FB0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE8BC);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE914);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE988);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AE9D8);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AEA1C);

INCLUDE_ASM("asm/ovl/effect_220/nonmatchings/effect_220", func_801AEC0C);
