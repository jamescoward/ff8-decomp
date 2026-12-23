/**
 * @file effect_250.c
 * @brief Beam Cannon
 */
#include "common.h"
#include "effect/effect_250.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801B8694_FLAG_80 0x80

#define D_801B8694_VALUE_FF 0xFF

void func_801AF0E0(void);

void func_801AEE94(void);

void func_801ACE48(void);

void func_801AF4B0(void);

s32 func_801ADED4(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801B94D0;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A008C);

static void func_801A00DC(void) {
    D_801B85F0->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B0300;
    s32 i;


    for (i = 0; i < D_801B0300_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801B8694;

search:
    val = list[i];
    if (val == D_801B8694_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B8694_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B8694_VALUE_FF) {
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
    list = D_801B8694;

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

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801B85F0->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B85F0->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801B85F8_Struct *p = D_801B85F8;
    RECT *rect = D_801B9254;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801B85F0->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B85F0->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A321C);

void func_801A3410(void) {
    D_801B8604_Struct *temp = D_801B8604;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801B8604_Struct *temp = D_801B8604;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A387C);

void func_801A3978(void) {
    D_801B8604_Struct *temp = D_801B8604;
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

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A39B8);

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
    D_801B8608 += 4;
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

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A3C10);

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

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A40E0);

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

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A41C4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5054);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A50B8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A51F8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5288);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A531C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A54D8);

void func_801A5780(void) {
}

void func_801A5788(void) {
}

void func_801A5790(void) {
}

void func_801A5798(void) {
}

void func_801A57A0(void) {
}

void func_801A57A8(void) {
}

void func_801A57B0(void) {
}

void func_801A57B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A57C0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5804);

void func_801A5A0C(void) {
}

void func_801A5A14(void) {
}

void func_801A5A1C(void) {
}

void func_801A5A24(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5A2C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5A74);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5ABC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5B44);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5C28);

void func_801A5CB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A5CB8);

void func_801A6574(void) {
}

void func_801A657C(void) {
}

void func_801A6584(void) {
}

void func_801A658C(void) {
}

void func_801A6594(void) {
}

void func_801A659C(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A65A4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A6738);

void func_801A68FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A6904);

void func_801A6AF8(void) {
}

void func_801A6B00(void) {
}

void func_801A6B08(void) {
}

void func_801A6B10(void) {
}

void func_801A6B18(void) {
}

void func_801A6B20(void) {
}

void func_801A6B28(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A6B30);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A6D10);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A6EF4);

void func_801A7120(void) {
}

void func_801A7128(void) {
}

void func_801A7130(void) {
}

void func_801A7138(void) {
}

void func_801A7140(void) {
}

void func_801A7148(void) {
}

void func_801A7150(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A7158);

void func_801A7218(void) {
}

void func_801A7220(void) {
}

void func_801A7228(void) {
}

void func_801A7230(void) {
}

void func_801A7238(void) {
}

void func_801A7240(void) {
}

void func_801A7248(void) {
}

void func_801A7250(void) {
}

void func_801A7258(void) {
}

void func_801A7260(void) {
}

void func_801A7268(void) {
}

void func_801A7270(void) {
}

void func_801A7278(void) {
}

void func_801A7280(void) {
}

void func_801A7288(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A7290);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A72CC);

void func_801A7374(void) {
}

void func_801A737C(void) {
}

void func_801A7384(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A738C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A7448);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A74FC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A75B4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A7790);

void func_801A7AF4(void) {
}

void func_801A7AFC(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A7B04);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A7BB0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A7D68);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8214);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8264);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8328);

void func_801A84DC(void) {
    D_801B85E8_Struct_Unk44 *unk44;

    unk44 = D_801B85E8->unk44;
    unk44->unk0 = 0;
    D_801B8608 = NULL;
    D_801B85EC->unk3E = D_801B85E8->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A8514(void) {
    D_801B85EC->unk3E = (D_801B85EC->unk4A >> 8) << 7;
    D_801B8608++;
}

void func_801A8540(void) {

    D_801B8608 = (s16 *)((u8 *)D_801B8608 + D_801B8608[1]);
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8560);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A85C4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8688);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A87C0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A883C);

void func_801A88E4(void) {
    D_801B85E8->unk44->unk37 = 2;
    D_801B8608++;
}

void func_801A8914(void) {
    D_801B85E8->unk44->unk37 = 3;
    D_801B8604->unkB6 = D_801B8608[1];
    D_801B8608 += 2;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A894C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A89EC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8A40);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8A94);

void func_801A8B0C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B8608[1] < value) {
        D_801B8608 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B8608[2];
        D_801B8608 = (s16 *)((u8 *)D_801B8608 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8B68);

void func_801A8BFC(void) {
    D_801B85E8->unk44->unk34 = 0x7F80;
    D_801B8608++;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8C24);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8CF4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8D74);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8E34);

void func_801A8EC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A8ED0);

void func_801A9088(void) {
    D_801B8608++;
}

void func_801A90A0(void) {

    D_801B8608 = (s16 *)((u8 *)D_801B8608 + D_801B8608[1]);
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A90C0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9128);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9184);

void func_801A91C4(void) {
    D_801B8608 += 2;
}

void func_801A91DC(void) {
    D_801B8608 += 2;
}

void func_801A91F4(void) {
    s32 value = D_801B8608[2];

    ((D_801B85F8_Struct *)((u8 *)D_801B85F8 + D_801B8608[1]))->unk14 = value;
    D_801B8608 += 3;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9228);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9288);

void func_801A92E8(void) {
    D_801B8604->unk12 = D_801B8608[1];
    D_801B8608 += 2;
}

void func_801A930C(void) {
    D_801B8604->unk12 = D_801B8608[1] + D_801B8604->unk1B;
    D_801B8608 += 2;
}

void func_801A9338(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B8608[1] < value) {
        D_801B8608 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B8608[2];
        D_801B8608 = (s16 *)((u8 *)D_801B8608 + value);
    }
}

void func_801A9394(void) {
}

void func_801A939C(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A93A4);

void func_801A944C(void) {
    D_801B8608++;
}

void func_801A9464(void) {
    D_801B8600->unk6 = D_801B8608[1];
    D_801B8608 += 2;
}

void func_801A9494(void) {
    D_801B8604->unk48 = D_801B8608[1];
    D_801B8608 += 2;
}

void func_801A94B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A94C0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9528);

void func_801A9588(void) {
}

void func_801A9590(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9598);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A96D8);

void func_801A97CC(void) {
    s16 *p = D_801B8608;
    s32 value = p[1];

    p += 2;
    D_801B8608 = p;
    value <<= 16;
    D_801B85F0->unk74 = D_801B85F0->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A97FC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A98FC);

void func_801A99A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A99A8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9A24);

void func_801A9BD8(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9BE0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9E44);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9E8C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9EF4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801A9F30);

void func_801AA0F8(void) {
    D_801B94D0 = 0;
}

void func_801AA104(void) {
    // The script holds a single byte at this position.
    D_801B85F0->unkA2 = ((u8 *)D_801B8608)[2];
    D_801B8608 += 2;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA134);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA1A4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA204);

void func_801AA27C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B8608++;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA2A0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA360);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA3FC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA474);

void func_801AA4D4(void) {
    D_801B8608 += 2;
}

void func_801AA4EC(void) {
    D_801B8608 += 3;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA504);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA590);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA604);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA714);

void func_801AA790(void) {
}

void func_801AA798(void) {
}

void func_801AA7A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA7A8);

static void func_801AA8B8(void) {
    s32 value = D_801B8604->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801B8608[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801B85EC->unk4A >> 12) {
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
        D_801B8604->unk4A = value;
        break;
    default:
        value |= mask;
        D_801B8604->unk4A = value;
        break;
    jump:
        value = D_801B8608[2];
        D_801B8608 = (s16 *)((u8 *)D_801B8608 + value);
        return;
    skip:
        D_801B8608 += 3;
        return;
    set_unk3E:
        D_801B85EC->unk3E = D_801B8604->unkC8;
        return;
    }
    D_801B8608 += 2;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AA9D4);

void func_801AAA80(void) {
    D_801B8608 += 2;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AAA98);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AAAEC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AAB40);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AABC8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AAC34);

void func_801AAC94(void) {
}

void func_801AAC9C(void) {
    D_801B8608++;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AACB4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AAD28);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AADA8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB1FC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB2F4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB374);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB414);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB464);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB574);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB684);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB740);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB7E8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB890);

void func_801AB924(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB92C);

void func_801AB9A4(void) {
}

void func_801AB9AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB9B4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AB9FC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ABAF4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ABBF0);

void func_801ABCD4(void) {
}

void func_801ABCDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ABCE4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ABEB8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC0D4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC11C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC26C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC390);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC470);

void func_801AC524(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC52C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC6E4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC760);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC808);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC8BC);

void func_801AC918(void) {
    s32 value = D_801B8608[1];

    D_801B8608++;
    D_801B8604->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AC93C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ACB4C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ACB8C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ACC3C);

void func_801ACC84(void) {
}

void func_801ACC8C(void) {
    s32 index = D_801B85E8->unkF0;

    D_801B8604->unkC[index] = 0;
    D_801B8604->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ACCB8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ACD38);

void func_801ACE40(void) {
}

void func_801ACE48(void) {
    func_801A17B8(D_801B8608[1]);
    D_801B8604->unk1E = 1;
    D_801B8608 += 2;
}

void func_801ACE9C(void) {
    func_801ACE48();
    D_801B8604->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ACEC8);

void func_801ACF10(void) {
    func_801ACE48();
    D_801B8604->unk1E = D_801B85EC->unk4A >> 12;
}

void func_801ACF48(void) {
    func_801ACE48();
    D_801B8604->unk1E = 9;
}

void func_801ACF74(void) {
    func_801ACE48();
    D_801B8604->unk1C = 5;
}

void func_801ACFA0(void) {
    func_801ACE48();
    D_801B8604->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ACFCC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD00C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD06C);

void func_801AD0B0(void) {
    D_801B8604->unkCA |= D_801B8604_STRUCT_UNKCA_FLAG_8000;
    D_801B8608++;
}

void func_801AD0D8(void) {
    D_801B8604->unkCA &= ~D_801B8604_STRUCT_UNKCA_FLAG_8000;
    D_801B8608++;
}

void func_801AD100(void) {
    func_801A10EC(D_801B85EC->unk42);
    D_801B8608++;
}

void func_801AD13C(void) {
    func_801A10EC(D_801B85EC->unk42);
    D_801B8608++;
}

void func_801AD178(void) {
    func_801A114C(D_801B85EC->unk42);
    D_801B8608++;
}

void func_801AD1B4(void) {
    D_801B8604->unkCA = D_801B8608[1];
    D_801B8608 += 2;
}

void func_801AD1D8(void) {
}

void func_801AD1E0(void) {
}

void func_801AD1E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD1F0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD29C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD37C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD408);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD52C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD608);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD69C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD6E4);

void func_801AD85C(void) {
}

void func_801AD864(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD86C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AD954);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADA1C);

void func_801ADAA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADAB0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADB1C);

static void func_801ADC68(s32 arg0) {
    func_801ADED4(arg0);
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADC88);

void func_801ADCF8(void) {
    D_801B8608 += 4;
}

void func_801ADD10(void) {
    D_801B8608 += 3;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADD28);

void func_801ADD40(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADD48);

void func_801ADDF0(void) {
    D_801B8604->unk92 = D_801B8608[1];
    D_801B8604->unk9A = D_801B8608[2];
    D_801B8608 += 3;
}

void func_801ADE20(void) {
}

void func_801ADE28(void) {
}

void func_801ADE30(void) {
}

void func_801ADE38(void) {
}

void func_801ADE40(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADE48);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADED4);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADF74);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801ADFF8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE0CC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE184);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE238);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE30C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE3EC);

void func_801AE47C(void) {
    D_801B8608 += 2;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE494);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE58C);

void func_801AE648(void) {
    s32 value = D_801B8608[1];

    D_801B8608 += 2;
    D_801B8604->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE66C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE7B0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE88C);

void func_801AE958(void) {
}

void func_801AE960(void) {
}

void func_801AE968(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE970);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AE9F8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AEB14);

void func_801AEE84(void) {
}

void func_801AEE8C(void) {
}

void func_801AEE94(void) {
    D_801B8604->unkBC = NULL;
    D_801B8604->unkCC &= 0x2FFFFFF;
    D_801B8604->unkD8 = func_801A16FC(D_801B8608[1]);
    func_801A1188(1);
    D_801B8608 += 2;
}

void func_801AEF10(void) {
    func_801AEE94();
    D_801B8604->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AEF3C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AEF84);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF01C);

void func_801AF0A4(void) {
    D_801B8604->unkBC = D_801B8608 + 1;
    D_801B8608 += 4;
}

void func_801AF0C8(void) {
}

void func_801AF0D0(void) {
}

void func_801AF0D8(void) {
}

void func_801AF0E0(void) {
    D_801B8604_Struct *temp;

    D_801B8604->unkB8 = D_801B8608[1];
    func_801A1188(2);
    temp = D_801B8604;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B8608 += 2;
}

void func_801AF148(void) {
    func_801AF0E0();
    D_801B8604->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF174);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF1EC);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF2B4);

void func_801AF380(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF388);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF3C8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF430);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF498);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF4B0);

void func_801AF6DC(void) {
    D_801B8600->unk0 = 1;
    func_801AF4B0();
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF708);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF818);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF87C);

void func_801AF8F0(void) {
    s32 *unk8 = &D_801B8600->unk8; // a D_801B8600_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B8600->unk0 = 0;
    D_801B85F8->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AF910);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFA1C);

void func_801AFC14(void) {
    D_801B85EC->unk3E = (D_801B85EC->unk4A >> 9) << 7;
    D_801B8608++;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFC40);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFD3C);

void func_801AFDA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFDA8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFE00);

void func_801AFE58(void) {
    D_801B8608 += 2;
}

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFE70);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFEC8);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFF3C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFF8C);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801AFFD0);

INCLUDE_ASM("asm/ovl/effect_250/nonmatchings/effect_250", func_801B01C0);
