/**
 * @file effect_221.c
 * @brief Apocalypse
 */
#include "common.h"
#include "effect/effect_221.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801C6050_FLAG_80 0x80

#define D_801C6050_VALUE_FF 0xFF

void func_801B200C(void);

void func_801B1A3C(void);

void func_801AF9F0(void);

void func_801B23DC(void);

s32 func_801B0A7C(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801C6E8C;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A008C);

static void func_801A00DC(void) {
    D_801C5FAC->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B3280;
    s32 i;


    for (i = 0; i < D_801B3280_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C6050;

search:
    val = list[i];
    if (val == D_801C6050_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C6050_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C6050_VALUE_FF) {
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
    list = D_801C6050;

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

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801C5FAC->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C5FAC->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801C5FB4_Struct *p = D_801C5FB4;
    RECT *rect = D_801C6C10;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801C5FAC->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C5FAC->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A321C);

void func_801A3410(void) {
    D_801C5FC0_Struct *temp = D_801C5FC0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801C5FC0_Struct *temp = D_801C5FC0;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3688);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3758);

void func_801A3828(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3830);

void func_801A393C(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3944);

void func_801A3A40(void) {
    D_801C5FC0_Struct *temp = D_801C5FC0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3A68(void) {
}

void func_801A3A70(void) {
}

void func_801A3A78(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3A80);

void func_801A3BE0(void) {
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

void func_801A3C10(void) {
}

void func_801A3C18(void) {
}

void func_801A3C20(void) {
}

void func_801A3C28(void) {
}

void func_801A3C30(void) {
}

void func_801A3C38(void) {
}

void func_801A3C40(void) {
}

void func_801A3C48(void) {
}

void func_801A3C50(void) {
}

void func_801A3C58(void) {
}

void func_801A3C60(void) {
}

void func_801A3C68(void) {
}

void func_801A3C70(void) {
}

void func_801A3C78(void) {
}

void func_801A3C80(void) {
}

void func_801A3C88(void) {
}

void func_801A3C90(void) {
}

void func_801A3C98(void) {
    D_801C5FC4 += 4;
}

void func_801A3CB0(void) {
}

void func_801A3CB8(void) {
}

void func_801A3CC0(void) {
}

void func_801A3CC8(void) {
}

void func_801A3CD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A3CD8);

void func_801A4178(void) {
}

void func_801A4180(void) {
}

void func_801A4188(void) {
}

void func_801A4190(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A4198);

void func_801A42F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A42FC);

void func_801A4360(void) {
}

void func_801A4368(void) {
}

void func_801A4370(void) {
}

void func_801A4378(void) {
}

void func_801A4380(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A4388);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A48B0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A4B70);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A4E94);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A5130);

void func_801A5438(void) {
}

void func_801A5440(void) {
}

void func_801A5448(void) {
}

void func_801A5450(void) {
}

void func_801A5458(void) {
}

void func_801A5460(void) {
}

void func_801A5468(void) {
}

void func_801A5470(void) {
}

void func_801A5478(void) {
}

void func_801A5480(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A5488);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6318);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A637C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A64BC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A654C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A65E0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A679C);

void func_801A6A44(void) {
}

void func_801A6A4C(void) {
}

void func_801A6A54(void) {
}

void func_801A6A5C(void) {
}

void func_801A6A64(void) {
}

void func_801A6A6C(void) {
}

void func_801A6A74(void) {
}

void func_801A6A7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6A84);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6AC8);

void func_801A6CD0(void) {
}

void func_801A6CD8(void) {
}

void func_801A6CE0(void) {
}

void func_801A6CE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6CF0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6D38);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6D80);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6E08);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6EEC);

void func_801A6F74(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A6F7C);

void func_801A7838(void) {
}

void func_801A7840(void) {
}

void func_801A7848(void) {
}

void func_801A7850(void) {
}

void func_801A7858(void) {
}

void func_801A7860(void) {
}

void func_801A7868(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A7870);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A7A34);

void func_801A7C08(void) {
}

void func_801A7C10(void) {
}

void func_801A7C18(void) {
}

void func_801A7C20(void) {
}

void func_801A7C28(void) {
}

void func_801A7C30(void) {
}

void func_801A7C38(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A7C40);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A7DD8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A7FB8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A819C);

void func_801A83C8(void) {
}

void func_801A83D0(void) {
}

void func_801A83D8(void) {
}

void func_801A83E0(void) {
}

void func_801A83E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A83F0);

void func_801A85E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A85EC);

void func_801A86AC(void) {
}

void func_801A86B4(void) {
}

void func_801A86BC(void) {
}

void func_801A86C4(void) {
}

void func_801A86CC(void) {
}

void func_801A86D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A86DC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A8BE0);

void func_801A9108(void) {
}

void func_801A9110(void) {
}

void func_801A9118(void) {
}

void func_801A9120(void) {
}

void func_801A9128(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A9130);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A9640);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A9818);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A9CF0);

void func_801A9E30(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A9E38);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A9E74);

void func_801A9F1C(void) {
}

void func_801A9F24(void) {
}

void func_801A9F2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A9F34);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801A9FF0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AA0A4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AA15C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AA338);

void func_801AA69C(void) {
}

void func_801AA6A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AA6AC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AA758);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AA910);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AADBC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AAE0C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AAED0);

void func_801AB084(void) {
    D_801C5FA4_Struct_Unk44 *unk44;

    unk44 = D_801C5FA4->unk44;
    unk44->unk0 = 0;
    D_801C5FC4 = NULL;
    D_801C5FA8->unk3E = D_801C5FA4->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801AB0BC(void) {
    D_801C5FA8->unk3E = (D_801C5FA8->unk4A >> 8) << 7;
    D_801C5FC4++;
}

void func_801AB0E8(void) {

    D_801C5FC4 = (s16 *)((u8 *)D_801C5FC4 + D_801C5FC4[1]);
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB108);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB16C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB230);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB368);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB3E4);

void func_801AB48C(void) {
    D_801C5FA4->unk44->unk37 = 2;
    D_801C5FC4++;
}

void func_801AB4BC(void) {
    D_801C5FA4->unk44->unk37 = 3;
    D_801C5FC0->unkB6 = D_801C5FC4[1];
    D_801C5FC4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB4F4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB594);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB5E8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB63C);

void func_801AB6B4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C5FC4[1] < value) {
        D_801C5FC4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C5FC4[2];
        D_801C5FC4 = (s16 *)((u8 *)D_801C5FC4 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB710);

void func_801AB7A4(void) {
    D_801C5FA4->unk44->unk34 = 0x7F80;
    D_801C5FC4++;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB7CC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB89C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB91C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AB9DC);

void func_801ABA70(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ABA78);

void func_801ABC30(void) {
    D_801C5FC4++;
}

void func_801ABC48(void) {

    D_801C5FC4 = (s16 *)((u8 *)D_801C5FC4 + D_801C5FC4[1]);
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ABC68);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ABCD0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ABD2C);

void func_801ABD6C(void) {
    D_801C5FC4 += 2;
}

void func_801ABD84(void) {
    D_801C5FC4 += 2;
}

void func_801ABD9C(void) {
    s32 value = D_801C5FC4[2];

    ((D_801C5FB4_Struct *)((u8 *)D_801C5FB4 + D_801C5FC4[1]))->unk14 = value;
    D_801C5FC4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ABDD0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ABE30);

void func_801ABE90(void) {
    D_801C5FC0->unk12 = D_801C5FC4[1];
    D_801C5FC4 += 2;
}

void func_801ABEB4(void) {
    D_801C5FC0->unk12 = D_801C5FC4[1] + D_801C5FC0->unk1B;
    D_801C5FC4 += 2;
}

void func_801ABEE0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C5FC4[1] < value) {
        D_801C5FC4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C5FC4[2];
        D_801C5FC4 = (s16 *)((u8 *)D_801C5FC4 + value);
    }
}

void func_801ABF3C(void) {
}

void func_801ABF44(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ABF4C);

void func_801ABFF4(void) {
    D_801C5FC4++;
}

void func_801AC00C(void) {
    D_801C5FBC->unk6 = D_801C5FC4[1];
    D_801C5FC4 += 2;
}

void func_801AC03C(void) {
    D_801C5FC0->unk48 = D_801C5FC4[1];
    D_801C5FC4 += 2;
}

void func_801AC060(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC068);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC0D0);

void func_801AC130(void) {
}

void func_801AC138(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC140);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC280);

void func_801AC374(void) {
    s16 *p = D_801C5FC4;
    s32 value = p[1];

    p += 2;
    D_801C5FC4 = p;
    value <<= 16;
    D_801C5FAC->unk74 = D_801C5FAC->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC3A4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC4A4);

void func_801AC548(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC550);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC5CC);

void func_801AC780(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC788);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AC9EC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACA34);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACA9C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACAD8);

void func_801ACCA0(void) {
    D_801C6E8C = 0;
}

void func_801ACCAC(void) {
    // The script holds a single byte at this position.
    D_801C5FAC->unkA2 = ((u8 *)D_801C5FC4)[2];
    D_801C5FC4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACCDC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACD4C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACDAC);

void func_801ACE24(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C5FC4++;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACE48);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACF08);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ACFA4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD01C);

void func_801AD07C(void) {
    D_801C5FC4 += 2;
}

void func_801AD094(void) {
    D_801C5FC4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD0AC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD138);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD1AC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD2BC);

void func_801AD338(void) {
}

void func_801AD340(void) {
}

void func_801AD348(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD350);

static void func_801AD460(void) {
    s32 value = D_801C5FC0->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C5FC4[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C5FA8->unk4A >> 12) {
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
        D_801C5FC0->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C5FC0->unk4A = value;
        break;
    jump:
        value = D_801C5FC4[2];
        D_801C5FC4 = (s16 *)((u8 *)D_801C5FC4 + value);
        return;
    skip:
        D_801C5FC4 += 3;
        return;
    set_unk3E:
        D_801C5FA8->unk3E = D_801C5FC0->unkC8;
        return;
    }
    D_801C5FC4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD57C);

void func_801AD628(void) {
    D_801C5FC4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD640);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD694);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD6E8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD770);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD7DC);

void func_801AD83C(void) {
}

void func_801AD844(void) {
    D_801C5FC4++;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD85C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD8D0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AD950);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ADDA4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ADE9C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ADF1C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801ADFBC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE00C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE11C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE22C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE2E8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE390);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE438);

void func_801AE4CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE4D4);

void func_801AE54C(void) {
}

void func_801AE554(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE55C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE5A4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE69C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE798);

void func_801AE87C(void) {
}

void func_801AE884(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AE88C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AEA60);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AEC7C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AECC4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AEE14);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AEF38);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF018);

void func_801AF0CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF0D4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF28C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF308);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF3B0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF464);

void func_801AF4C0(void) {
    s32 value = D_801C5FC4[1];

    D_801C5FC4++;
    D_801C5FC0->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF4E4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF6F4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF734);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF7E4);

void func_801AF82C(void) {
}

void func_801AF834(void) {
    s32 index = D_801C5FA4->unkF0;

    D_801C5FC0->unkC[index] = 0;
    D_801C5FC0->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF860);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AF8E0);

void func_801AF9E8(void) {
}

void func_801AF9F0(void) {
    func_801A17B8(D_801C5FC4[1]);
    D_801C5FC0->unk1E = 1;
    D_801C5FC4 += 2;
}

void func_801AFA44(void) {
    func_801AF9F0();
    D_801C5FC0->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AFA70);

void func_801AFAB8(void) {
    func_801AF9F0();
    D_801C5FC0->unk1E = D_801C5FA8->unk4A >> 12;
}

void func_801AFAF0(void) {
    func_801AF9F0();
    D_801C5FC0->unk1E = 9;
}

void func_801AFB1C(void) {
    func_801AF9F0();
    D_801C5FC0->unk1C = 5;
}

void func_801AFB48(void) {
    func_801AF9F0();
    D_801C5FC0->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AFB74);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AFBB4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AFC14);

void func_801AFC58(void) {
    D_801C5FC0->unkCA |= D_801C5FC0_STRUCT_UNKCA_FLAG_8000;
    D_801C5FC4++;
}

void func_801AFC80(void) {
    D_801C5FC0->unkCA &= ~D_801C5FC0_STRUCT_UNKCA_FLAG_8000;
    D_801C5FC4++;
}

void func_801AFCA8(void) {
    func_801A10EC(D_801C5FA8->unk42);
    D_801C5FC4++;
}

void func_801AFCE4(void) {
    func_801A10EC(D_801C5FA8->unk42);
    D_801C5FC4++;
}

void func_801AFD20(void) {
    func_801A114C(D_801C5FA8->unk42);
    D_801C5FC4++;
}

void func_801AFD5C(void) {
    D_801C5FC0->unkCA = D_801C5FC4[1];
    D_801C5FC4 += 2;
}

void func_801AFD80(void) {
}

void func_801AFD88(void) {
}

void func_801AFD90(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AFD98);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AFE44);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AFF24);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801AFFB0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B00D4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B01B0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0244);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B028C);

void func_801B0404(void) {
}

void func_801B040C(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0414);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B04FC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B05C4);

void func_801B0650(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0658);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B06C4);

static void func_801B0810(s32 arg0) {
    func_801B0A7C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0830);

void func_801B08A0(void) {
    D_801C5FC4 += 4;
}

void func_801B08B8(void) {
    D_801C5FC4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B08D0);

void func_801B08E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B08F0);

void func_801B0998(void) {
    D_801C5FC0->unk92 = D_801C5FC4[1];
    D_801C5FC0->unk9A = D_801C5FC4[2];
    D_801C5FC4 += 3;
}

void func_801B09C8(void) {
}

void func_801B09D0(void) {
}

void func_801B09D8(void) {
}

void func_801B09E0(void) {
}

void func_801B09E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B09F0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0A7C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0B1C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0BA0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0C74);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0D2C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0DE0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0EB4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B0F94);

void func_801B1024(void) {
    D_801C5FC4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B103C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1134);

void func_801B11F0(void) {
    s32 value = D_801C5FC4[1];

    D_801C5FC4 += 2;
    D_801C5FC0->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1214);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1358);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1434);

void func_801B1500(void) {
}

void func_801B1508(void) {
}

void func_801B1510(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1518);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B15A0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B16BC);

void func_801B1A2C(void) {
}

void func_801B1A34(void) {
}

void func_801B1A3C(void) {
    D_801C5FC0->unkBC = NULL;
    D_801C5FC0->unkCC &= 0x2FFFFFF;
    D_801C5FC0->unkD8 = func_801A16FC(D_801C5FC4[1]);
    func_801A1188(1);
    D_801C5FC4 += 2;
}

void func_801B1AB8(void) {
    func_801B1A3C();
    D_801C5FC0->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1AE4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1B2C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1BC4);

void func_801B1C4C(void) {
    D_801C5FC0->unkBC = D_801C5FC4 + 1;
    D_801C5FC4 += 4;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B1C70);

void func_801B1FFC(void) {
}

void func_801B2004(void) {
}

void func_801B200C(void) {
    D_801C5FC0_Struct *temp;

    D_801C5FC0->unkB8 = D_801C5FC4[1];
    func_801A1188(2);
    temp = D_801C5FC0;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C5FC4 += 2;
}

void func_801B2074(void) {
    func_801B200C();
    D_801C5FC0->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B20A0);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2118);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B21E0);

void func_801B22AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B22B4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B22F4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B235C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B23C4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B23DC);

void func_801B2608(void) {
    D_801C5FBC->unk0 = 1;
    func_801B23DC();
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2634);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2744);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B27A8);

void func_801B281C(void) {
    s32 *unk8 = &D_801C5FBC->unk8; // a D_801C5FBC_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C5FBC->unk0 = 0;
    D_801C5FB4->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B283C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2948);

void func_801B2B40(void) {
    D_801C5FA8->unk3E = (D_801C5FA8->unk4A >> 9) << 7;
    D_801C5FC4++;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2B6C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2C68);

void func_801B2CCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2CD4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2D2C);

void func_801B2D84(void) {
    D_801C5FC4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2D9C);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2DF4);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2E68);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2EB8);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B2EFC);

INCLUDE_ASM("asm/ovl/effect_221/nonmatchings/effect_221", func_801B30EC);
