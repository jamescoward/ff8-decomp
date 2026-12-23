/**
 * @file effect_223.c
 * @brief Meteor
 */
#include "common.h"
#include "effect/effect_223.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801BFE24_FLAG_80 0x80

#define D_801BFE24_VALUE_FF 0xFF

void func_801AF610(void);

void func_801AF3C4(void);

void func_801AD128(void);

void func_801AF9E0(void);

s32 func_801AE404(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801C0C60;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A008C);

static void func_801A00DC(void) {
    D_801BFD80->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B0864;
    s32 i;


    for (i = 0; i < D_801B0864_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801BFE24;

search:
    val = list[i];
    if (val == D_801BFE24_VALUE_FF) {
        return;
    }
    if ((val & ~D_801BFE24_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801BFE24_VALUE_FF) {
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
    list = D_801BFE24;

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

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801BFD80->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801BFD80->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801BFD88_Struct *p = D_801BFD88;
    RECT *rect = D_801C09E4;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801BFD80->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801BFD80->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A321C);

void func_801A3410(void) {
    D_801BFD94_Struct *temp = D_801BFD94;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801BFD94_Struct *temp = D_801BFD94;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A387C);

void func_801A3978(void) {
    D_801BFD94_Struct *temp = D_801BFD94;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A39A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A39A8);

void func_801A3BA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A3BAC);

void func_801A3D0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A3D14);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A4BAC);

void func_801A4D84(void) {
}

void func_801A4D8C(void) {
}

void func_801A4D94(void) {
}

void func_801A4D9C(void) {
}

void func_801A4DA4(void) {
}

void func_801A4DAC(void) {
}

void func_801A4DB4(void) {
}

void func_801A4DBC(void) {
}

void func_801A4DC4(void) {
}

void func_801A4DCC(void) {
}

void func_801A4DD4(void) {
}

void func_801A4DDC(void) {
}

void func_801A4DE4(void) {
}

void func_801A4DEC(void) {
}

void func_801A4DF4(void) {
}

void func_801A4DFC(void) {
}

void func_801A4E04(void) {
}

void func_801A4E0C(void) {
}

void func_801A4E14(void) {
}

void func_801A4E1C(void) {
}

void func_801A4E24(void) {
    D_801BFD98 += 4;
}

void func_801A4E3C(void) {
}

void func_801A4E44(void) {
}

void func_801A4E4C(void) {
}

void func_801A4E54(void) {
}

void func_801A4E5C(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A4E64);

void func_801A5304(void) {
}

void func_801A530C(void) {
}

void func_801A5314(void) {
}

void func_801A531C(void) {
}

void func_801A5324(void) {
}

void func_801A532C(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5334);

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

void func_801A53D0(void) {
}

void func_801A53D8(void) {
}

void func_801A53E0(void) {
}

void func_801A53E8(void) {
}

void func_801A53F0(void) {
}

void func_801A53F8(void) {
}

void func_801A5400(void) {
}

void func_801A5408(void) {
}

void func_801A5410(void) {
}

void func_801A5418(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5420);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5588);

void func_801A5778(void) {
}

void func_801A5780(void) {
}

void func_801A5788(void) {
}

void func_801A5790(void) {
}

void func_801A5798(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A57A0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A58D4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5918);

void func_801A5B20(void) {
}

void func_801A5B28(void) {
}

void func_801A5B30(void) {
}

void func_801A5B38(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5B40);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5B88);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5BD0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5C58);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5D3C);

void func_801A5DC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A5DCC);

void func_801A6688(void) {
}

void func_801A6690(void) {
}

void func_801A6698(void) {
}

void func_801A66A0(void) {
}

void func_801A66A8(void) {
}

void func_801A66B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A66B8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A684C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A6A10);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A6BE4);

void func_801A6DD8(void) {
}

void func_801A6DE0(void) {
}

void func_801A6DE8(void) {
}

void func_801A6DF0(void) {
}

void func_801A6DF8(void) {
}

void func_801A6E00(void) {
}

void func_801A6E08(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A6E10);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A6FF0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A71D4);

void func_801A7400(void) {
}

void func_801A7408(void) {
}

void func_801A7410(void) {
}

void func_801A7418(void) {
}

void func_801A7420(void) {
}

void func_801A7428(void) {
}

void func_801A7430(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A7438);

void func_801A74F8(void) {
}

void func_801A7500(void) {
}

void func_801A7508(void) {
}

void func_801A7510(void) {
}

void func_801A7518(void) {
}

void func_801A7520(void) {
}

void func_801A7528(void) {
}

void func_801A7530(void) {
}

void func_801A7538(void) {
}

void func_801A7540(void) {
}

void func_801A7548(void) {
}

void func_801A7550(void) {
}

void func_801A7558(void) {
}

void func_801A7560(void) {
}

void func_801A7568(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A7570);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A75AC);

void func_801A7654(void) {
}

void func_801A765C(void) {
}

void func_801A7664(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A766C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A7728);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A77DC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A7894);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A7A70);

void func_801A7DD4(void) {
}

void func_801A7DDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A7DE4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A7E90);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8048);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A84F4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8544);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8608);

void func_801A87BC(void) {
    D_801BFD78_Struct_Unk44 *unk44;

    unk44 = D_801BFD78->unk44;
    unk44->unk0 = 0;
    D_801BFD98 = NULL;
    D_801BFD7C->unk3E = D_801BFD78->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A87F4(void) {
    D_801BFD7C->unk3E = (D_801BFD7C->unk4A >> 8) << 7;
    D_801BFD98++;
}

void func_801A8820(void) {

    D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[1]);
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8840);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A88A4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8968);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8AA0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8B1C);

void func_801A8BC4(void) {
    D_801BFD78->unk44->unk37 = 2;
    D_801BFD98++;
}

void func_801A8BF4(void) {
    D_801BFD78->unk44->unk37 = 3;
    D_801BFD94->unkB6 = D_801BFD98[1];
    D_801BFD98 += 2;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8C2C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8CCC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8D20);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8D74);

void func_801A8DEC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801BFD98[1] < value) {
        D_801BFD98 += 3;
    } else {
        // The offset is in bytes.
        value = D_801BFD98[2];
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8E48);

void func_801A8EDC(void) {
    D_801BFD78->unk44->unk34 = 0x7F80;
    D_801BFD98++;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8F04);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A8FD4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9054);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9114);

void func_801A91A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A91B0);

void func_801A9368(void) {
    D_801BFD98++;
}

void func_801A9380(void) {

    D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + D_801BFD98[1]);
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A93A0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9408);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9464);

void func_801A94A4(void) {
    D_801BFD98 += 2;
}

void func_801A94BC(void) {
    D_801BFD98 += 2;
}

void func_801A94D4(void) {
    s32 value = D_801BFD98[2];

    ((D_801BFD88_Struct *)((u8 *)D_801BFD88 + D_801BFD98[1]))->unk14 = value;
    D_801BFD98 += 3;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9508);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9568);

void func_801A95C8(void) {
    D_801BFD94->unk12 = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801A95EC(void) {
    D_801BFD94->unk12 = D_801BFD98[1] + D_801BFD94->unk1B;
    D_801BFD98 += 2;
}

void func_801A9618(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801BFD98[1] < value) {
        D_801BFD98 += 3;
    } else {
        // The offset is in bytes.
        value = D_801BFD98[2];
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
    }
}

void func_801A9674(void) {
}

void func_801A967C(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9684);

void func_801A972C(void) {
    D_801BFD98++;
}

void func_801A9744(void) {
    D_801BFD90->unk6 = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801A9774(void) {
    D_801BFD94->unk48 = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801A9798(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A97A0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9808);

void func_801A9868(void) {
}

void func_801A9870(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9878);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A99B8);

void func_801A9AAC(void) {
    s16 *p = D_801BFD98;
    s32 value = p[1];

    p += 2;
    D_801BFD98 = p;
    value <<= 16;
    D_801BFD80->unk74 = D_801BFD80->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9ADC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9BDC);

void func_801A9C80(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9C88);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9D04);

void func_801A9EB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801A9EC0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA124);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA16C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA1D4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA210);

void func_801AA3D8(void) {
    D_801C0C60 = 0;
}

void func_801AA3E4(void) {
    // The script holds a single byte at this position.
    D_801BFD80->unkA2 = ((u8 *)D_801BFD98)[2];
    D_801BFD98 += 2;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA414);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA484);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA4E4);

void func_801AA55C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801BFD98++;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA580);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA640);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA6DC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA754);

void func_801AA7B4(void) {
    D_801BFD98 += 2;
}

void func_801AA7CC(void) {
    D_801BFD98 += 3;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA7E4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA870);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA8E4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AA9F4);

void func_801AAA70(void) {
}

void func_801AAA78(void) {
}

void func_801AAA80(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AAA88);

static void func_801AAB98(void) {
    s32 value = D_801BFD94->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801BFD98[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801BFD7C->unk4A >> 12) {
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
        D_801BFD94->unk4A = value;
        break;
    default:
        value |= mask;
        D_801BFD94->unk4A = value;
        break;
    jump:
        value = D_801BFD98[2];
        D_801BFD98 = (s16 *)((u8 *)D_801BFD98 + value);
        return;
    skip:
        D_801BFD98 += 3;
        return;
    set_unk3E:
        D_801BFD7C->unk3E = D_801BFD94->unkC8;
        return;
    }
    D_801BFD98 += 2;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AACB4);

void func_801AAD60(void) {
    D_801BFD98 += 2;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AAD78);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AADCC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AAE20);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AAEA8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AAF14);

void func_801AAF74(void) {
}

void func_801AAF7C(void) {
    D_801BFD98++;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AAF94);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB008);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB088);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB4DC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB5D4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB654);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB6F4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB744);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB854);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AB964);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABA20);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABAC8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABB70);

void func_801ABC04(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABC0C);

void func_801ABC84(void) {
}

void func_801ABC8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABC94);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABCDC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABDD4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABED0);

void func_801ABFB4(void) {
}

void func_801ABFBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ABFC4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AC198);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AC3B4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AC3FC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AC54C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AC670);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AC750);

void func_801AC804(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AC80C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AC9C4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ACA40);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ACAE8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ACB9C);

void func_801ACBF8(void) {
    s32 value = D_801BFD98[1];

    D_801BFD98++;
    D_801BFD94->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ACC1C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ACE2C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ACE6C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ACF1C);

void func_801ACF64(void) {
}

void func_801ACF6C(void) {
    s32 index = D_801BFD78->unkF0;

    D_801BFD94->unkC[index] = 0;
    D_801BFD94->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ACF98);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD018);

void func_801AD120(void) {
}

void func_801AD128(void) {
    func_801A17B8(D_801BFD98[1]);
    D_801BFD94->unk1E = 1;
    D_801BFD98 += 2;
}

void func_801AD17C(void) {
    func_801AD128();
    D_801BFD94->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD1A8);

void func_801AD1F0(void) {
    func_801AD128();
    D_801BFD94->unk1E = D_801BFD7C->unk4A >> 12;
}

void func_801AD228(void) {
    func_801AD128();
    D_801BFD94->unk1E = 9;
}

void func_801AD254(void) {
    func_801AD128();
    D_801BFD94->unk1C = 5;
}

void func_801AD280(void) {
    func_801AD128();
    D_801BFD94->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD2AC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD2EC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD34C);

void func_801AD390(void) {
    D_801BFD94->unkCA |= D_801BFD94_STRUCT_UNKCA_FLAG_8000;
    D_801BFD98++;
}

void func_801AD3B8(void) {
    D_801BFD94->unkCA &= ~D_801BFD94_STRUCT_UNKCA_FLAG_8000;
    D_801BFD98++;
}

void func_801AD3E0(void) {
    func_801A10EC(D_801BFD7C->unk42);
    D_801BFD98++;
}

void func_801AD41C(void) {
    func_801A10EC(D_801BFD7C->unk42);
    D_801BFD98++;
}

void func_801AD458(void) {
    func_801A114C(D_801BFD7C->unk42);
    D_801BFD98++;
}

void func_801AD494(void) {
    D_801BFD94->unkCA = D_801BFD98[1];
    D_801BFD98 += 2;
}

void func_801AD4B8(void) {
}

void func_801AD4C0(void) {
}

void func_801AD4C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD4D0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD57C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD65C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD6E8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD80C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD8E8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD97C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AD9C4);

void func_801ADB3C(void) {
}

void func_801ADB44(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ADB4C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ADC34);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ADCFC);

void func_801ADD88(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ADD90);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ADDFC);

static void func_801ADF48(s32 arg0) {
    func_801AE404(arg0);
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801ADF68);

void func_801ADFD8(void) {
    D_801BFD98 += 4;
}

void func_801ADFF0(void) {
    D_801BFD98 += 3;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE008);

void func_801AE020(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE028);

void func_801AE0D0(void) {
    D_801BFD94->unk92 = D_801BFD98[1];
    D_801BFD94->unk9A = D_801BFD98[2];
    D_801BFD98 += 3;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE100);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE158);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE21C);

void func_801AE284(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE28C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE378);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE404);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE4A4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE528);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE5FC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE6B4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE768);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE83C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE91C);

void func_801AE9AC(void) {
    D_801BFD98 += 2;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AE9C4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AEABC);

void func_801AEB78(void) {
    s32 value = D_801BFD98[1];

    D_801BFD98 += 2;
    D_801BFD94->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AEB9C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AECE0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AEDBC);

void func_801AEE88(void) {
}

void func_801AEE90(void) {
}

void func_801AEE98(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AEEA0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AEF28);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF044);

void func_801AF3B4(void) {
}

void func_801AF3BC(void) {
}

void func_801AF3C4(void) {
    D_801BFD94->unkBC = NULL;
    D_801BFD94->unkCC &= 0x2FFFFFF;
    D_801BFD94->unkD8 = func_801A16FC(D_801BFD98[1]);
    func_801A1188(1);
    D_801BFD98 += 2;
}

void func_801AF440(void) {
    func_801AF3C4();
    D_801BFD94->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF46C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF4B4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF54C);

void func_801AF5D4(void) {
    D_801BFD94->unkBC = D_801BFD98 + 1;
    D_801BFD98 += 4;
}

void func_801AF5F8(void) {
}

void func_801AF600(void) {
}

void func_801AF608(void) {
}

void func_801AF610(void) {
    D_801BFD94_Struct *temp;

    D_801BFD94->unkB8 = D_801BFD98[1];
    func_801A1188(2);
    temp = D_801BFD94;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801BFD98 += 2;
}

void func_801AF678(void) {
    func_801AF610();
    D_801BFD94->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF6A4);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF71C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF7E4);

void func_801AF8B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF8B8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF8F8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF960);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF9C8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AF9E0);

void func_801AFC0C(void) {
    D_801BFD90->unk0 = 1;
    func_801AF9E0();
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AFC38);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AFD48);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AFDAC);

void func_801AFE20(void) {
    s32 *unk8 = &D_801BFD90->unk8; // a D_801BFD90_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801BFD90->unk0 = 0;
    D_801BFD88->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AFE40);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801AFF4C);

void func_801B0144(void) {
    D_801BFD7C->unk3E = (D_801BFD7C->unk4A >> 9) << 7;
    D_801BFD98++;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B0170);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B026C);

void func_801B02D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B02D8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B0330);

void func_801B0388(void) {
    D_801BFD98 += 2;
}

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B03A0);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B03F8);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B046C);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B04BC);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B0500);

INCLUDE_ASM("asm/ovl/effect_223/nonmatchings/effect_223", func_801B06F0);
