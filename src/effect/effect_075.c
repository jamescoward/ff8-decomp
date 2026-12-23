/**
 * @file effect_075.c
 * @brief Hell's Judgement
 */
#include "common.h"
#include "effect/effect_075.h"
#include "cd.h"
#include "battle.h"
#include "battle/bc_object9.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"
#include "psxsdk/libgte.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801D75BC_FLAG_80 0x80

#define D_801D75BC_VALUE_FF 0xFF

void func_801AFB5C(void);

void func_801AF910(void);

void func_801AD8C4(void);

void func_801AFF2C(void);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

CdReadStatus func_801A0214(void);

extern u8 D_801D83F8;

void func_801A10EC(s32 arg0);

s32 func_801AE950(s32 arg0);

void func_801A1938(u16 *arg0, s32 arg1, s32 arg2);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A008C);

static void func_801A00DC(void) {
    D_801D7518->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B0D5C;
    s32 i;


    for (i = 0; i < D_801B0D5C_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801D75BC;

search:
    val = list[i];
    if (val == D_801D75BC_VALUE_FF) {
        return;
    }
    if ((val & ~D_801D75BC_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801D75BC_VALUE_FF) {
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
    list = D_801D75BC;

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

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801D7518->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801D7518->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801D7520_Struct *p = D_801D7520;
    RECT *rect = D_801D817C;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1938);

static void func_801A19C4(u16 *arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 0x100);
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801D7518->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801D7518->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A321C);

void func_801A3410(void) {
    D_801D752C_Struct *temp = D_801D752C;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801D752C_Struct *temp = D_801D752C;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A387C);

void func_801A3978(void) {
    D_801D752C_Struct *temp = D_801D752C;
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
    D_801D7530 += 4;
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

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A3AB8);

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

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A3F88);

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

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A4014);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A453C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A47FC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A4B20);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A4DBC);

void func_801A50C4(void) {
}

void func_801A50CC(void) {
}

void func_801A50D4(void) {
}

void func_801A50DC(void) {
}

void func_801A50E4(void) {
}

void func_801A50EC(void) {
}

void func_801A50F4(void) {
}

void func_801A50FC(void) {
}

void func_801A5104(void) {
}

void func_801A510C(void) {
}

void func_801A5114(void) {
}

void func_801A511C(void) {
}

void func_801A5124(void) {
}

void func_801A512C(void) {
}

void func_801A5134(void) {
}

void func_801A513C(void) {
}

void func_801A5144(void) {
}

void func_801A514C(void) {
}

void func_801A5154(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A515C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A51A0);

void func_801A53A8(void) {
}

void func_801A53B0(void) {
}

void func_801A53B8(void) {
}

void func_801A53C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A53C8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A5410);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A5458);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A54E0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A55C4);

void func_801A564C(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A5654);

void func_801A5F10(void) {
}

void func_801A5F18(void) {
}

void func_801A5F20(void) {
}

void func_801A5F28(void) {
}

void func_801A5F30(void) {
}

void func_801A5F38(void) {
}

void func_801A5F40(void) {
}

void func_801A5F48(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A5F50);

void func_801A6124(void) {
}

void func_801A612C(void) {
}

void func_801A6134(void) {
}

void func_801A613C(void) {
}

void func_801A6144(void) {
}

void func_801A614C(void) {
}

void func_801A6154(void) {
}

void func_801A615C(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A6164);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A6344);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A6528);

void func_801A6754(void) {
}

void func_801A675C(void) {
}

void func_801A6764(void) {
}

void func_801A676C(void) {
}

void func_801A6774(void) {
}

void func_801A677C(void) {
}

void func_801A6784(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A678C);

void func_801A684C(void) {
}

void func_801A6854(void) {
}

void func_801A685C(void) {
}

void func_801A6864(void) {
}

void func_801A686C(void) {
}

void func_801A6874(void) {
}

void func_801A687C(void) {
}

void func_801A6884(void) {
}

void func_801A688C(void) {
}

void func_801A6894(void) {
}

void func_801A689C(void) {
}

void func_801A68A4(void) {
}

void func_801A68AC(void) {
}

void func_801A68B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A68BC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7004);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7384);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7720);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7B44);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7D0C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7D48);

void func_801A7DF0(void) {
}

void func_801A7DF8(void) {
}

void func_801A7E00(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7E08);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7EC4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A7F78);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A8030);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A820C);

void func_801A8570(void) {
}

void func_801A8578(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A8580);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A862C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A87E4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A8C90);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A8CE0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A8DA4);

void func_801A8F58(void) {
    D_801D7510_Struct_Unk44 *unk44;

    unk44 = D_801D7510->unk44;
    unk44->unk0 = 0;
    D_801D7530 = NULL;
    D_801D7514->unk3E = D_801D7510->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A8F90(void) {
    D_801D7514->unk3E = (D_801D7514->unk4A >> 8) << 7;
    D_801D7530++;
}

void func_801A8FBC(void) {

    D_801D7530 = (s16 *)((u8 *)D_801D7530 + D_801D7530[1]);
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A8FDC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9040);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9104);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A923C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A92B8);

void func_801A9360(void) {
    D_801D7510->unk44->unk37 = 2;
    D_801D7530++;
}

void func_801A9390(void) {
    D_801D7510->unk44->unk37 = 3;
    D_801D752C->unkB6 = D_801D7530[1];
    D_801D7530 += 2;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A93C8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9468);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A94BC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9510);

void func_801A9588(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D7530[1] < value) {
        D_801D7530 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D7530[2];
        D_801D7530 = (s16 *)((u8 *)D_801D7530 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A95E4);

void func_801A9678(void) {
    D_801D7510->unk44->unk34 = 0x7F80;
    D_801D7530++;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A96A0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9770);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A97F0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A98B0);

void func_801A9944(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A994C);

void func_801A9B04(void) {
    D_801D7530++;
}

void func_801A9B1C(void) {

    D_801D7530 = (s16 *)((u8 *)D_801D7530 + D_801D7530[1]);
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9B3C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9BA4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9C00);

void func_801A9C40(void) {
    D_801D7530 += 2;
}

void func_801A9C58(void) {
    D_801D7530 += 2;
}

void func_801A9C70(void) {
    s32 value = D_801D7530[2];

    ((D_801D7520_Struct *)((u8 *)D_801D7520 + D_801D7530[1]))->unk14 = value;
    D_801D7530 += 3;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9CA4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9D04);

void func_801A9D64(void) {
    D_801D752C->unk12 = D_801D7530[1];
    D_801D7530 += 2;
}

void func_801A9D88(void) {
    D_801D752C->unk12 = D_801D7530[1] + D_801D752C->unk1B;
    D_801D7530 += 2;
}

void func_801A9DB4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D7530[1] < value) {
        D_801D7530 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D7530[2];
        D_801D7530 = (s16 *)((u8 *)D_801D7530 + value);
    }
}

void func_801A9E10(void) {
}

void func_801A9E18(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9E20);

void func_801A9EC8(void) {
    D_801D7530++;
}

void func_801A9EE0(void) {
    D_801D7528->unk6 = D_801D7530[1];
    D_801D7530 += 2;
}

void func_801A9F10(void) {
    D_801D752C->unk48 = D_801D7530[1];
    D_801D7530 += 2;
}

void func_801A9F34(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9F3C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801A9FA4);

void func_801AA004(void) {
}

void func_801AA00C(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA014);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA154);

void func_801AA248(void) {
    s16 *p = D_801D7530;
    s32 value = p[1];

    p += 2;
    D_801D7530 = p;
    value <<= 16;
    D_801D7518->unk74 = D_801D7518->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA278);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA378);

void func_801AA41C(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA424);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA4A0);

void func_801AA654(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA65C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA8C0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA908);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA970);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AA9AC);

void func_801AAB74(void) {
    D_801D83F8 = 0;
}

void func_801AAB80(void) {
    // The script holds a single byte at this position.
    D_801D7518->unkA2 = ((u8 *)D_801D7530)[2];
    D_801D7530 += 2;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AABB0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AAC20);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AAC80);

void func_801AACF8(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801D7530++;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AAD1C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AADDC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AAE78);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AAEF0);

void func_801AAF50(void) {
    D_801D7530 += 2;
}

void func_801AAF68(void) {
    D_801D7530 += 3;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AAF80);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB00C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB080);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB190);

void func_801AB20C(void) {
}

void func_801AB214(void) {
}

void func_801AB21C(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB224);

static void func_801AB334(void) {
    s32 value = D_801D752C->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801D7530[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801D7514->unk4A >> 12) {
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
        D_801D752C->unk4A = value;
        break;
    default:
        value |= mask;
        D_801D752C->unk4A = value;
        break;
    jump:
        value = D_801D7530[2];
        D_801D7530 = (s16 *)((u8 *)D_801D7530 + value);
        return;
    skip:
        D_801D7530 += 3;
        return;
    set_unk3E:
        D_801D7514->unk3E = D_801D752C->unkC8;
        return;
    }
    D_801D7530 += 2;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB450);

void func_801AB4FC(void) {
    D_801D7530 += 2;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB514);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB568);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB5BC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB644);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB6B0);

void func_801AB710(void) {
}

void func_801AB718(void) {
    D_801D7530++;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB730);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB7A4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AB824);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ABC78);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ABD70);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ABDF0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ABE90);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ABEE0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ABFF0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC100);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC1BC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC264);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC30C);

void func_801AC3A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC3A8);

void func_801AC420(void) {
}

void func_801AC428(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC430);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC478);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC570);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC66C);

void func_801AC750(void) {
}

void func_801AC758(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC760);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AC934);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ACB50);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ACB98);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ACCE8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ACE0C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ACEEC);

void func_801ACFA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ACFA8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD160);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD1DC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD284);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD338);

void func_801AD394(void) {
    s32 value = D_801D7530[1];

    D_801D7530++;
    D_801D752C->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD3B8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD5C8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD608);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD6B8);

void func_801AD700(void) {
}

void func_801AD708(void) {
    s32 index = D_801D7510->unkF0;

    D_801D752C->unkC[index] = 0;
    D_801D752C->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD734);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD7B4);

void func_801AD8BC(void) {
}

void func_801AD8C4(void) {
    func_801A17B8(D_801D7530[1]);
    D_801D752C->unk1E = 1;
    D_801D7530 += 2;
}

void func_801AD918(void) {
    func_801AD8C4();
    D_801D752C->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AD944);

void func_801AD98C(void) {
    func_801AD8C4();
    D_801D752C->unk1E = D_801D7514->unk4A >> 12;
}

void func_801AD9C4(void) {
    func_801AD8C4();
    D_801D752C->unk1E = 9;
}

void func_801AD9F0(void) {
    func_801AD8C4();
    D_801D752C->unk1C = 5;
}

void func_801ADA1C(void) {
    func_801AD8C4();
    D_801D752C->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ADA48);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ADA88);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ADAE8);

void func_801ADB2C(void) {
    D_801D752C->unkCA |= D_801D752C_STRUCT_UNKCA_FLAG_8000;
    D_801D7530++;
}

void func_801ADB54(void) {
    D_801D752C->unkCA &= ~D_801D752C_STRUCT_UNKCA_FLAG_8000;
    D_801D7530++;
}

void func_801ADB7C(void) {
    func_801A10EC(D_801D7514->unk42);
    D_801D7530++;
}

void func_801ADBB8(void) {
    func_801A10EC(D_801D7514->unk42);
    D_801D7530++;
}

void func_801ADBF4(void) {
    func_801A114C(D_801D7514->unk42);
    D_801D7530++;
}

void func_801ADC30(void) {
    D_801D752C->unkCA = D_801D7530[1];
    D_801D7530 += 2;
}

void func_801ADC54(void) {
}

void func_801ADC5C(void) {
}

void func_801ADC64(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ADC6C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ADD18);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ADDF8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ADE84);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801ADFA8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE084);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE118);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE160);

void func_801AE2D8(void) {
}

void func_801AE2E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE2E8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE3D0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE498);

void func_801AE524(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE52C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE598);

static void func_801AE6E4(s32 arg0) {
    func_801AE950(arg0);
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE704);

void func_801AE774(void) {
    D_801D7530 += 4;
}

void func_801AE78C(void) {
    D_801D7530 += 3;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE7A4);

void func_801AE7BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE7C4);

void func_801AE86C(void) {
    D_801D752C->unk92 = D_801D7530[1];
    D_801D752C->unk9A = D_801D7530[2];
    D_801D7530 += 3;
}

void func_801AE89C(void) {
}

void func_801AE8A4(void) {
}

void func_801AE8AC(void) {
}

void func_801AE8B4(void) {
}

void func_801AE8BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE8C4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE950);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AE9F0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AEA74);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AEB48);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AEC00);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AECB4);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AED88);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AEE68);

void func_801AEEF8(void) {
    D_801D7530 += 2;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AEF10);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AF008);

void func_801AF0C4(void) {
    s32 value = D_801D7530[1];

    D_801D7530 += 2;
    D_801D752C->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AF0E8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AF22C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AF308);

void func_801AF3D4(void) {
}

void func_801AF3DC(void) {
}

void func_801AF3E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AF3EC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AF474);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AF590);

void func_801AF900(void) {
}

void func_801AF908(void) {
}

void func_801AF910(void) {
    D_801D752C->unkBC = NULL;
    D_801D752C->unkCC &= 0x2FFFFFF;
    D_801D752C->unkD8 = func_801A16FC(D_801D7530[1]);
    func_801A1188(1);
    D_801D7530 += 2;
}

void func_801AF98C(void) {
    func_801AF910();
    D_801D752C->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AF9B8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFA00);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFA98);

void func_801AFB20(void) {
    D_801D752C->unkBC = D_801D7530 + 1;
    D_801D7530 += 4;
}

void func_801AFB44(void) {
}

void func_801AFB4C(void) {
}

void func_801AFB54(void) {
}

void func_801AFB5C(void) {
    D_801D752C_Struct *temp;

    D_801D752C->unkB8 = D_801D7530[1];
    func_801A1188(2);
    temp = D_801D752C;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801D7530 += 2;
}

void func_801AFBC4(void) {
    func_801AFB5C();
    D_801D752C->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFBF0);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFC68);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFD30);

void func_801AFDFC(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFE04);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFE44);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFEAC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFF14);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801AFF2C);

void func_801B0158(void) {
    D_801D7528->unk0 = 1;
    func_801AFF2C();
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B0184);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B0294);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B02F8);

void func_801B036C(void) {
    s32 *unk8 = &D_801D7528->unk8; // a D_801D7528_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801D7528->unk0 = 0;
    D_801D7520->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B038C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B0498);

void func_801B0690(void) {
    D_801D7514->unk3E = (D_801D7514->unk4A >> 9) << 7;
    D_801D7530++;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B06BC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B07B8);

void func_801B081C(void) {
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B0824);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B087C);

void func_801B08D4(void) {
    D_801D7530 += 2;
}

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B08EC);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B0944);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B09B8);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B0A08);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B0A4C);

INCLUDE_ASM("asm/ovl/effect_075/nonmatchings/effect_075", func_801B0C3C);
