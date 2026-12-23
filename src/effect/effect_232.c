/**
 * @file effect_232.c
 * @brief Breath of Death
 */
#include "common.h"
#include "effect/effect_232.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801D9A80_FLAG_80 0x80

#define D_801D9A80_VALUE_FF 0xFF

void func_801ADF00(void);

void func_801ADBCC(void);

void func_801ABB80(void);

void func_801AE2D0(void);

s32 func_801ACC0C(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801DA8BC;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A008C);

static void func_801A00DC(void) {
    D_801D99DC->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF104;
    s32 i;


    for (i = 0; i < D_801AF104_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801D9A80;

search:
    val = list[i];
    if (val == D_801D9A80_VALUE_FF) {
        return;
    }
    if ((val & ~D_801D9A80_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801D9A80_VALUE_FF) {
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
    list = D_801D9A80;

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

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801D99DC->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801D99DC->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801D99E4_Struct *p = D_801D99E4;
    RECT *rect = D_801DA640;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801D99DC->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801D99DC->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A321C);

void func_801A3410(void) {
    D_801D99F0_Struct *temp = D_801D99F0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801D99F0_Struct *temp = D_801D99F0;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3768);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3874);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A39E8);

void func_801A3AE4(void) {
    D_801D99F0_Struct *temp = D_801D99F0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3B0C(void) {
}

void func_801A3B14(void) {
}

void func_801A3B1C(void) {
}

void func_801A3B24(void) {
}

void func_801A3B2C(void) {
}

void func_801A3B34(void) {
}

void func_801A3B3C(void) {
}

void func_801A3B44(void) {
}

void func_801A3B4C(void) {
}

void func_801A3B54(void) {
}

void func_801A3B5C(void) {
}

void func_801A3B64(void) {
}

void func_801A3B6C(void) {
}

void func_801A3B74(void) {
}

void func_801A3B7C(void) {
}

void func_801A3B84(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3B8C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3C64);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3CF4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3DD8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3E24);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3E74);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3ECC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3F74);

void func_801A3FB0(void) {
}

void func_801A3FB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A3FC0);

void func_801A4204(void) {
    D_801D99F4 += 4;
}

void func_801A421C(void) {
}

void func_801A4224(void) {
}

void func_801A422C(void) {
}

void func_801A4234(void) {
}

void func_801A423C(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4244);

void func_801A46E4(void) {
}

void func_801A46EC(void) {
}

void func_801A46F4(void) {
}

void func_801A46FC(void) {
}

void func_801A4704(void) {
}

void func_801A470C(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4714);

void func_801A4778(void) {
}

void func_801A4780(void) {
}

void func_801A4788(void) {
}

void func_801A4790(void) {
}

void func_801A4798(void) {
}

void func_801A47A0(void) {
}

void func_801A47A8(void) {
}

void func_801A47B0(void) {
}

void func_801A47B8(void) {
}

void func_801A47C0(void) {
}

void func_801A47C8(void) {
}

void func_801A47D0(void) {
}

void func_801A47D8(void) {
}

void func_801A47E0(void) {
}

void func_801A47E8(void) {
}

void func_801A47F0(void) {
}

void func_801A47F8(void) {
}

void func_801A4800(void) {
}

void func_801A4808(void) {
}

void func_801A4810(void) {
}

void func_801A4818(void) {
}

void func_801A4820(void) {
}

void func_801A4828(void) {
}

void func_801A4830(void) {
}

void func_801A4838(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4840);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4884);

void func_801A4A8C(void) {
}

void func_801A4A94(void) {
}

void func_801A4A9C(void) {
}

void func_801A4AA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4AAC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4AF4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4B3C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4BC4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4CA8);

void func_801A4D30(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A4D38);

void func_801A55F4(void) {
}

void func_801A55FC(void) {
}

void func_801A5604(void) {
}

void func_801A560C(void) {
}

void func_801A5614(void) {
}

void func_801A561C(void) {
}

void func_801A5624(void) {
}

void func_801A562C(void) {
}

void func_801A5634(void) {
}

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

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A567C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A585C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A5A40);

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

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A5C94);

void func_801A5E88(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A5E90);

void func_801A5F50(void) {
}

void func_801A5F58(void) {
}

void func_801A5F60(void) {
}

void func_801A5F68(void) {
}

void func_801A5F70(void) {
}

void func_801A5F78(void) {
}

void func_801A5F80(void) {
}

void func_801A5F88(void) {
}

void func_801A5F90(void) {
}

void func_801A5F98(void) {
}

void func_801A5FA0(void) {
}

void func_801A5FA8(void) {
}

void func_801A5FB0(void) {
}

void func_801A5FB8(void) {
}

void func_801A5FC0(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A5FC8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A6004);

void func_801A60AC(void) {
}

void func_801A60B4(void) {
}

void func_801A60BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A60C4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A6180);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A6234);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A62EC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A64C8);

void func_801A682C(void) {
}

void func_801A6834(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A683C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A68E8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A6AA0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A6F4C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A6F9C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7060);

void func_801A7214(void) {
    D_801D99D4_Struct_Unk44 *unk44;

    unk44 = D_801D99D4->unk44;
    unk44->unk0 = 0;
    D_801D99F4 = NULL;
    D_801D99D8->unk3E = D_801D99D4->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A724C(void) {
    D_801D99D8->unk3E = (D_801D99D8->unk4A >> 8) << 7;
    D_801D99F4++;
}

void func_801A7278(void) {

    D_801D99F4 = (s16 *)((u8 *)D_801D99F4 + D_801D99F4[1]);
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7298);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A72FC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A73C0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A74F8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7574);

void func_801A761C(void) {
    D_801D99D4->unk44->unk37 = 2;
    D_801D99F4++;
}

void func_801A764C(void) {
    D_801D99D4->unk44->unk37 = 3;
    D_801D99F0->unkB6 = D_801D99F4[1];
    D_801D99F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7684);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7724);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7778);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A77CC);

void func_801A7844(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D99F4[1] < value) {
        D_801D99F4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D99F4[2];
        D_801D99F4 = (s16 *)((u8 *)D_801D99F4 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A78A0);

void func_801A7934(void) {
    D_801D99D4->unk44->unk34 = 0x7F80;
    D_801D99F4++;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A795C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7A2C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7AAC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7B6C);

void func_801A7C00(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7C08);

void func_801A7DC0(void) {
    D_801D99F4++;
}

void func_801A7DD8(void) {

    D_801D99F4 = (s16 *)((u8 *)D_801D99F4 + D_801D99F4[1]);
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7DF8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7E60);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7EBC);

void func_801A7EFC(void) {
    D_801D99F4 += 2;
}

void func_801A7F14(void) {
    D_801D99F4 += 2;
}

void func_801A7F2C(void) {
    s32 value = D_801D99F4[2];

    ((D_801D99E4_Struct *)((u8 *)D_801D99E4 + D_801D99F4[1]))->unk14 = value;
    D_801D99F4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7F60);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A7FC0);

void func_801A8020(void) {
    D_801D99F0->unk12 = D_801D99F4[1];
    D_801D99F4 += 2;
}

void func_801A8044(void) {
    D_801D99F0->unk12 = D_801D99F4[1] + D_801D99F0->unk1B;
    D_801D99F4 += 2;
}

void func_801A8070(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D99F4[1] < value) {
        D_801D99F4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D99F4[2];
        D_801D99F4 = (s16 *)((u8 *)D_801D99F4 + value);
    }
}

void func_801A80CC(void) {
}

void func_801A80D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A80DC);

void func_801A8184(void) {
    D_801D99F4++;
}

void func_801A819C(void) {
    D_801D99EC->unk6 = D_801D99F4[1];
    D_801D99F4 += 2;
}

void func_801A81CC(void) {
    D_801D99F0->unk48 = D_801D99F4[1];
    D_801D99F4 += 2;
}

void func_801A81F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A81F8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8260);

void func_801A82C0(void) {
}

void func_801A82C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A82D0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8410);

void func_801A8504(void) {
    s16 *p = D_801D99F4;
    s32 value = p[1];

    p += 2;
    D_801D99F4 = p;
    value <<= 16;
    D_801D99DC->unk74 = D_801D99DC->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8534);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8634);

void func_801A86D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A86E0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A875C);

void func_801A8910(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8918);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8B7C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8BC4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8C2C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8C68);

void func_801A8E30(void) {
    D_801DA8BC = 0;
}

void func_801A8E3C(void) {
    // The script holds a single byte at this position.
    D_801D99DC->unkA2 = ((u8 *)D_801D99F4)[2];
    D_801D99F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8E6C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8EDC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8F3C);

void func_801A8FB4(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801D99F4++;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A8FD8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A9098);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A9134);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A91AC);

void func_801A920C(void) {
    D_801D99F4 += 2;
}

void func_801A9224(void) {
    D_801D99F4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A923C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A92C8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A933C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A944C);

void func_801A94C8(void) {
}

void func_801A94D0(void) {
}

void func_801A94D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A94E0);

static void func_801A95F0(void) {
    s32 value = D_801D99F0->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801D99F4[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801D99D8->unk4A >> 12) {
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
        D_801D99F0->unk4A = value;
        break;
    default:
        value |= mask;
        D_801D99F0->unk4A = value;
        break;
    jump:
        value = D_801D99F4[2];
        D_801D99F4 = (s16 *)((u8 *)D_801D99F4 + value);
        return;
    skip:
        D_801D99F4 += 3;
        return;
    set_unk3E:
        D_801D99D8->unk3E = D_801D99F0->unkC8;
        return;
    }
    D_801D99F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A970C);

void func_801A97B8(void) {
    D_801D99F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A97D0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A9824);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A9878);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A9900);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A996C);

void func_801A99CC(void) {
}

void func_801A99D4(void) {
    D_801D99F4++;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A99EC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A9A60);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A9AE0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801A9F34);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA02C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA0AC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA14C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA19C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA2AC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA3BC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA478);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA520);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA5C8);

void func_801AA65C(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA664);

void func_801AA6DC(void) {
}

void func_801AA6E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA6EC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA734);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA82C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AA928);

void func_801AAA0C(void) {
}

void func_801AAA14(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AAA1C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AABF0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AAE0C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AAE54);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AAFA4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB0C8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB1A8);

void func_801AB25C(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB264);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB41C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB498);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB540);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB5F4);

void func_801AB650(void) {
    s32 value = D_801D99F4[1];

    D_801D99F4++;
    D_801D99F0->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB674);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB884);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB8C4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB974);

void func_801AB9BC(void) {
}

void func_801AB9C4(void) {
    s32 index = D_801D99D4->unkF0;

    D_801D99F0->unkC[index] = 0;
    D_801D99F0->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AB9F0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ABA70);

void func_801ABB78(void) {
}

void func_801ABB80(void) {
    func_801A17B8(D_801D99F4[1]);
    D_801D99F0->unk1E = 1;
    D_801D99F4 += 2;
}

void func_801ABBD4(void) {
    func_801ABB80();
    D_801D99F0->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ABC00);

void func_801ABC48(void) {
    func_801ABB80();
    D_801D99F0->unk1E = D_801D99D8->unk4A >> 12;
}

void func_801ABC80(void) {
    func_801ABB80();
    D_801D99F0->unk1E = 9;
}

void func_801ABCAC(void) {
    func_801ABB80();
    D_801D99F0->unk1C = 5;
}

void func_801ABCD8(void) {
    func_801ABB80();
    D_801D99F0->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ABD04);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ABD44);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ABDA4);

void func_801ABDE8(void) {
    D_801D99F0->unkCA |= D_801D99F0_STRUCT_UNKCA_FLAG_8000;
    D_801D99F4++;
}

void func_801ABE10(void) {
    D_801D99F0->unkCA &= ~D_801D99F0_STRUCT_UNKCA_FLAG_8000;
    D_801D99F4++;
}

void func_801ABE38(void) {
    func_801A10EC(D_801D99D8->unk42);
    D_801D99F4++;
}

void func_801ABE74(void) {
    func_801A10EC(D_801D99D8->unk42);
    D_801D99F4++;
}

void func_801ABEB0(void) {
    func_801A114C(D_801D99D8->unk42);
    D_801D99F4++;
}

void func_801ABEEC(void) {
    D_801D99F0->unkCA = D_801D99F4[1];
    D_801D99F4 += 2;
}

void func_801ABF10(void) {
}

void func_801ABF18(void) {
}

void func_801ABF20(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ABF28);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ABFD4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC0B4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC140);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC264);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC340);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC3D4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC41C);

void func_801AC594(void) {
}

void func_801AC59C(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC5A4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC68C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC754);

void func_801AC7E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC7E8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC854);

static void func_801AC9A0(s32 arg0) {
    func_801ACC0C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AC9C0);

void func_801ACA30(void) {
    D_801D99F4 += 4;
}

void func_801ACA48(void) {
    D_801D99F4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACA60);

void func_801ACA78(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACA80);

void func_801ACB28(void) {
    D_801D99F0->unk92 = D_801D99F4[1];
    D_801D99F0->unk9A = D_801D99F4[2];
    D_801D99F4 += 3;
}

void func_801ACB58(void) {
}

void func_801ACB60(void) {
}

void func_801ACB68(void) {
}

void func_801ACB70(void) {
}

void func_801ACB78(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACB80);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACC0C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACCAC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACD30);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACE04);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACEBC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ACF70);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD044);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD124);

void func_801AD1B4(void) {
    D_801D99F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD1CC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD2C4);

void func_801AD380(void) {
    s32 value = D_801D99F4[1];

    D_801D99F4 += 2;
    D_801D99F0->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD3A4);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD4E8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD5C4);

void func_801AD690(void) {
}

void func_801AD698(void) {
}

void func_801AD6A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD6A8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD730);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AD84C);

void func_801ADBBC(void) {
}

void func_801ADBC4(void) {
}

void func_801ADBCC(void) {
    D_801D99F0->unkBC = NULL;
    D_801D99F0->unkCC &= 0x2FFFFFF;
    D_801D99F0->unkD8 = func_801A16FC(D_801D99F4[1]);
    func_801A1188(1);
    D_801D99F4 += 2;
}

void func_801ADC48(void) {
    func_801ADBCC();
    D_801D99F0->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ADC74);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ADCBC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ADD54);

void func_801ADDDC(void) {
    D_801D99F0->unkBC = D_801D99F4 + 1;
    D_801D99F4 += 4;
}

void func_801ADE00(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ADE08);

void func_801ADEF8(void) {
}

void func_801ADF00(void) {
    D_801D99F0_Struct *temp;

    D_801D99F0->unkB8 = D_801D99F4[1];
    func_801A1188(2);
    temp = D_801D99F0;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801D99F4 += 2;
}

void func_801ADF68(void) {
    func_801ADF00();
    D_801D99F0->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801ADF94);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE00C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE0D4);

void func_801AE1A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE1A8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE1E8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE250);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE2B8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE2D0);

void func_801AE4FC(void) {
    D_801D99EC->unk0 = 1;
    func_801AE2D0();
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE528);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE638);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE69C);

void func_801AE710(void) {
    s32 *unk8 = &D_801D99EC->unk8; // a D_801D99EC_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801D99EC->unk0 = 0;
    D_801D99E4->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE730);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AE83C);

void func_801AEA34(void) {
    D_801D99D8->unk3E = (D_801D99D8->unk4A >> 9) << 7;
    D_801D99F4++;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AEA60);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AEB5C);

void func_801AEBC0(void) {
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AEBC8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AEC20);

void func_801AEC78(void) {
    D_801D99F4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AEC90);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AECE8);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AED5C);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AEDAC);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AEDF0);

INCLUDE_ASM("asm/ovl/effect_232/nonmatchings/effect_232", func_801AEFE0);
