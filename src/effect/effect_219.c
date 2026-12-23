/**
 * @file effect_219.c
 * @brief Terra Break
 */
#include "common.h"
#include "effect/effect_219.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801C9D48_FLAG_80 0x80

#define D_801C9D48_VALUE_FF 0xFF

void func_801B1348(void);

void func_801B10FC(void);

void func_801AEF84(void);

void func_801B1718(void);

s32 func_801B0010(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801CAB84;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A008C);

static void func_801A00DC(void) {
    D_801C9CA4->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B2664;
    s32 i;


    for (i = 0; i < D_801B2664_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C9D48;

search:
    val = list[i];
    if (val == D_801C9D48_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C9D48_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C9D48_VALUE_FF) {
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
    list = D_801C9D48;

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

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801C9CA4->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C9CA4->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801C9CAC_Struct *p = D_801C9CAC;
    RECT *rect = D_801CA908;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801C9CA4->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C9CA4->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2B30);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2BC0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2C6C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2DD8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A2F0C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3078);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3144);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3218);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A32C4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A33A8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3440);

void func_801A3634(void) {
    D_801C9CB8_Struct *temp = D_801C9CB8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A365C(void) {
    D_801C9CB8_Struct *temp = D_801C9CB8;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3684);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A36E8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3764);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A38AC);

void func_801A397C(void) {
}

void func_801A3984(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A398C);

void func_801A3A98(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3AA0);

void func_801A3B9C(void) {
    D_801C9CB8_Struct *temp = D_801C9CB8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3BC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3BCC);

void func_801A3DC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A3DD0);

void func_801A3F30(void) {
}

void func_801A3F38(void) {
}

void func_801A3F40(void) {
}

void func_801A3F48(void) {
}

void func_801A3F50(void) {
}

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

void func_801A3F88(void) {
}

void func_801A3F90(void) {
}

void func_801A3F98(void) {
}

void func_801A3FA0(void) {
}

void func_801A3FA8(void) {
}

void func_801A3FB0(void) {
}

void func_801A3FB8(void) {
}

void func_801A3FC0(void) {
}

void func_801A3FC8(void) {
}

void func_801A3FD0(void) {
}

void func_801A3FD8(void) {
}

void func_801A3FE0(void) {
}

void func_801A3FE8(void) {
    D_801C9CBC += 4;
}

void func_801A4000(void) {
}

void func_801A4008(void) {
}

void func_801A4010(void) {
}

void func_801A4018(void) {
}

void func_801A4020(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A4028);

void func_801A44C8(void) {
}

void func_801A44D0(void) {
}

void func_801A44D8(void) {
}

void func_801A44E0(void) {
}

void func_801A44E8(void) {
}

void func_801A44F0(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A44F8);

void func_801A455C(void) {
}

void func_801A4564(void) {
}

void func_801A456C(void) {
}

void func_801A4574(void) {
}

void func_801A457C(void) {
}

void func_801A4584(void) {
}

void func_801A458C(void) {
}

void func_801A4594(void) {
}

void func_801A459C(void) {
}

void func_801A45A4(void) {
}

void func_801A45AC(void) {
}

void func_801A45B4(void) {
}

void func_801A45BC(void) {
}

void func_801A45C4(void) {
}

void func_801A45CC(void) {
}

void func_801A45D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A45DC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A546C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A54D0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A5610);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A56A0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A5734);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A58F0);

void func_801A5B98(void) {
}

void func_801A5BA0(void) {
}

void func_801A5BA8(void) {
}

void func_801A5BB0(void) {
}

void func_801A5BB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A5BC0);

void func_801A5E28(void) {
}

void func_801A5E30(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A5E38);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A5E7C);

void func_801A6084(void) {
}

void func_801A608C(void) {
}

void func_801A6094(void) {
}

void func_801A609C(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A60A4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A60EC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A6134);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A61BC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A62A0);

void func_801A6328(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A6330);

void func_801A6BEC(void) {
}

void func_801A6BF4(void) {
}

void func_801A6BFC(void) {
}

void func_801A6C04(void) {
}

void func_801A6C0C(void) {
}

void func_801A6C14(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A6C1C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A6DB0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A6F74);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A7148);

void func_801A733C(void) {
}

void func_801A7344(void) {
}

void func_801A734C(void) {
}

void func_801A7354(void) {
}

void func_801A735C(void) {
}

void func_801A7364(void) {
}

void func_801A736C(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A7374);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A7554);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A7738);

void func_801A7964(void) {
}

void func_801A796C(void) {
}

void func_801A7974(void) {
}

void func_801A797C(void) {
}

void func_801A7984(void) {
}

void func_801A798C(void) {
}

void func_801A7994(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A799C);

void func_801A7A5C(void) {
}

void func_801A7A64(void) {
}

void func_801A7A6C(void) {
}

void func_801A7A74(void) {
}

void func_801A7A7C(void) {
}

void func_801A7A84(void) {
}

void func_801A7A8C(void) {
}

void func_801A7A94(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A7A9C);

void func_801A7F98(void) {
}

void func_801A7FA0(void) {
}

void func_801A7FA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A7FB0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A8190);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A88E0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A9088);

void func_801A91A8(void) {
}

void func_801A91B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A91B8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A91F4);

void func_801A929C(void) {
}

void func_801A92A4(void) {
}

void func_801A92AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A92B4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A9370);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A9424);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A94DC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A96B8);

void func_801A9A1C(void) {
}

void func_801A9A24(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A9A2C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A9AD8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801A9C90);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA13C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA18C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA250);

void func_801AA404(void) {
    D_801C9C9C_Struct_Unk44 *unk44;

    unk44 = D_801C9C9C->unk44;
    unk44->unk0 = 0;
    D_801C9CBC = NULL;
    D_801C9CA0->unk3E = D_801C9C9C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801AA43C(void) {
    D_801C9CA0->unk3E = (D_801C9CA0->unk4A >> 8) << 7;
    D_801C9CBC++;
}

void func_801AA468(void) {

    D_801C9CBC = (s16 *)((u8 *)D_801C9CBC + D_801C9CBC[1]);
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA488);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA4EC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA5B0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA6E8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA764);

void func_801AA80C(void) {
    D_801C9C9C->unk44->unk37 = 2;
    D_801C9CBC++;
}

void func_801AA83C(void) {
    D_801C9C9C->unk44->unk37 = 3;
    D_801C9CB8->unkB6 = D_801C9CBC[1];
    D_801C9CBC += 2;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA874);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA914);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA968);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AA9BC);

void func_801AAA34(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C9CBC[1] < value) {
        D_801C9CBC += 3;
    } else {
        // The offset is in bytes.
        value = D_801C9CBC[2];
        D_801C9CBC = (s16 *)((u8 *)D_801C9CBC + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AAA90);

void func_801AAB24(void) {
    D_801C9C9C->unk44->unk34 = 0x7F80;
    D_801C9CBC++;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AAB4C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AAC1C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AAC9C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AAD5C);

void func_801AADF0(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AADF8);

void func_801AAFB0(void) {
    D_801C9CBC++;
}

void func_801AAFC8(void) {

    D_801C9CBC = (s16 *)((u8 *)D_801C9CBC + D_801C9CBC[1]);
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AAFE8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB050);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB0AC);

void func_801AB0EC(void) {
    D_801C9CBC += 2;
}

void func_801AB104(void) {
    D_801C9CBC += 2;
}

void func_801AB11C(void) {
    s32 value = D_801C9CBC[2];

    ((D_801C9CAC_Struct *)((u8 *)D_801C9CAC + D_801C9CBC[1]))->unk14 = value;
    D_801C9CBC += 3;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB150);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB1B0);

void func_801AB210(void) {
    D_801C9CB8->unk12 = D_801C9CBC[1];
    D_801C9CBC += 2;
}

void func_801AB234(void) {
    D_801C9CB8->unk12 = D_801C9CBC[1] + D_801C9CB8->unk1B;
    D_801C9CBC += 2;
}

void func_801AB260(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C9CBC[1] < value) {
        D_801C9CBC += 3;
    } else {
        // The offset is in bytes.
        value = D_801C9CBC[2];
        D_801C9CBC = (s16 *)((u8 *)D_801C9CBC + value);
    }
}

void func_801AB2BC(void) {
}

void func_801AB2C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB2CC);

void func_801AB374(void) {
    D_801C9CBC++;
}

void func_801AB38C(void) {
    D_801C9CB4->unk6 = D_801C9CBC[1];
    D_801C9CBC += 2;
}

void func_801AB3BC(void) {
    D_801C9CB8->unk48 = D_801C9CBC[1];
    D_801C9CBC += 2;
}

void func_801AB3E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB3E8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB450);

void func_801AB4B0(void) {
}

void func_801AB4B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB4C0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB600);

void func_801AB6F4(void) {
    s16 *p = D_801C9CBC;
    s32 value = p[1];

    p += 2;
    D_801C9CBC = p;
    value <<= 16;
    D_801C9CA4->unk74 = D_801C9CA4->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB724);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB824);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB8C8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB954);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AB9D0);

void func_801ABB84(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ABB8C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ABDF0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ABE38);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ABEA0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ABEDC);

void func_801AC0A4(void) {
    D_801CAB84 = 0;
}

void func_801AC0B0(void) {
    // The script holds a single byte at this position.
    D_801C9CA4->unkA2 = ((u8 *)D_801C9CBC)[2];
    D_801C9CBC += 2;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC0E0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC150);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC1B0);

void func_801AC228(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C9CBC++;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC24C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC30C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC3A8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC420);

void func_801AC480(void) {
    D_801C9CBC += 2;
}

void func_801AC498(void) {
    D_801C9CBC += 3;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC4B0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC53C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC5B0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC6C0);

void func_801AC73C(void) {
}

void func_801AC744(void) {
}

void func_801AC74C(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC754);

static void func_801AC864(void) {
    s32 value = D_801C9CB8->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C9CBC[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C9CA0->unk4A >> 12) {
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
        D_801C9CB8->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C9CB8->unk4A = value;
        break;
    jump:
        value = D_801C9CBC[2];
        D_801C9CBC = (s16 *)((u8 *)D_801C9CBC + value);
        return;
    skip:
        D_801C9CBC += 3;
        return;
    set_unk3E:
        D_801C9CA0->unk3E = D_801C9CB8->unkC8;
        return;
    }
    D_801C9CBC += 2;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AC980);

void func_801ACA2C(void) {
    D_801C9CBC += 2;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ACA44);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ACA98);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ACAEC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ACB74);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ACBE0);

void func_801ACC40(void) {
}

void func_801ACC48(void) {
    D_801C9CBC++;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ACC60);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ACCD4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ACD54);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD1A8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD2A0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD320);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD3C0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD410);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD520);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD630);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD6EC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD794);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD83C);

void func_801AD8D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD8D8);

void func_801AD950(void) {
}

void func_801AD958(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD960);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AD9A8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ADAA0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ADB9C);

void func_801ADC80(void) {
}

void func_801ADC88(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ADC90);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801ADE64);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE080);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE0C8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE218);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE33C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE41C);

void func_801AE4D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE4D8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE690);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE70C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE7B4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE868);

void func_801AE8C4(void) {
    s32 value = D_801C9CBC[1];

    D_801C9CBC++;
    D_801C9CB8->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AE8E8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AEAF8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AEB38);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AEBE8);

void func_801AEC30(void) {
}

void func_801AEC38(void) {
    s32 index = D_801C9C9C->unkF0;

    D_801C9CB8->unkC[index] = 0;
    D_801C9CB8->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AEC64);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AECE4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AEDEC);

void func_801AEF84(void) {
    func_801A17B8(D_801C9CBC[1]);
    D_801C9CB8->unk1E = 1;
    D_801C9CBC += 2;
}

void func_801AEFD8(void) {
    func_801AEF84();
    D_801C9CB8->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF004);

void func_801AF04C(void) {
    func_801AEF84();
    D_801C9CB8->unk1E = D_801C9CA0->unk4A >> 12;
}

void func_801AF084(void) {
    func_801AEF84();
    D_801C9CB8->unk1E = 9;
}

void func_801AF0B0(void) {
    func_801AEF84();
    D_801C9CB8->unk1C = 5;
}

void func_801AF0DC(void) {
    func_801AEF84();
    D_801C9CB8->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF108);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF148);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF1A8);

void func_801AF1EC(void) {
    D_801C9CB8->unkCA |= D_801C9CB8_STRUCT_UNKCA_FLAG_8000;
    D_801C9CBC++;
}

void func_801AF214(void) {
    D_801C9CB8->unkCA &= ~D_801C9CB8_STRUCT_UNKCA_FLAG_8000;
    D_801C9CBC++;
}

void func_801AF23C(void) {
    func_801A10EC(D_801C9CA0->unk42);
    D_801C9CBC++;
}

void func_801AF278(void) {
    func_801A10EC(D_801C9CA0->unk42);
    D_801C9CBC++;
}

void func_801AF2B4(void) {
    func_801A114C(D_801C9CA0->unk42);
    D_801C9CBC++;
}

void func_801AF2F0(void) {
    D_801C9CB8->unkCA = D_801C9CBC[1];
    D_801C9CBC += 2;
}

void func_801AF314(void) {
}

void func_801AF31C(void) {
}

void func_801AF324(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF32C);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF3D8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF4B8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF544);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF668);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF744);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF7D8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF820);

void func_801AF998(void) {
}

void func_801AF9A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AF9A8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AFA90);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AFB58);

void func_801AFBE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AFBEC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AFC58);

static void func_801AFDA4(s32 arg0) {
    func_801B0010(arg0);
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AFDC4);

void func_801AFE34(void) {
    D_801C9CBC += 4;
}

void func_801AFE4C(void) {
    D_801C9CBC += 3;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AFE64);

void func_801AFE7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AFE84);

void func_801AFF2C(void) {
    D_801C9CB8->unk92 = D_801C9CBC[1];
    D_801C9CB8->unk9A = D_801C9CBC[2];
    D_801C9CBC += 3;
}

void func_801AFF5C(void) {
}

void func_801AFF64(void) {
}

void func_801AFF6C(void) {
}

void func_801AFF74(void) {
}

void func_801AFF7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801AFF84);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0010);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B00B0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0134);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0208);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B02C0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0374);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0448);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0528);

void func_801B05B8(void) {
    D_801C9CBC += 2;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B05D0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B06C8);

void func_801B0784(void) {
    s32 value = D_801C9CBC[1];

    D_801C9CBC += 2;
    D_801C9CB8->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B07A8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B08EC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B09C8);

void func_801B0A94(void) {
}

void func_801B0A9C(void) {
}

void func_801B0AA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0AAC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0B34);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0C50);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B0FC0);

void func_801B10F4(void) {
}

void func_801B10FC(void) {
    D_801C9CB8->unkBC = NULL;
    D_801C9CB8->unkCC &= 0x2FFFFFF;
    D_801C9CB8->unkD8 = func_801A16FC(D_801C9CBC[1]);
    func_801A1188(1);
    D_801C9CBC += 2;
}

void func_801B1178(void) {
    func_801B10FC();
    D_801C9CB8->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B11A4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B11EC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1284);

void func_801B130C(void) {
    D_801C9CB8->unkBC = D_801C9CBC + 1;
    D_801C9CBC += 4;
}

void func_801B1330(void) {
}

void func_801B1338(void) {
}

void func_801B1340(void) {
}

void func_801B1348(void) {
    D_801C9CB8_Struct *temp;

    D_801C9CB8->unkB8 = D_801C9CBC[1];
    func_801A1188(2);
    temp = D_801C9CB8;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C9CBC += 2;
}

void func_801B13B0(void) {
    func_801B1348();
    D_801C9CB8->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B13DC);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1454);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B151C);

void func_801B15E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B15F0);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1630);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1698);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1700);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1718);

void func_801B1944(void) {
    D_801C9CB4->unk0 = 1;
    func_801B1718();
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1970);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1A80);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1AE4);

void func_801B1B58(void) {
    s32 *unk8 = &D_801C9CB4->unk8; // a D_801C9CB4_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C9CB4->unk0 = 0;
    D_801C9CAC->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1B78);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1C84);

void func_801B1E7C(void) {
    D_801C9CA0->unk3E = (D_801C9CA0->unk4A >> 9) << 7;
    D_801C9CBC++;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1EA8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B1FA4);

void func_801B2008(void) {
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B2010);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B2068);

void func_801B20C0(void) {
    D_801C9CBC += 2;
}

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B20D8);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B2130);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B21A4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B21F4);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B2238);

INCLUDE_ASM("asm/ovl/effect_219/nonmatchings/effect_219", func_801B2428);
