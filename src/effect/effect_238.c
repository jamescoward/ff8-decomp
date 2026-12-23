/**
 * @file effect_238.c
 * @brief Breath
 */
#include "common.h"
#include "effect/effect_238.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801E75A0_FLAG_80 0x80

#define D_801E75A0_VALUE_FF 0xFF

void func_801AD9A0(void);

void func_801AD754(void);

void func_801AB708(void);

void func_801ADD70(void);

s32 func_801AC794(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801E83DC;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A008C);

static void func_801A00DC(void) {
    D_801E74FC->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AEBF0;
    s32 i;


    for (i = 0; i < D_801AEBF0_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801E75A0;

search:
    val = list[i];
    if (val == D_801E75A0_VALUE_FF) {
        return;
    }
    if ((val & ~D_801E75A0_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801E75A0_VALUE_FF) {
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
    list = D_801E75A0;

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

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801E74FC->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801E74FC->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801E7504_Struct *p = D_801E7504;
    RECT *rect = D_801E8160;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801E74FC->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801E74FC->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A321C);

void func_801A3410(void) {
    D_801E7510_Struct *temp = D_801E7510;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801E7510_Struct *temp = D_801E7510;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A387C);

void func_801A3978(void) {
    D_801E7510_Struct *temp = D_801E7510;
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

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A39B8);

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
    D_801E7514 += 4;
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

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A3C10);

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

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A40E0);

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

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A420C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A4250);

void func_801A4458(void) {
}

void func_801A4460(void) {
}

void func_801A4468(void) {
}

void func_801A4470(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A4478);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A44C0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A4508);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A4590);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A4674);

void func_801A46FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A4704);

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

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A4FF8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A51BC);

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

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A53C8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5560);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5740);

void func_801A5924(void) {
}

void func_801A592C(void) {
}

void func_801A5934(void) {
}

void func_801A593C(void) {
}

void func_801A5944(void) {
}

void func_801A594C(void) {
}

void func_801A5954(void) {
}

void func_801A595C(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5964);

void func_801A5A24(void) {
}

void func_801A5A2C(void) {
}

void func_801A5A34(void) {
}

void func_801A5A3C(void) {
}

void func_801A5A44(void) {
}

void func_801A5A4C(void) {
}

void func_801A5A54(void) {
}

void func_801A5A5C(void) {
}

void func_801A5A64(void) {
}

void func_801A5A6C(void) {
}

void func_801A5A74(void) {
}

void func_801A5A7C(void) {
}

void func_801A5A84(void) {
}

void func_801A5A8C(void) {
}

void func_801A5A94(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5A9C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5AD8);

void func_801A5B80(void) {
}

void func_801A5B88(void) {
}

void func_801A5B90(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5B98);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5C54);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5D08);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5DC0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A5F9C);

void func_801A6300(void) {
}

void func_801A6308(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6310);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A63BC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6574);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6A20);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6A70);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6B34);

void func_801A6CE8(void) {
    D_801E74F4_Struct_Unk44 *unk44;

    unk44 = D_801E74F4->unk44;
    unk44->unk0 = 0;
    D_801E7514 = NULL;
    D_801E74F8->unk3E = D_801E74F4->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A6D20(void) {
    D_801E74F8->unk3E = (D_801E74F8->unk4A >> 8) << 7;
    D_801E7514++;
}

void func_801A6D4C(void) {

    D_801E7514 = (s16 *)((u8 *)D_801E7514 + D_801E7514[1]);
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6D6C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6DD0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6E94);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A6FCC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7048);

void func_801A70F0(void) {
    D_801E74F4->unk44->unk37 = 2;
    D_801E7514++;
}

void func_801A7120(void) {
    D_801E74F4->unk44->unk37 = 3;
    D_801E7510->unkB6 = D_801E7514[1];
    D_801E7514 += 2;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7158);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A71F8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A724C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A72A0);

void func_801A7318(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E7514[1] < value) {
        D_801E7514 += 3;
    } else {
        // The offset is in bytes.
        value = D_801E7514[2];
        D_801E7514 = (s16 *)((u8 *)D_801E7514 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7374);

void func_801A7408(void) {
    D_801E74F4->unk44->unk34 = 0x7F80;
    D_801E7514++;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7430);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7500);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7580);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7640);

void func_801A76D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A76DC);

void func_801A7894(void) {
    D_801E7514++;
}

void func_801A78AC(void) {

    D_801E7514 = (s16 *)((u8 *)D_801E7514 + D_801E7514[1]);
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A78CC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7934);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7990);

void func_801A79D0(void) {
    D_801E7514 += 2;
}

void func_801A79E8(void) {
    D_801E7514 += 2;
}

void func_801A7A00(void) {
    s32 value = D_801E7514[2];

    ((D_801E7504_Struct *)((u8 *)D_801E7504 + D_801E7514[1]))->unk14 = value;
    D_801E7514 += 3;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7A34);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7A94);

void func_801A7AF4(void) {
    D_801E7510->unk12 = D_801E7514[1];
    D_801E7514 += 2;
}

void func_801A7B18(void) {
    D_801E7510->unk12 = D_801E7514[1] + D_801E7510->unk1B;
    D_801E7514 += 2;
}

void func_801A7B44(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E7514[1] < value) {
        D_801E7514 += 3;
    } else {
        // The offset is in bytes.
        value = D_801E7514[2];
        D_801E7514 = (s16 *)((u8 *)D_801E7514 + value);
    }
}

void func_801A7BA0(void) {
}

void func_801A7BA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7BB0);

void func_801A7C58(void) {
    D_801E7514++;
}

void func_801A7C70(void) {
    D_801E750C->unk6 = D_801E7514[1];
    D_801E7514 += 2;
}

void func_801A7CA0(void) {
    D_801E7510->unk48 = D_801E7514[1];
    D_801E7514 += 2;
}

void func_801A7CC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7CCC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7D34);

void func_801A7D94(void) {
}

void func_801A7D9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7DA4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A7EE4);

void func_801A7FD8(void) {
    s16 *p = D_801E7514;
    s32 value = p[1];

    p += 2;
    D_801E7514 = p;
    value <<= 16;
    D_801E74FC->unk74 = D_801E74FC->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8008);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8108);

void func_801A81AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A81B4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8230);

void func_801A83E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A83EC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8650);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8698);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8700);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A873C);

void func_801A8904(void) {
    D_801E83DC = 0;
}

void func_801A8910(void) {
    // The script holds a single byte at this position.
    D_801E74FC->unkA2 = ((u8 *)D_801E7514)[2];
    D_801E7514 += 2;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8940);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A89B0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8A10);

void func_801A8A88(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801E7514++;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8AAC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8B6C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8C08);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8C80);

void func_801A8CE0(void) {
    D_801E7514 += 2;
}

void func_801A8CF8(void) {
    D_801E7514 += 3;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8D10);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8D9C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8E10);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8F20);

void func_801A8F9C(void) {
}

void func_801A8FA4(void) {
}

void func_801A8FAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A8FB4);

static void func_801A90C4(void) {
    s32 value = D_801E7510->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801E7514[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801E74F8->unk4A >> 12) {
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
        D_801E7510->unk4A = value;
        break;
    default:
        value |= mask;
        D_801E7510->unk4A = value;
        break;
    jump:
        value = D_801E7514[2];
        D_801E7514 = (s16 *)((u8 *)D_801E7514 + value);
        return;
    skip:
        D_801E7514 += 3;
        return;
    set_unk3E:
        D_801E74F8->unk3E = D_801E7510->unkC8;
        return;
    }
    D_801E7514 += 2;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A91E0);

void func_801A928C(void) {
    D_801E7514 += 2;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A92A4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A92F8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A934C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A93D4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9440);

void func_801A94A0(void) {
}

void func_801A94A8(void) {
    D_801E7514++;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A94C0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9534);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A95B4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9A08);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9B00);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9B80);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9C20);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9C70);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9D80);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9E90);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9F4C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801A9FF4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA09C);

void func_801AA130(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA138);

void func_801AA1B0(void) {
}

void func_801AA1B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA1C0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA208);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA300);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA3FC);

void func_801AA4E0(void) {
}

void func_801AA4E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA4F0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA6C4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA8E0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AA928);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AAA78);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AAB9C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AAC7C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AAD30);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AADEC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AAFA4);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB020);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB0C8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB17C);

void func_801AB1D8(void) {
    s32 value = D_801E7514[1];

    D_801E7514++;
    D_801E7510->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB1FC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB40C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB44C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB4FC);

void func_801AB544(void) {
}

void func_801AB54C(void) {
    s32 index = D_801E74F4->unkF0;

    D_801E7510->unkC[index] = 0;
    D_801E7510->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB578);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB5F8);

void func_801AB700(void) {
}

void func_801AB708(void) {
    func_801A17B8(D_801E7514[1]);
    D_801E7510->unk1E = 1;
    D_801E7514 += 2;
}

void func_801AB75C(void) {
    func_801AB708();
    D_801E7510->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB788);

void func_801AB7D0(void) {
    func_801AB708();
    D_801E7510->unk1E = D_801E74F8->unk4A >> 12;
}

void func_801AB808(void) {
    func_801AB708();
    D_801E7510->unk1E = 9;
}

void func_801AB834(void) {
    func_801AB708();
    D_801E7510->unk1C = 5;
}

void func_801AB860(void) {
    func_801AB708();
    D_801E7510->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB88C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB8CC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AB92C);

void func_801AB970(void) {
    D_801E7510->unkCA |= D_801E7510_STRUCT_UNKCA_FLAG_8000;
    D_801E7514++;
}

void func_801AB998(void) {
    D_801E7510->unkCA &= ~D_801E7510_STRUCT_UNKCA_FLAG_8000;
    D_801E7514++;
}

void func_801AB9C0(void) {
    func_801A10EC(D_801E74F8->unk42);
    D_801E7514++;
}

void func_801AB9FC(void) {
    func_801A10EC(D_801E74F8->unk42);
    D_801E7514++;
}

void func_801ABA38(void) {
    func_801A114C(D_801E74F8->unk42);
    D_801E7514++;
}

void func_801ABA74(void) {
    D_801E7510->unkCA = D_801E7514[1];
    D_801E7514 += 2;
}

void func_801ABA98(void) {
}

void func_801ABAA0(void) {
}

void func_801ABAA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ABAB0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ABB5C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ABC3C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ABCC8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ABDEC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ABEC8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ABF5C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ABFA4);

void func_801AC11C(void) {
}

void func_801AC124(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC12C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC214);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC2DC);

void func_801AC368(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC370);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC3DC);

static void func_801AC528(s32 arg0) {
    func_801AC794(arg0);
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC548);

void func_801AC5B8(void) {
    D_801E7514 += 4;
}

void func_801AC5D0(void) {
    D_801E7514 += 3;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC5E8);

void func_801AC600(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC608);

void func_801AC6B0(void) {
    D_801E7510->unk92 = D_801E7514[1];
    D_801E7510->unk9A = D_801E7514[2];
    D_801E7514 += 3;
}

void func_801AC6E0(void) {
}

void func_801AC6E8(void) {
}

void func_801AC6F0(void) {
}

void func_801AC6F8(void) {
}

void func_801AC700(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC708);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC794);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC834);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC8B8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AC98C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ACA44);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ACAF8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ACBCC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ACCAC);

void func_801ACD3C(void) {
    D_801E7514 += 2;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ACD54);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ACE4C);

void func_801ACF08(void) {
    s32 value = D_801E7514[1];

    D_801E7514 += 2;
    D_801E7510->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ACF2C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AD070);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AD14C);

void func_801AD218(void) {
}

void func_801AD220(void) {
}

void func_801AD228(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AD230);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AD2B8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AD3D4);

void func_801AD744(void) {
}

void func_801AD74C(void) {
}

void func_801AD754(void) {
    D_801E7510->unkBC = NULL;
    D_801E7510->unkCC &= 0x2FFFFFF;
    D_801E7510->unkD8 = func_801A16FC(D_801E7514[1]);
    func_801A1188(1);
    D_801E7514 += 2;
}

void func_801AD7D0(void) {
    func_801AD754();
    D_801E7510->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AD7FC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AD844);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AD8DC);

void func_801AD964(void) {
    D_801E7510->unkBC = D_801E7514 + 1;
    D_801E7514 += 4;
}

void func_801AD988(void) {
}

void func_801AD990(void) {
}

void func_801AD998(void) {
}

void func_801AD9A0(void) {
    D_801E7510_Struct *temp;

    D_801E7510->unkB8 = D_801E7514[1];
    func_801A1188(2);
    temp = D_801E7510;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801E7514 += 2;
}

void func_801ADA08(void) {
    func_801AD9A0();
    D_801E7510->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADA34);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADAAC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADB74);

void func_801ADC40(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADC48);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADC88);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADCF0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADD58);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADD70);

void func_801ADF9C(void) {
    D_801E750C->unk0 = 1;
    func_801ADD70();
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801ADFC8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE0D8);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE13C);

void func_801AE1B0(void) {
    s32 *unk8 = &D_801E750C->unk8; // a D_801E750C_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801E750C->unk0 = 0;
    D_801E7504->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE1D0);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE2DC);

void func_801AE4D4(void) {
    D_801E74F8->unk3E = (D_801E74F8->unk4A >> 9) << 7;
    D_801E7514++;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE500);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE5FC);

void func_801AE660(void) {
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE668);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE6C0);

void func_801AE718(void) {
    D_801E7514 += 2;
}

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE730);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE788);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE7FC);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE84C);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AE890);

INCLUDE_ASM("asm/ovl/effect_238/nonmatchings/effect_238", func_801AEA80);
