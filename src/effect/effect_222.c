/**
 * @file effect_222.c
 * @brief Water
 */
#include "common.h"
#include "effect/effect_222.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801C7B48_FLAG_80 0x80

#define D_801C7B48_VALUE_FF 0xFF

void func_801AE04C(void);

void func_801ADE00(void);

void func_801ABDB4(void);

void func_801AE41C(void);

s32 func_801ACE40(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801C8984;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A008C);

static void func_801A00DC(void) {
    D_801C7AA4->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF270;
    s32 i;


    for (i = 0; i < D_801AF270_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C7B48;

search:
    val = list[i];
    if (val == D_801C7B48_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C7B48_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C7B48_VALUE_FF) {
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
    list = D_801C7B48;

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

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801C7AA4->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C7AA4->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801C7AAC_Struct *p = D_801C7AAC;
    RECT *rect = D_801C8708;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801C7AA4->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C7AA4->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A321C);

void func_801A3410(void) {
    D_801C7AB8_Struct *temp = D_801C7AB8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801C7AB8_Struct *temp = D_801C7AB8;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A387C);

void func_801A3978(void) {
    D_801C7AB8_Struct *temp = D_801C7AB8;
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

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A39B8);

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
    D_801C7ABC += 4;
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

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A3C10);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A40B0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A4398);

void func_801A4738(void) {
}

void func_801A4740(void) {
}

void func_801A4748(void) {
}

void func_801A4750(void) {
}

void func_801A4758(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A4760);

void func_801A47C4(void) {
}

void func_801A47CC(void) {
}

void func_801A47D4(void) {
}

void func_801A47DC(void) {
}

void func_801A47E4(void) {
}

void func_801A47EC(void) {
}

void func_801A47F4(void) {
}

void func_801A47FC(void) {
}

void func_801A4804(void) {
}

void func_801A480C(void) {
}

void func_801A4814(void) {
}

void func_801A481C(void) {
}

void func_801A4824(void) {
}

void func_801A482C(void) {
}

void func_801A4834(void) {
}

void func_801A483C(void) {
}

void func_801A4844(void) {
}

void func_801A484C(void) {
}

void func_801A4854(void) {
}

void func_801A485C(void) {
}

void func_801A4864(void) {
}

void func_801A486C(void) {
}

void func_801A4874(void) {
}

void func_801A487C(void) {
}

void func_801A4884(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A488C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A48D0);

void func_801A4AD8(void) {
}

void func_801A4AE0(void) {
}

void func_801A4AE8(void) {
}

void func_801A4AF0(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A4AF8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A4B40);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A4B88);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A4C10);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A4CF4);

void func_801A4D7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A4D84);

void func_801A5640(void) {
}

void func_801A5648(void) {
}

void func_801A5650(void) {
}

void func_801A5658(void) {
}

void func_801A5660(void) {
}

void func_801A5668(void) {
}

void func_801A5670(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A5678);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A583C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A5A10);

void func_801A5C04(void) {
}

void func_801A5C0C(void) {
}

void func_801A5C14(void) {
}

void func_801A5C1C(void) {
}

void func_801A5C24(void) {
}

void func_801A5C2C(void) {
}

void func_801A5C34(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A5C3C);

void func_801A5E1C(void) {
}

void func_801A5E24(void) {
}

void func_801A5E2C(void) {
}

void func_801A5E34(void) {
}

void func_801A5E3C(void) {
}

void func_801A5E44(void) {
}

void func_801A5E4C(void) {
}

void func_801A5E54(void) {
}

void func_801A5E5C(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A5E64);

void func_801A5F24(void) {
}

void func_801A5F2C(void) {
}

void func_801A5F34(void) {
}

void func_801A5F3C(void) {
}

void func_801A5F44(void) {
}

void func_801A5F4C(void) {
}

void func_801A5F54(void) {
}

void func_801A5F5C(void) {
}

void func_801A5F64(void) {
}

void func_801A5F6C(void) {
}

void func_801A5F74(void) {
}

void func_801A5F7C(void) {
}

void func_801A5F84(void) {
}

void func_801A5F8C(void) {
}

void func_801A5F94(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A5F9C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A5FD8);

void func_801A6080(void) {
}

void func_801A6088(void) {
}

void func_801A6090(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A6098);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A6154);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A6208);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A62C0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A649C);

void func_801A6800(void) {
}

void func_801A6808(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A6810);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A68BC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A6A74);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A6F20);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A6F70);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7034);

void func_801A71E8(void) {
    D_801C7A9C_Struct_Unk44 *unk44;

    unk44 = D_801C7A9C->unk44;
    unk44->unk0 = 0;
    D_801C7ABC = NULL;
    D_801C7AA0->unk3E = D_801C7A9C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A7220(void) {
    D_801C7AA0->unk3E = (D_801C7AA0->unk4A >> 8) << 7;
    D_801C7ABC++;
}

void func_801A724C(void) {

    D_801C7ABC = (s16 *)((u8 *)D_801C7ABC + D_801C7ABC[1]);
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A726C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A72D0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7394);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A74CC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7548);

void func_801A75F0(void) {
    D_801C7A9C->unk44->unk37 = 2;
    D_801C7ABC++;
}

void func_801A7620(void) {
    D_801C7A9C->unk44->unk37 = 3;
    D_801C7AB8->unkB6 = D_801C7ABC[1];
    D_801C7ABC += 2;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7658);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A76F8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A774C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A77A0);

void func_801A7818(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C7ABC[1] < value) {
        D_801C7ABC += 3;
    } else {
        // The offset is in bytes.
        value = D_801C7ABC[2];
        D_801C7ABC = (s16 *)((u8 *)D_801C7ABC + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7874);

void func_801A7908(void) {
    D_801C7A9C->unk44->unk34 = 0x7F80;
    D_801C7ABC++;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7930);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7A00);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7A80);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7B40);

void func_801A7BD4(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7BDC);

void func_801A7D94(void) {
    D_801C7ABC++;
}

void func_801A7DAC(void) {

    D_801C7ABC = (s16 *)((u8 *)D_801C7ABC + D_801C7ABC[1]);
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7DCC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7E34);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7E90);

void func_801A7ED0(void) {
    D_801C7ABC += 2;
}

void func_801A7EE8(void) {
    D_801C7ABC += 2;
}

void func_801A7F00(void) {
    s32 value = D_801C7ABC[2];

    ((D_801C7AAC_Struct *)((u8 *)D_801C7AAC + D_801C7ABC[1]))->unk14 = value;
    D_801C7ABC += 3;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7F34);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A7F94);

void func_801A7FF4(void) {
    D_801C7AB8->unk12 = D_801C7ABC[1];
    D_801C7ABC += 2;
}

void func_801A8018(void) {
    D_801C7AB8->unk12 = D_801C7ABC[1] + D_801C7AB8->unk1B;
    D_801C7ABC += 2;
}

void func_801A8044(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C7ABC[1] < value) {
        D_801C7ABC += 3;
    } else {
        // The offset is in bytes.
        value = D_801C7ABC[2];
        D_801C7ABC = (s16 *)((u8 *)D_801C7ABC + value);
    }
}

void func_801A80A0(void) {
}

void func_801A80A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A80B0);

void func_801A8158(void) {
    D_801C7ABC++;
}

void func_801A8170(void) {
    D_801C7AB4->unk6 = D_801C7ABC[1];
    D_801C7ABC += 2;
}

void func_801A81A0(void) {
    D_801C7AB8->unk48 = D_801C7ABC[1];
    D_801C7ABC += 2;
}

void func_801A81C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A81CC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8234);

void func_801A8294(void) {
}

void func_801A829C(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A82A4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A83E4);

void func_801A84D8(void) {
    s16 *p = D_801C7ABC;
    s32 value = p[1];

    p += 2;
    D_801C7ABC = p;
    value <<= 16;
    D_801C7AA4->unk74 = D_801C7AA4->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8508);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8608);

void func_801A8750(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8758);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A87D4);

void func_801A8988(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8990);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8BF4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8C3C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8CA4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8CE0);

void func_801A8EA8(void) {
    D_801C8984 = 0;
}

void func_801A8EB4(void) {
    // The script holds a single byte at this position.
    D_801C7AA4->unkA2 = ((u8 *)D_801C7ABC)[2];
    D_801C7ABC += 2;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8EE4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8F54);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A8FB4);

void func_801A902C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C7ABC++;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9050);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9110);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A91AC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9224);

void func_801A9284(void) {
    D_801C7ABC += 2;
}

void func_801A929C(void) {
    D_801C7ABC += 3;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A92B4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9340);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A93B4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A94C4);

void func_801A9540(void) {
}

void func_801A9548(void) {
}

void func_801A9550(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9558);

static void func_801A9668(void) {
    s32 value = D_801C7AB8->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C7ABC[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C7AA0->unk4A >> 12) {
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
        D_801C7AB8->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C7AB8->unk4A = value;
        break;
    jump:
        value = D_801C7ABC[2];
        D_801C7ABC = (s16 *)((u8 *)D_801C7ABC + value);
        return;
    skip:
        D_801C7ABC += 3;
        return;
    set_unk3E:
        D_801C7AA0->unk3E = D_801C7AB8->unkC8;
        return;
    }
    D_801C7ABC += 2;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9784);

void func_801A9830(void) {
    D_801C7ABC += 2;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9848);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A989C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A98F0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9978);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A99E4);

void func_801A9A44(void) {
}

void func_801A9A4C(void) {
    D_801C7ABC++;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9A64);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9AD8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9B58);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801A9FAC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA0A4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA124);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA1C4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA214);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA324);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA434);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA4F0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA598);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA640);

void func_801AA6D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA6DC);

void func_801AA754(void) {
}

void func_801AA75C(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA764);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA7AC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA8A4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AA9A0);

void func_801AAA84(void) {
}

void func_801AAA8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AAA94);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AAC68);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AAE84);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AAECC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB01C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB140);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB220);

void func_801AB2D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB2DC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB494);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB510);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB5B8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB66C);

void func_801AB6C8(void) {
    s32 value = D_801C7ABC[1];

    D_801C7ABC++;
    D_801C7AB8->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB6EC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB8FC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB93C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AB9EC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ABA34);

void func_801ABBF8(void) {
    s32 index = D_801C7A9C->unkF0;

    D_801C7AB8->unkC[index] = 0;
    D_801C7AB8->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ABC24);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ABCA4);

void func_801ABDAC(void) {
}

void func_801ABDB4(void) {
    func_801A17B8(D_801C7ABC[1]);
    D_801C7AB8->unk1E = 1;
    D_801C7ABC += 2;
}

void func_801ABE08(void) {
    func_801ABDB4();
    D_801C7AB8->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ABE34);

void func_801ABE7C(void) {
    func_801ABDB4();
    D_801C7AB8->unk1E = D_801C7AA0->unk4A >> 12;
}

void func_801ABEB4(void) {
    func_801ABDB4();
    D_801C7AB8->unk1E = 9;
}

void func_801ABEE0(void) {
    func_801ABDB4();
    D_801C7AB8->unk1C = 5;
}

void func_801ABF0C(void) {
    func_801ABDB4();
    D_801C7AB8->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ABF38);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ABF78);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ABFD8);

void func_801AC01C(void) {
    D_801C7AB8->unkCA |= D_801C7AB8_STRUCT_UNKCA_FLAG_8000;
    D_801C7ABC++;
}

void func_801AC044(void) {
    D_801C7AB8->unkCA &= ~D_801C7AB8_STRUCT_UNKCA_FLAG_8000;
    D_801C7ABC++;
}

void func_801AC06C(void) {
    func_801A10EC(D_801C7AA0->unk42);
    D_801C7ABC++;
}

void func_801AC0A8(void) {
    func_801A10EC(D_801C7AA0->unk42);
    D_801C7ABC++;
}

void func_801AC0E4(void) {
    func_801A114C(D_801C7AA0->unk42);
    D_801C7ABC++;
}

void func_801AC120(void) {
    D_801C7AB8->unkCA = D_801C7ABC[1];
    D_801C7ABC += 2;
}

void func_801AC144(void) {
}

void func_801AC14C(void) {
}

void func_801AC154(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC15C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC208);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC2E8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC374);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC498);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC574);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC608);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC650);

void func_801AC7C8(void) {
}

void func_801AC7D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC7D8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC8C0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AC988);

void func_801ACA14(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACA1C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACA88);

static void func_801ACBD4(s32 arg0) {
    func_801ACE40(arg0);
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACBF4);

void func_801ACC64(void) {
    D_801C7ABC += 4;
}

void func_801ACC7C(void) {
    D_801C7ABC += 3;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACC94);

void func_801ACCAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACCB4);

void func_801ACD5C(void) {
    D_801C7AB8->unk92 = D_801C7ABC[1];
    D_801C7AB8->unk9A = D_801C7ABC[2];
    D_801C7ABC += 3;
}

void func_801ACD8C(void) {
}

void func_801ACD94(void) {
}

void func_801ACD9C(void) {
}

void func_801ACDA4(void) {
}

void func_801ACDAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACDB4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACE40);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACEE0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ACF64);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD038);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD0F0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD1A4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD278);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD358);

void func_801AD3E8(void) {
    D_801C7ABC += 2;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD400);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD4F8);

void func_801AD5B4(void) {
    s32 value = D_801C7ABC[1];

    D_801C7ABC += 2;
    D_801C7AB8->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD5D8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD71C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD7F8);

void func_801AD8C4(void) {
}

void func_801AD8CC(void) {
}

void func_801AD8D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD8DC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AD964);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ADA80);

void func_801ADDF0(void) {
}

void func_801ADDF8(void) {
}

void func_801ADE00(void) {
    D_801C7AB8->unkBC = NULL;
    D_801C7AB8->unkCC &= 0x2FFFFFF;
    D_801C7AB8->unkD8 = func_801A16FC(D_801C7ABC[1]);
    func_801A1188(1);
    D_801C7ABC += 2;
}

void func_801ADE7C(void) {
    func_801ADE00();
    D_801C7AB8->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ADEA8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ADEF0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801ADF88);

void func_801AE010(void) {
    D_801C7AB8->unkBC = D_801C7ABC + 1;
    D_801C7ABC += 4;
}

void func_801AE034(void) {
}

void func_801AE03C(void) {
}

void func_801AE044(void) {
}

void func_801AE04C(void) {
    D_801C7AB8_Struct *temp;

    D_801C7AB8->unkB8 = D_801C7ABC[1];
    func_801A1188(2);
    temp = D_801C7AB8;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C7ABC += 2;
}

void func_801AE0B4(void) {
    func_801AE04C();
    D_801C7AB8->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE0E0);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE158);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE220);

void func_801AE2EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE2F4);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE334);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE39C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE404);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE41C);

void func_801AE648(void) {
    D_801C7AB4->unk0 = 1;
    func_801AE41C();
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE674);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE784);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE7E8);

void func_801AE85C(void) {
    s32 *unk8 = &D_801C7AB4->unk8; // a D_801C7AB4_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C7AB4->unk0 = 0;
    D_801C7AAC->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE87C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AE988);

void func_801AEB80(void) {
    D_801C7AA0->unk3E = (D_801C7AA0->unk4A >> 9) << 7;
    D_801C7ABC++;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AEBAC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AECA8);

void func_801AED0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AED14);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AED6C);

void func_801AEDC4(void) {
    D_801C7ABC += 2;
}

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AEDDC);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AEE34);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AEEA8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AEEF8);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AEF3C);

INCLUDE_ASM("asm/ovl/effect_222/nonmatchings/effect_222", func_801AF12C);
