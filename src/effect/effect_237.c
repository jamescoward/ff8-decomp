/**
 * @file effect_237.c
 * @brief Explosion
 */
#include "common.h"
#include "effect/effect_237.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801F5810_FLAG_80 0x80

#define D_801F5810_VALUE_FF 0xFF

void func_801AE43C(void);

void func_801AE108(void);

void func_801ABDD4(void);

void func_801AE80C(void);

s32 func_801ACE60(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801F664C;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A008C);

static void func_801A00DC(void) {
    D_801F576C->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF674;
    s32 i;


    for (i = 0; i < D_801AF674_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801F5810;

search:
    val = list[i];
    if (val == D_801F5810_VALUE_FF) {
        return;
    }
    if ((val & ~D_801F5810_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801F5810_VALUE_FF) {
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
    list = D_801F5810;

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

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801F576C->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801F576C->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801F5774_Struct *p = D_801F5774;
    RECT *rect = D_801F63D0;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801F576C->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801F576C->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A321C);

void func_801A3410(void) {
    D_801F5780_Struct *temp = D_801F5780;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801F5780_Struct *temp = D_801F5780;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A3688);

void func_801A3758(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A3760);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A38EC);

void func_801A39F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A3A00);

void func_801A3AFC(void) {
    D_801F5780_Struct *temp = D_801F5780;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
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

void func_801A3B8C(void) {
}

void func_801A3B94(void) {
}

void func_801A3B9C(void) {
}

void func_801A3BA4(void) {
}

void func_801A3BAC(void) {
}

void func_801A3BB4(void) {
}

void func_801A3BBC(void) {
}

void func_801A3BC4(void) {
}

void func_801A3BCC(void) {
}

void func_801A3BD4(void) {
}

void func_801A3BDC(void) {
}

void func_801A3BE4(void) {
}

void func_801A3BEC(void) {
}

void func_801A3BF4(void) {
}

void func_801A3BFC(void) {
    D_801F5784 += 4;
}

void func_801A3C14(void) {
}

void func_801A3C1C(void) {
}

void func_801A3C24(void) {
}

void func_801A3C2C(void) {
}

void func_801A3C34(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A3C3C);

void func_801A40DC(void) {
}

void func_801A40E4(void) {
}

void func_801A40EC(void) {
}

void func_801A40F4(void) {
}

void func_801A40FC(void) {
}

void func_801A4104(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A410C);

void func_801A4170(void) {
}

void func_801A4178(void) {
}

void func_801A4180(void) {
}

void func_801A4188(void) {
}

void func_801A4190(void) {
}

void func_801A4198(void) {
}

void func_801A41A0(void) {
}

void func_801A41A8(void) {
}

void func_801A41B0(void) {
}

void func_801A41B8(void) {
}

void func_801A41C0(void) {
}

void func_801A41C8(void) {
}

void func_801A41D0(void) {
}

void func_801A41D8(void) {
}

void func_801A41E0(void) {
}

void func_801A41E8(void) {
}

void func_801A41F0(void) {
}

void func_801A41F8(void) {
}

void func_801A4200(void) {
}

void func_801A4208(void) {
}

void func_801A4210(void) {
}

void func_801A4218(void) {
}

void func_801A4220(void) {
}

void func_801A4228(void) {
}

void func_801A4230(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A4238);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A427C);

void func_801A4484(void) {
}

void func_801A448C(void) {
}

void func_801A4494(void) {
}

void func_801A449C(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A44A4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A44EC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A4534);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A45BC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A46A0);

void func_801A4728(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A4730);

void func_801A4FEC(void) {
}

void func_801A4FF4(void) {
}

void func_801A4FFC(void) {
}

void func_801A5004(void) {
}

void func_801A500C(void) {
}

void func_801A5014(void) {
}

void func_801A501C(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A5024);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A51E8);

void func_801A53BC(void) {
}

void func_801A53C4(void) {
}

void func_801A53CC(void) {
}

void func_801A53D4(void) {
}

void func_801A53DC(void) {
}

void func_801A53E4(void) {
}

void func_801A53EC(void) {
}

void func_801A53F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A53FC);

void func_801A55DC(void) {
}

void func_801A55E4(void) {
}

void func_801A55EC(void) {
}

void func_801A55F4(void) {
}

void func_801A55FC(void) {
}

void func_801A5604(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A560C);

void func_801A57F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A57F8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A59E4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A5AA4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A5D54);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A5FA4);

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

void func_801A61EC(void) {
}

void func_801A61F4(void) {
}

void func_801A61FC(void) {
}

void func_801A6204(void) {
}

void func_801A620C(void) {
}

void func_801A6214(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A621C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A6258);

void func_801A6300(void) {
}

void func_801A6308(void) {
}

void func_801A6310(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A6318);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A63D4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A6488);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A6540);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A671C);

void func_801A6A80(void) {
}

void func_801A6A88(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A6A90);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A6B3C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A6CF4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A71A0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A71F0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A72B4);

void func_801A7468(void) {
    D_801F5764_Struct_Unk44 *unk44;

    unk44 = D_801F5764->unk44;
    unk44->unk0 = 0;
    D_801F5784 = NULL;
    D_801F5768->unk3E = D_801F5764->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A74A0(void) {
    D_801F5768->unk3E = (D_801F5768->unk4A >> 8) << 7;
    D_801F5784++;
}

void func_801A74CC(void) {

    D_801F5784 = (s16 *)((u8 *)D_801F5784 + D_801F5784[1]);
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A74EC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7550);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7614);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A774C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A77C8);

void func_801A7870(void) {
    D_801F5764->unk44->unk37 = 2;
    D_801F5784++;
}

void func_801A78A0(void) {
    D_801F5764->unk44->unk37 = 3;
    D_801F5780->unkB6 = D_801F5784[1];
    D_801F5784 += 2;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A78D8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7978);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A79CC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7A20);

void func_801A7A98(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801F5784[1] < value) {
        D_801F5784 += 3;
    } else {
        // The offset is in bytes.
        value = D_801F5784[2];
        D_801F5784 = (s16 *)((u8 *)D_801F5784 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7AF4);

void func_801A7B88(void) {
    D_801F5764->unk44->unk34 = 0x7F80;
    D_801F5784++;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7BB0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7C80);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7D00);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7DC0);

void func_801A7E54(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A7E5C);

void func_801A8014(void) {
    D_801F5784++;
}

void func_801A802C(void) {

    D_801F5784 = (s16 *)((u8 *)D_801F5784 + D_801F5784[1]);
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A804C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A80B4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8110);

void func_801A8150(void) {
    D_801F5784 += 2;
}

void func_801A8168(void) {
    D_801F5784 += 2;
}

void func_801A8180(void) {
    s32 value = D_801F5784[2];

    ((D_801F5774_Struct *)((u8 *)D_801F5774 + D_801F5784[1]))->unk14 = value;
    D_801F5784 += 3;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A81B4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8214);

void func_801A8274(void) {
    D_801F5780->unk12 = D_801F5784[1];
    D_801F5784 += 2;
}

void func_801A8298(void) {
    D_801F5780->unk12 = D_801F5784[1] + D_801F5780->unk1B;
    D_801F5784 += 2;
}

void func_801A82C4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801F5784[1] < value) {
        D_801F5784 += 3;
    } else {
        // The offset is in bytes.
        value = D_801F5784[2];
        D_801F5784 = (s16 *)((u8 *)D_801F5784 + value);
    }
}

void func_801A8320(void) {
}

void func_801A8328(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8330);

void func_801A83D8(void) {
    D_801F5784++;
}

void func_801A83F0(void) {
    D_801F577C->unk6 = D_801F5784[1];
    D_801F5784 += 2;
}

void func_801A8420(void) {
    D_801F5780->unk48 = D_801F5784[1];
    D_801F5784 += 2;
}

void func_801A8444(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A844C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A84B4);

void func_801A8514(void) {
}

void func_801A851C(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8524);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8664);

void func_801A8758(void) {
    s16 *p = D_801F5784;
    s32 value = p[1];

    p += 2;
    D_801F5784 = p;
    value <<= 16;
    D_801F576C->unk74 = D_801F576C->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8788);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8888);

void func_801A892C(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8934);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A89B0);

void func_801A8B64(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8B6C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8DD0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8E18);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8E80);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A8EBC);

void func_801A9084(void) {
    D_801F664C = 0;
}

void func_801A9090(void) {
    // The script holds a single byte at this position.
    D_801F576C->unkA2 = ((u8 *)D_801F5784)[2];
    D_801F5784 += 2;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A90C0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9130);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9190);

void func_801A9208(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801F5784++;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A922C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A92EC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9388);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9400);

void func_801A9460(void) {
    D_801F5784 += 2;
}

void func_801A9478(void) {
    D_801F5784 += 3;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9490);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A951C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9590);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A96A0);

void func_801A971C(void) {
}

void func_801A9724(void) {
}

void func_801A972C(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9734);

static void func_801A9844(void) {
    s32 value = D_801F5780->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801F5784[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801F5768->unk4A >> 12) {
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
        D_801F5780->unk4A = value;
        break;
    default:
        value |= mask;
        D_801F5780->unk4A = value;
        break;
    jump:
        value = D_801F5784[2];
        D_801F5784 = (s16 *)((u8 *)D_801F5784 + value);
        return;
    skip:
        D_801F5784 += 3;
        return;
    set_unk3E:
        D_801F5768->unk3E = D_801F5780->unkC8;
        return;
    }
    D_801F5784 += 2;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9960);

void func_801A9A0C(void) {
    D_801F5784 += 2;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9A24);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9A78);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9ACC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9B54);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9BC0);

void func_801A9C20(void) {
}

void func_801A9C28(void) {
    D_801F5784++;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9C40);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9CB4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801A9D34);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA188);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA280);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA300);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA3A0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA3F0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA500);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA610);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA6CC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA774);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA81C);

void func_801AA8B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA8B8);

void func_801AA930(void) {
}

void func_801AA938(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA940);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AA988);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AAA80);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AAB7C);

void func_801AAC60(void) {
}

void func_801AAC68(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AAC70);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AAE44);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB060);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB0A8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB1F8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB31C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB3FC);

void func_801AB4B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB4B8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB670);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB6EC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB794);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB848);

void func_801AB8A4(void) {
    s32 value = D_801F5784[1];

    D_801F5784++;
    D_801F5780->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AB8C8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABAD8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABB18);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABBC8);

void func_801ABC10(void) {
}

void func_801ABC18(void) {
    s32 index = D_801F5764->unkF0;

    D_801F5780->unkC[index] = 0;
    D_801F5780->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABC44);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABCC4);

void func_801ABDCC(void) {
}

void func_801ABDD4(void) {
    func_801A17B8(D_801F5784[1]);
    D_801F5780->unk1E = 1;
    D_801F5784 += 2;
}

void func_801ABE28(void) {
    func_801ABDD4();
    D_801F5780->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABE54);

void func_801ABE9C(void) {
    func_801ABDD4();
    D_801F5780->unk1E = D_801F5768->unk4A >> 12;
}

void func_801ABED4(void) {
    func_801ABDD4();
    D_801F5780->unk1E = 9;
}

void func_801ABF00(void) {
    func_801ABDD4();
    D_801F5780->unk1C = 5;
}

void func_801ABF2C(void) {
    func_801ABDD4();
    D_801F5780->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABF58);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABF98);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ABFF8);

void func_801AC03C(void) {
    D_801F5780->unkCA |= D_801F5780_STRUCT_UNKCA_FLAG_8000;
    D_801F5784++;
}

void func_801AC064(void) {
    D_801F5780->unkCA &= ~D_801F5780_STRUCT_UNKCA_FLAG_8000;
    D_801F5784++;
}

void func_801AC08C(void) {
    func_801A10EC(D_801F5768->unk42);
    D_801F5784++;
}

void func_801AC0C8(void) {
    func_801A10EC(D_801F5768->unk42);
    D_801F5784++;
}

void func_801AC104(void) {
    func_801A114C(D_801F5768->unk42);
    D_801F5784++;
}

void func_801AC140(void) {
    D_801F5780->unkCA = D_801F5784[1];
    D_801F5784 += 2;
}

void func_801AC164(void) {
}

void func_801AC16C(void) {
}

void func_801AC174(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC17C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC228);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC308);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC394);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC4B8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC594);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC628);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC670);

void func_801AC7E8(void) {
}

void func_801AC7F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC7F8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC8E0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AC9A8);

void func_801ACA34(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACA3C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACAA8);

static void func_801ACBF4(s32 arg0) {
    func_801ACE60(arg0);
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACC14);

void func_801ACC84(void) {
    D_801F5784 += 4;
}

void func_801ACC9C(void) {
    D_801F5784 += 3;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACCB4);

void func_801ACCCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACCD4);

void func_801ACD7C(void) {
    D_801F5780->unk92 = D_801F5784[1];
    D_801F5780->unk9A = D_801F5784[2];
    D_801F5784 += 3;
}

void func_801ACDAC(void) {
}

void func_801ACDB4(void) {
}

void func_801ACDBC(void) {
}

void func_801ACDC4(void) {
}

void func_801ACDCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACDD4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACE60);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACF00);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ACF84);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD058);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD110);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD1C4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD298);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD378);

void func_801AD408(void) {
    D_801F5784 += 2;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD420);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD518);

void func_801AD5D4(void) {
    s32 value = D_801F5784[1];

    D_801F5784 += 2;
    D_801F5780->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD5F8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD73C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD818);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AD8E4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ADB00);

void func_801ADBDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ADBE4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ADC6C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801ADD88);

void func_801AE0F8(void) {
}

void func_801AE100(void) {
}

void func_801AE108(void) {
    D_801F5780->unkBC = NULL;
    D_801F5780->unkCC &= 0x2FFFFFF;
    D_801F5780->unkD8 = func_801A16FC(D_801F5784[1]);
    func_801A1188(1);
    D_801F5784 += 2;
}

void func_801AE184(void) {
    func_801AE108();
    D_801F5780->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE1B0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE1F8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE290);

void func_801AE318(void) {
    D_801F5780->unkBC = D_801F5784 + 1;
    D_801F5784 += 4;
}

void func_801AE33C(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE344);

void func_801AE434(void) {
}

void func_801AE43C(void) {
    D_801F5780_Struct *temp;

    D_801F5780->unkB8 = D_801F5784[1];
    func_801A1188(2);
    temp = D_801F5780;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801F5784 += 2;
}

void func_801AE4A4(void) {
    func_801AE43C();
    D_801F5780->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE4D0);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE548);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE610);

void func_801AE6DC(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE6E4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE724);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE78C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE7F4);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AE80C);

void func_801AEA38(void) {
    D_801F577C->unk0 = 1;
    func_801AE80C();
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AEA64);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AEB74);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AEBD8);

void func_801AEC4C(void) {
    s32 *unk8 = &D_801F577C->unk8; // a D_801F577C_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801F577C->unk0 = 0;
    D_801F5774->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AEC6C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AED78);

void func_801AEF70(void) {
    D_801F5768->unk3E = (D_801F5768->unk4A >> 9) << 7;
    D_801F5784++;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AEF9C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF098);

void func_801AF0FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF104);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF15C);

void func_801AF1B4(void) {
    D_801F5784 += 2;
}

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF1CC);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF224);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF298);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF2E8);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF32C);

INCLUDE_ASM("asm/ovl/effect_237/nonmatchings/effect_237", func_801AF51C);
