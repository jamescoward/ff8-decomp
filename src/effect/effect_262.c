/**
 * @file effect_262.c
 * @brief Blood Pain
 */
#include "common.h"
#include "effect/effect_262.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801E1484_FLAG_80 0x80

#define D_801E1484_VALUE_FF 0xFF

void func_801ADFBC(void);

void func_801ADD70(void);

void func_801ABD24(void);

void func_801AE38C(void);

s32 func_801ACDB0(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801E22C0;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A008C);

static void func_801A00DC(void) {
    D_801E13E0->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF228;
    s32 i;


    for (i = 0; i < D_801AF228_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801E1484;

search:
    val = list[i];
    if (val == D_801E1484_VALUE_FF) {
        return;
    }
    if ((val & ~D_801E1484_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801E1484_VALUE_FF) {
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
    list = D_801E1484;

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

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801E13E0->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801E13E0->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801E13E8_Struct *p = D_801E13E8;
    RECT *rect = D_801E2044;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801E13E0->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801E13E0->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A321C);

void func_801A3410(void) {
    D_801E13F4_Struct *temp = D_801E13F4;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801E13F4_Struct *temp = D_801E13F4;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A387C);

void func_801A3978(void) {
    D_801E13F4_Struct *temp = D_801E13F4;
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

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A3A60);

void func_801A3AEC(void) {
}

void func_801A3AF4(void) {
}

void func_801A3AFC(void) {
    D_801E13F8 += 4;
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

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A3B3C);

void func_801A3FDC(void) {
}

void func_801A3FE4(void) {
}

void func_801A3FEC(void) {
}

void func_801A3FF4(void) {
}

void func_801A3FFC(void) {
}

void func_801A4004(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A400C);

void func_801A4070(void) {
}

void func_801A4078(void) {
}

void func_801A4080(void) {
}

void func_801A4088(void) {
}

void func_801A4090(void) {
}

void func_801A4098(void) {
}

void func_801A40A0(void) {
}

void func_801A40A8(void) {
}

void func_801A40B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A40B8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A41A0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4258);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A430C);

void func_801A4A10(void) {
}

void func_801A4A18(void) {
}

void func_801A4A20(void) {
}

void func_801A4A28(void) {
}

void func_801A4A30(void) {
}

void func_801A4A38(void) {
}

void func_801A4A40(void) {
}

void func_801A4A48(void) {
}

void func_801A4A50(void) {
}

void func_801A4A58(void) {
}

void func_801A4A60(void) {
}

void func_801A4A68(void) {
}

void func_801A4A70(void) {
}

void func_801A4A78(void) {
}

void func_801A4A80(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4A88);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4ACC);

void func_801A4CD4(void) {
}

void func_801A4CDC(void) {
}

void func_801A4CE4(void) {
}

void func_801A4CEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4CF4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4D3C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4D84);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4E0C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4EF0);

void func_801A4F78(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A4F80);

void func_801A583C(void) {
}

void func_801A5844(void) {
}

void func_801A584C(void) {
}

void func_801A5854(void) {
}

void func_801A585C(void) {
}

void func_801A5864(void) {
}

void func_801A586C(void) {
}

void func_801A5874(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A587C);

void func_801A5A50(void) {
}

void func_801A5A58(void) {
}

void func_801A5A60(void) {
}

void func_801A5A68(void) {
}

void func_801A5A70(void) {
}

void func_801A5A78(void) {
}

void func_801A5A80(void) {
}

void func_801A5A88(void) {
}

void func_801A5A90(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A5A98);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A5C7C);

void func_801A5EA8(void) {
}

void func_801A5EB0(void) {
}

void func_801A5EB8(void) {
}

void func_801A5EC0(void) {
}

void func_801A5EC8(void) {
}

void func_801A5ED0(void) {
}

void func_801A5ED8(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A5EE0);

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

void func_801A5FC8(void) {
}

void func_801A5FD0(void) {
}

void func_801A5FD8(void) {
}

void func_801A5FE0(void) {
}

void func_801A5FE8(void) {
}

void func_801A5FF0(void) {
}

void func_801A5FF8(void) {
}

void func_801A6000(void) {
}

void func_801A6008(void) {
}

void func_801A6010(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6018);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6054);

void func_801A60FC(void) {
}

void func_801A6104(void) {
}

void func_801A610C(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6114);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A61D0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6284);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A633C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6518);

void func_801A687C(void) {
}

void func_801A6884(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A688C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6938);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6AF0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6F9C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A6FEC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A70B0);

void func_801A7264(void) {
    D_801E13D8_Struct_Unk44 *unk44;

    unk44 = D_801E13D8->unk44;
    unk44->unk0 = 0;
    D_801E13F8 = NULL;
    D_801E13DC->unk3E = D_801E13D8->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A729C(void) {
    D_801E13DC->unk3E = (D_801E13DC->unk4A >> 8) << 7;
    D_801E13F8++;
}

void func_801A72C8(void) {

    D_801E13F8 = (s16 *)((u8 *)D_801E13F8 + D_801E13F8[1]);
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A72E8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A734C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7410);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7548);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A75C4);

void func_801A766C(void) {
    D_801E13D8->unk44->unk37 = 2;
    D_801E13F8++;
}

void func_801A769C(void) {
    D_801E13D8->unk44->unk37 = 3;
    D_801E13F4->unkB6 = D_801E13F8[1];
    D_801E13F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A76D4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7774);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A77C8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A781C);

void func_801A7894(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E13F8[1] < value) {
        D_801E13F8 += 3;
    } else {
        // The offset is in bytes.
        value = D_801E13F8[2];
        D_801E13F8 = (s16 *)((u8 *)D_801E13F8 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A78F0);

void func_801A7984(void) {
    D_801E13D8->unk44->unk34 = 0x7F80;
    D_801E13F8++;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A79AC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7A7C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7AFC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7BBC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7C50);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7D28);

void func_801A7EE0(void) {
    D_801E13F8++;
}

void func_801A7EF8(void) {

    D_801E13F8 = (s16 *)((u8 *)D_801E13F8 + D_801E13F8[1]);
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7F18);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7F80);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A7FDC);

void func_801A801C(void) {
    D_801E13F8 += 2;
}

void func_801A8034(void) {
    D_801E13F8 += 2;
}

void func_801A804C(void) {
    s32 value = D_801E13F8[2];

    ((D_801E13E8_Struct *)((u8 *)D_801E13E8 + D_801E13F8[1]))->unk14 = value;
    D_801E13F8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8080);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A80E0);

void func_801A8140(void) {
    D_801E13F4->unk12 = D_801E13F8[1];
    D_801E13F8 += 2;
}

void func_801A8164(void) {
    D_801E13F4->unk12 = D_801E13F8[1] + D_801E13F4->unk1B;
    D_801E13F8 += 2;
}

void func_801A8190(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E13F8[1] < value) {
        D_801E13F8 += 3;
    } else {
        // The offset is in bytes.
        value = D_801E13F8[2];
        D_801E13F8 = (s16 *)((u8 *)D_801E13F8 + value);
    }
}

void func_801A81EC(void) {
}

void func_801A81F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A81FC);

void func_801A82A4(void) {
    D_801E13F8++;
}

void func_801A82BC(void) {
    D_801E13F0->unk6 = D_801E13F8[1];
    D_801E13F8 += 2;
}

void func_801A82EC(void) {
    D_801E13F4->unk48 = D_801E13F8[1];
    D_801E13F8 += 2;
}

void func_801A8310(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8318);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8380);

void func_801A83E0(void) {
}

void func_801A83E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A83F0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8530);

void func_801A8624(void) {
    s16 *p = D_801E13F8;
    s32 value = p[1];

    p += 2;
    D_801E13F8 = p;
    value <<= 16;
    D_801E13E0->unk74 = D_801E13E0->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8654);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8754);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A87F8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8884);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8900);

void func_801A8AB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8ABC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8D20);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8D68);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8DD0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A8E0C);

void func_801A8FD4(void) {
    D_801E22C0 = 0;
}

void func_801A8FE0(void) {
    // The script holds a single byte at this position.
    D_801E13E0->unkA2 = ((u8 *)D_801E13F8)[2];
    D_801E13F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9010);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9080);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A90E0);

void func_801A9158(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801E13F8++;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A917C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A923C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A92D8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9350);

void func_801A93B0(void) {
    D_801E13F8 += 2;
}

void func_801A93C8(void) {
    D_801E13F8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A93E0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A946C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A94E0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A95F0);

void func_801A966C(void) {
}

void func_801A9674(void) {
}

void func_801A967C(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9684);

static void func_801A9794(void) {
    s32 value = D_801E13F4->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801E13F8[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801E13DC->unk4A >> 12) {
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
        D_801E13F4->unk4A = value;
        break;
    default:
        value |= mask;
        D_801E13F4->unk4A = value;
        break;
    jump:
        value = D_801E13F8[2];
        D_801E13F8 = (s16 *)((u8 *)D_801E13F8 + value);
        return;
    skip:
        D_801E13F8 += 3;
        return;
    set_unk3E:
        D_801E13DC->unk3E = D_801E13F4->unkC8;
        return;
    }
    D_801E13F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A98B0);

void func_801A995C(void) {
    D_801E13F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9974);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A99C8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9A1C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9AA4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9B10);

void func_801A9B70(void) {
}

void func_801A9B78(void) {
    D_801E13F8++;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9B90);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9C04);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801A9C84);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA0D8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA1D0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA250);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA2F0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA340);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA450);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA560);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA61C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA6C4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA76C);

void func_801AA800(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA808);

void func_801AA880(void) {
}

void func_801AA888(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA890);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA8D8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AA9D0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AAACC);

void func_801AABB0(void) {
}

void func_801AABB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AABC0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AAD94);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AAFB0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AAFF8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB148);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB26C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB34C);

void func_801AB400(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB408);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB5C0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB63C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB6E4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB798);

void func_801AB7F4(void) {
    s32 value = D_801E13F8[1];

    D_801E13F8++;
    D_801E13F4->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AB818);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABA28);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABA68);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABB18);

void func_801ABB60(void) {
}

void func_801ABB68(void) {
    s32 index = D_801E13D8->unkF0;

    D_801E13F4->unkC[index] = 0;
    D_801E13F4->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABB94);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABC14);

void func_801ABD1C(void) {
}

void func_801ABD24(void) {
    func_801A17B8(D_801E13F8[1]);
    D_801E13F4->unk1E = 1;
    D_801E13F8 += 2;
}

void func_801ABD78(void) {
    func_801ABD24();
    D_801E13F4->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABDA4);

void func_801ABDEC(void) {
    func_801ABD24();
    D_801E13F4->unk1E = D_801E13DC->unk4A >> 12;
}

void func_801ABE24(void) {
    func_801ABD24();
    D_801E13F4->unk1E = 9;
}

void func_801ABE50(void) {
    func_801ABD24();
    D_801E13F4->unk1C = 5;
}

void func_801ABE7C(void) {
    func_801ABD24();
    D_801E13F4->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABEA8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABEE8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ABF48);

void func_801ABF8C(void) {
    D_801E13F4->unkCA |= D_801E13F4_STRUCT_UNKCA_FLAG_8000;
    D_801E13F8++;
}

void func_801ABFB4(void) {
    D_801E13F4->unkCA &= ~D_801E13F4_STRUCT_UNKCA_FLAG_8000;
    D_801E13F8++;
}

void func_801ABFDC(void) {
    func_801A10EC(D_801E13DC->unk42);
    D_801E13F8++;
}

void func_801AC018(void) {
    func_801A10EC(D_801E13DC->unk42);
    D_801E13F8++;
}

void func_801AC054(void) {
    func_801A114C(D_801E13DC->unk42);
    D_801E13F8++;
}

void func_801AC090(void) {
    D_801E13F4->unkCA = D_801E13F8[1];
    D_801E13F8 += 2;
}

void func_801AC0B4(void) {
}

void func_801AC0BC(void) {
}

void func_801AC0C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC0CC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC178);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC258);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC2E4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC408);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC4E4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC578);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC5C0);

void func_801AC738(void) {
}

void func_801AC740(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC748);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC830);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC8F8);

void func_801AC984(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC98C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AC9F8);

static void func_801ACB44(s32 arg0) {
    func_801ACDB0(arg0);
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ACB64);

void func_801ACBD4(void) {
    D_801E13F8 += 4;
}

void func_801ACBEC(void) {
    D_801E13F8 += 3;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ACC04);

void func_801ACC1C(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ACC24);

void func_801ACCCC(void) {
    D_801E13F4->unk92 = D_801E13F8[1];
    D_801E13F4->unk9A = D_801E13F8[2];
    D_801E13F8 += 3;
}

void func_801ACCFC(void) {
}

void func_801ACD04(void) {
}

void func_801ACD0C(void) {
}

void func_801ACD14(void) {
}

void func_801ACD1C(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ACD24);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ACDB0);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ACE50);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ACED4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ACFA8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD060);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD114);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD1E8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD2C8);

void func_801AD358(void) {
    D_801E13F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD370);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD468);

void func_801AD524(void) {
    s32 value = D_801E13F8[1];

    D_801E13F8 += 2;
    D_801E13F4->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD548);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD68C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD768);

void func_801AD834(void) {
}

void func_801AD83C(void) {
}

void func_801AD844(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD84C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD8D4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AD9F0);

void func_801ADD60(void) {
}

void func_801ADD68(void) {
}

void func_801ADD70(void) {
    D_801E13F4->unkBC = NULL;
    D_801E13F4->unkCC &= 0x2FFFFFF;
    D_801E13F4->unkD8 = func_801A16FC(D_801E13F8[1]);
    func_801A1188(1);
    D_801E13F8 += 2;
}

void func_801ADDEC(void) {
    func_801ADD70();
    D_801E13F4->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ADE18);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ADE60);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801ADEF8);

void func_801ADF80(void) {
    D_801E13F4->unkBC = D_801E13F8 + 1;
    D_801E13F8 += 4;
}

void func_801ADFA4(void) {
}

void func_801ADFAC(void) {
}

void func_801ADFB4(void) {
}

void func_801ADFBC(void) {
    D_801E13F4_Struct *temp;

    D_801E13F4->unkB8 = D_801E13F8[1];
    func_801A1188(2);
    temp = D_801E13F4;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801E13F8 += 2;
}

void func_801AE024(void) {
    func_801ADFBC();
    D_801E13F4->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE050);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE0C8);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE190);

void func_801AE25C(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE264);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE2A4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE30C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE374);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE38C);

void func_801AE5B8(void) {
    D_801E13F0->unk0 = 1;
    func_801AE38C();
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE5E4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE6F4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE758);

void func_801AE7CC(void) {
    s32 *unk8 = &D_801E13F0->unk8; // a D_801E13F0_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801E13F0->unk0 = 0;
    D_801E13E8->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE7EC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AE8F8);

void func_801AEAF0(void) {
    D_801E13DC->unk3E = (D_801E13DC->unk4A >> 9) << 7;
    D_801E13F8++;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AEB1C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AEC18);

void func_801AEC7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AEC84);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AECDC);

void func_801AED34(void) {
    D_801E13F8 += 2;
}

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AED4C);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AEDA4);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AEE18);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AEE68);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AEEAC);

INCLUDE_ASM("asm/ovl/effect_262/nonmatchings/effect_262", func_801AF09C);
