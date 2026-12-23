/**
 * @file effect_257.c
 * @brief Mega Flare
 */
#include "common.h"
#include "effect/effect_257.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801EDB78_FLAG_80 0x80

#define D_801EDB78_VALUE_FF 0xFF

void func_801ADB6C(void);

void func_801AD920(void);

void func_801AB8D4(void);

void func_801ADF3C(void);

s32 func_801AC960(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801EE9B4;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A008C);

static void func_801A00DC(void) {
    D_801EDAD4->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AEDE0;
    s32 i;


    for (i = 0; i < D_801AEDE0_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801EDB78;

search:
    val = list[i];
    if (val == D_801EDB78_VALUE_FF) {
        return;
    }
    if ((val & ~D_801EDB78_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801EDB78_VALUE_FF) {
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
    list = D_801EDB78;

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

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801EDAD4->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801EDAD4->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801EDADC_Struct *p = D_801EDADC;
    RECT *rect = D_801EE738;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801EDAD4->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801EDAD4->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A321C);

void func_801A3410(void) {
    D_801EDAE8_Struct *temp = D_801EDAE8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801EDAE8_Struct *temp = D_801EDAE8;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A387C);

void func_801A3978(void) {
    D_801EDAE8_Struct *temp = D_801EDAE8;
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

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A39B8);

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
    D_801EDAEC += 4;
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

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A3C10);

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

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A40E0);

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

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A420C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A4250);

void func_801A4458(void) {
}

void func_801A4460(void) {
}

void func_801A4468(void) {
}

void func_801A4470(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A4478);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A44C0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A4508);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A4590);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A4674);

void func_801A46FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A4704);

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

void func_801A4FF0(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A4FF8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A51BC);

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

void func_801A53C0(void) {
}

void func_801A53C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A53D0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A55B0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A5794);

void func_801A59C0(void) {
}

void func_801A59C8(void) {
}

void func_801A59D0(void) {
}

void func_801A59D8(void) {
}

void func_801A59E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A59E8);

void func_801A5BDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A5BE4);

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

void func_801A5CDC(void) {
}

void func_801A5CE4(void) {
}

void func_801A5CEC(void) {
}

void func_801A5CF4(void) {
}

void func_801A5CFC(void) {
}

void func_801A5D04(void) {
}

void func_801A5D0C(void) {
}

void func_801A5D14(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A5D1C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A5D58);

void func_801A5E00(void) {
}

void func_801A5E08(void) {
}

void func_801A5E10(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A5E18);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A5ED4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A5F88);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A6040);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A621C);

void func_801A6580(void) {
}

void func_801A6588(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A6590);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A663C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A67F4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A6CA0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A6CF0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A6DB4);

void func_801A6F68(void) {
    D_801EDACC_Struct_Unk44 *unk44;

    unk44 = D_801EDACC->unk44;
    unk44->unk0 = 0;
    D_801EDAEC = NULL;
    D_801EDAD0->unk3E = D_801EDACC->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A6FA0(void) {
    D_801EDAD0->unk3E = (D_801EDAD0->unk4A >> 8) << 7;
    D_801EDAEC++;
}

void func_801A6FCC(void) {

    D_801EDAEC = (s16 *)((u8 *)D_801EDAEC + D_801EDAEC[1]);
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A6FEC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7050);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7114);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A724C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A72C8);

void func_801A7370(void) {
    D_801EDACC->unk44->unk37 = 2;
    D_801EDAEC++;
}

void func_801A73A0(void) {
    D_801EDACC->unk44->unk37 = 3;
    D_801EDAE8->unkB6 = D_801EDAEC[1];
    D_801EDAEC += 2;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A73D8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7478);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A74CC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7520);

void func_801A7598(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801EDAEC[1] < value) {
        D_801EDAEC += 3;
    } else {
        // The offset is in bytes.
        value = D_801EDAEC[2];
        D_801EDAEC = (s16 *)((u8 *)D_801EDAEC + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A75F4);

void func_801A7688(void) {
    D_801EDACC->unk44->unk34 = 0x7F80;
    D_801EDAEC++;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A76B0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7780);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7800);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A78C0);

void func_801A7954(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A795C);

void func_801A7B14(void) {
    D_801EDAEC++;
}

void func_801A7B2C(void) {

    D_801EDAEC = (s16 *)((u8 *)D_801EDAEC + D_801EDAEC[1]);
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7B4C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7BB4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7C10);

void func_801A7C50(void) {
    D_801EDAEC += 2;
}

void func_801A7C68(void) {
    D_801EDAEC += 2;
}

void func_801A7C80(void) {
    s32 value = D_801EDAEC[2];

    ((D_801EDADC_Struct *)((u8 *)D_801EDADC + D_801EDAEC[1]))->unk14 = value;
    D_801EDAEC += 3;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7CB4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7D14);

void func_801A7D74(void) {
    D_801EDAE8->unk12 = D_801EDAEC[1];
    D_801EDAEC += 2;
}

void func_801A7D98(void) {
    D_801EDAE8->unk12 = D_801EDAEC[1] + D_801EDAE8->unk1B;
    D_801EDAEC += 2;
}

void func_801A7DC4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801EDAEC[1] < value) {
        D_801EDAEC += 3;
    } else {
        // The offset is in bytes.
        value = D_801EDAEC[2];
        D_801EDAEC = (s16 *)((u8 *)D_801EDAEC + value);
    }
}

void func_801A7E20(void) {
}

void func_801A7E28(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7E30);

void func_801A7ED8(void) {
    D_801EDAEC++;
}

void func_801A7EF0(void) {
    D_801EDAE4->unk6 = D_801EDAEC[1];
    D_801EDAEC += 2;
}

void func_801A7F20(void) {
    D_801EDAE8->unk48 = D_801EDAEC[1];
    D_801EDAEC += 2;
}

void func_801A7F44(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7F4C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A7FB4);

void func_801A8014(void) {
}

void func_801A801C(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8024);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8164);

void func_801A8258(void) {
    s16 *p = D_801EDAEC;
    s32 value = p[1];

    p += 2;
    D_801EDAEC = p;
    value <<= 16;
    D_801EDAD4->unk74 = D_801EDAD4->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8288);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8388);

void func_801A842C(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8434);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A84B0);

void func_801A8664(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A866C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A88D0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8918);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8980);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A89BC);

void func_801A8B84(void) {
    D_801EE9B4 = 0;
}

void func_801A8B90(void) {
    // The script holds a single byte at this position.
    D_801EDAD4->unkA2 = ((u8 *)D_801EDAEC)[2];
    D_801EDAEC += 2;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8BC0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8C30);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8C90);

void func_801A8D08(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801EDAEC++;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8D2C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8DEC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8E88);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8F00);

void func_801A8F60(void) {
    D_801EDAEC += 2;
}

void func_801A8F78(void) {
    D_801EDAEC += 3;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A8F90);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A901C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9090);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A91A0);

void func_801A921C(void) {
}

void func_801A9224(void) {
}

void func_801A922C(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9234);

static void func_801A9344(void) {
    s32 value = D_801EDAE8->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801EDAEC[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801EDAD0->unk4A >> 12) {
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
        D_801EDAE8->unk4A = value;
        break;
    default:
        value |= mask;
        D_801EDAE8->unk4A = value;
        break;
    jump:
        value = D_801EDAEC[2];
        D_801EDAEC = (s16 *)((u8 *)D_801EDAEC + value);
        return;
    skip:
        D_801EDAEC += 3;
        return;
    set_unk3E:
        D_801EDAD0->unk3E = D_801EDAE8->unkC8;
        return;
    }
    D_801EDAEC += 2;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9460);

void func_801A950C(void) {
    D_801EDAEC += 2;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9524);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9578);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A95CC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9654);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A96C0);

void func_801A9720(void) {
}

void func_801A9728(void) {
    D_801EDAEC++;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9740);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A97B4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9834);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9C88);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9D80);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9E00);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9EA0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801A9EF0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA000);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA110);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA1CC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA274);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA31C);

void func_801AA3B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA3B8);

void func_801AA430(void) {
}

void func_801AA438(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA440);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA488);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA580);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA67C);

void func_801AA760(void) {
}

void func_801AA768(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA770);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AA944);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AAB60);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AABA8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AACF8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AAE1C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AAEFC);

void func_801AAFB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AAFB8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB170);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB1EC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB294);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB348);

void func_801AB3A4(void) {
    s32 value = D_801EDAEC[1];

    D_801EDAEC++;
    D_801EDAE8->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB3C8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB5D8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB618);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB6C8);

void func_801AB710(void) {
}

void func_801AB718(void) {
    s32 index = D_801EDACC->unkF0;

    D_801EDAE8->unkC[index] = 0;
    D_801EDAE8->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB744);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB7C4);

void func_801AB8CC(void) {
}

void func_801AB8D4(void) {
    func_801A17B8(D_801EDAEC[1]);
    D_801EDAE8->unk1E = 1;
    D_801EDAEC += 2;
}

void func_801AB928(void) {
    func_801AB8D4();
    D_801EDAE8->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AB954);

void func_801AB99C(void) {
    func_801AB8D4();
    D_801EDAE8->unk1E = D_801EDAD0->unk4A >> 12;
}

void func_801AB9D4(void) {
    func_801AB8D4();
    D_801EDAE8->unk1E = 9;
}

void func_801ABA00(void) {
    func_801AB8D4();
    D_801EDAE8->unk1C = 5;
}

void func_801ABA2C(void) {
    func_801AB8D4();
    D_801EDAE8->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ABA58);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ABA98);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ABAF8);

void func_801ABB3C(void) {
    D_801EDAE8->unkCA |= D_801EDAE8_STRUCT_UNKCA_FLAG_8000;
    D_801EDAEC++;
}

void func_801ABB64(void) {
    D_801EDAE8->unkCA &= ~D_801EDAE8_STRUCT_UNKCA_FLAG_8000;
    D_801EDAEC++;
}

void func_801ABB8C(void) {
    func_801A10EC(D_801EDAD0->unk42);
    D_801EDAEC++;
}

void func_801ABBC8(void) {
    func_801A10EC(D_801EDAD0->unk42);
    D_801EDAEC++;
}

void func_801ABC04(void) {
    func_801A114C(D_801EDAD0->unk42);
    D_801EDAEC++;
}

void func_801ABC40(void) {
    D_801EDAE8->unkCA = D_801EDAEC[1];
    D_801EDAEC += 2;
}

void func_801ABC64(void) {
}

void func_801ABC6C(void) {
}

void func_801ABC74(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ABC7C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ABD28);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ABE08);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ABE94);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ABFB8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC094);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC128);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC170);

void func_801AC2E8(void) {
}

void func_801AC2F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC2F8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC3E0);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC4A8);

void func_801AC534(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC53C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC5A8);

static void func_801AC6F4(s32 arg0) {
    func_801AC960(arg0);
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC714);

void func_801AC784(void) {
    D_801EDAEC += 4;
}

void func_801AC79C(void) {
    D_801EDAEC += 3;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC7B4);

void func_801AC7CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC7D4);

void func_801AC87C(void) {
    D_801EDAE8->unk92 = D_801EDAEC[1];
    D_801EDAE8->unk9A = D_801EDAEC[2];
    D_801EDAEC += 3;
}

void func_801AC8AC(void) {
}

void func_801AC8B4(void) {
}

void func_801AC8BC(void) {
}

void func_801AC8C4(void) {
}

void func_801AC8CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC8D4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AC960);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ACA00);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ACA84);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ACB58);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ACC10);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ACCC4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ACD98);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ACE78);

void func_801ACF08(void) {
    D_801EDAEC += 2;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ACF20);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AD018);

void func_801AD0D4(void) {
    s32 value = D_801EDAEC[1];

    D_801EDAEC += 2;
    D_801EDAE8->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AD0F8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AD23C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AD318);

void func_801AD3E4(void) {
}

void func_801AD3EC(void) {
}

void func_801AD3F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AD3FC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AD484);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AD5A0);

void func_801AD910(void) {
}

void func_801AD918(void) {
}

void func_801AD920(void) {
    D_801EDAE8->unkBC = NULL;
    D_801EDAE8->unkCC &= 0x2FFFFFF;
    D_801EDAE8->unkD8 = func_801A16FC(D_801EDAEC[1]);
    func_801A1188(1);
    D_801EDAEC += 2;
}

void func_801AD99C(void) {
    func_801AD920();
    D_801EDAE8->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AD9C8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADA10);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADAA8);

void func_801ADB30(void) {
    D_801EDAE8->unkBC = D_801EDAEC + 1;
    D_801EDAEC += 4;
}

void func_801ADB54(void) {
}

void func_801ADB5C(void) {
}

void func_801ADB64(void) {
}

void func_801ADB6C(void) {
    D_801EDAE8_Struct *temp;

    D_801EDAE8->unkB8 = D_801EDAEC[1];
    func_801A1188(2);
    temp = D_801EDAE8;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801EDAEC += 2;
}

void func_801ADBD4(void) {
    func_801ADB6C();
    D_801EDAE8->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADC00);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADC78);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADD40);

void func_801ADE0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADE14);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADE54);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADEBC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADF24);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801ADF3C);

void func_801AE168(void) {
    D_801EDAE4->unk0 = 1;
    func_801ADF3C();
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE194);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE2A4);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE308);

void func_801AE37C(void) {
    s32 *unk8 = &D_801EDAE4->unk8; // a D_801EDAE4_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801EDAE4->unk0 = 0;
    D_801EDADC->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE39C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE4A8);

void func_801AE6A0(void) {
    D_801EDAD0->unk3E = (D_801EDAD0->unk4A >> 9) << 7;
    D_801EDAEC++;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE6CC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE7C8);

void func_801AE82C(void) {
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE834);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE88C);

void func_801AE8E4(void) {
    D_801EDAEC += 2;
}

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE8FC);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE954);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AE9C8);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AEA18);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AEA5C);

INCLUDE_ASM("asm/ovl/effect_257/nonmatchings/effect_257", func_801AEC4C);
