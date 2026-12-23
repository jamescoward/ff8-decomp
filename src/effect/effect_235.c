/**
 * @file effect_235.c
 * @brief Breath
 */
#include "common.h"
#include "effect/effect_235.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801E5018_FLAG_80 0x80

#define D_801E5018_VALUE_FF 0xFF

void func_801AE18C(void);

void func_801ADF40(void);

void func_801ABEF4(void);

void func_801AE55C(void);

s32 func_801ACF80(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801E5E54;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A008C);

static void func_801A00DC(void) {
    D_801E4F74->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF3BC;
    s32 i;


    for (i = 0; i < D_801AF3BC_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801E5018;

search:
    val = list[i];
    if (val == D_801E5018_VALUE_FF) {
        return;
    }
    if ((val & ~D_801E5018_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801E5018_VALUE_FF) {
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
    list = D_801E5018;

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

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801E4F74->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801E4F74->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801E4F7C_Struct *p = D_801E4F7C;
    RECT *rect = D_801E5BD8;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801E4F74->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801E4F74->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A321C);

void func_801A3410(void) {
    D_801E4F88_Struct *temp = D_801E4F88;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801E4F88_Struct *temp = D_801E4F88;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A387C);

void func_801A3978(void) {
    D_801E4F88_Struct *temp = D_801E4F88;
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

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3A20);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3AF8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3B88);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3C6C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3CB8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3D08);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3D60);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3E08);

void func_801A3E44(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3E4C);

void func_801A3ED4(void) {
}

void func_801A3EDC(void) {
    D_801E4F8C += 4;
}

void func_801A3EF4(void) {
}

void func_801A3EFC(void) {
}

void func_801A3F04(void) {
}

void func_801A3F0C(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A3F14);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A47C0);

void func_801A4C60(void) {
}

void func_801A4C68(void) {
}

void func_801A4C70(void) {
}

void func_801A4C78(void) {
}

void func_801A4C80(void) {
}

void func_801A4C88(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A4C90);

void func_801A4CF4(void) {
}

void func_801A4CFC(void) {
}

void func_801A4D04(void) {
}

void func_801A4D0C(void) {
}

void func_801A4D14(void) {
}

void func_801A4D1C(void) {
}

void func_801A4D24(void) {
}

void func_801A4D2C(void) {
}

void func_801A4D34(void) {
}

void func_801A4D3C(void) {
}

void func_801A4D44(void) {
}

void func_801A4D4C(void) {
}

void func_801A4D54(void) {
}

void func_801A4D5C(void) {
}

void func_801A4D64(void) {
}

void func_801A4D6C(void) {
}

void func_801A4D74(void) {
}

void func_801A4D7C(void) {
}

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

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A4DBC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A4E00);

void func_801A5008(void) {
}

void func_801A5010(void) {
}

void func_801A5018(void) {
}

void func_801A5020(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A5028);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A5070);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A50B8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A5140);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A5224);

void func_801A52AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A52B4);

void func_801A5B70(void) {
}

void func_801A5B78(void) {
}

void func_801A5B80(void) {
}

void func_801A5B88(void) {
}

void func_801A5B90(void) {
}

void func_801A5B98(void) {
}

void func_801A5BA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A5BA8);

void func_801A5D6C(void) {
}

void func_801A5D74(void) {
}

void func_801A5D7C(void) {
}

void func_801A5D84(void) {
}

void func_801A5D8C(void) {
}

void func_801A5D94(void) {
}

void func_801A5D9C(void) {
}

void func_801A5DA4(void) {
}

void func_801A5DAC(void) {
}

void func_801A5DB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A5DBC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A5FA0);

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

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A6204);

void func_801A62C4(void) {
}

void func_801A62CC(void) {
}

void func_801A62D4(void) {
}

void func_801A62DC(void) {
}

void func_801A62E4(void) {
}

void func_801A62EC(void) {
}

void func_801A62F4(void) {
}

void func_801A62FC(void) {
}

void func_801A6304(void) {
}

void func_801A630C(void) {
}

void func_801A6314(void) {
}

void func_801A631C(void) {
}

void func_801A6324(void) {
}

void func_801A632C(void) {
}

void func_801A6334(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A633C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A6378);

void func_801A6420(void) {
}

void func_801A6428(void) {
}

void func_801A6430(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A6438);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A64F4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A65A8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A6660);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A683C);

void func_801A6BA0(void) {
}

void func_801A6BA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A6BB0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A6C5C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A6E14);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A72C0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7310);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A73D4);

void func_801A7588(void) {
    D_801E4F6C_Struct_Unk44 *unk44;

    unk44 = D_801E4F6C->unk44;
    unk44->unk0 = 0;
    D_801E4F8C = NULL;
    D_801E4F70->unk3E = D_801E4F6C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A75C0(void) {
    D_801E4F70->unk3E = (D_801E4F70->unk4A >> 8) << 7;
    D_801E4F8C++;
}

void func_801A75EC(void) {

    D_801E4F8C = (s16 *)((u8 *)D_801E4F8C + D_801E4F8C[1]);
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A760C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7670);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7734);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A786C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A78E8);

void func_801A7990(void) {
    D_801E4F6C->unk44->unk37 = 2;
    D_801E4F8C++;
}

void func_801A79C0(void) {
    D_801E4F6C->unk44->unk37 = 3;
    D_801E4F88->unkB6 = D_801E4F8C[1];
    D_801E4F8C += 2;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A79F8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7A98);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7AEC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7B40);

void func_801A7BB8(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E4F8C[1] < value) {
        D_801E4F8C += 3;
    } else {
        // The offset is in bytes.
        value = D_801E4F8C[2];
        D_801E4F8C = (s16 *)((u8 *)D_801E4F8C + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7C14);

void func_801A7CA8(void) {
    D_801E4F6C->unk44->unk34 = 0x7F80;
    D_801E4F8C++;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7CD0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7DA0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7E20);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7EE0);

void func_801A7F74(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A7F7C);

void func_801A8134(void) {
    D_801E4F8C++;
}

void func_801A814C(void) {

    D_801E4F8C = (s16 *)((u8 *)D_801E4F8C + D_801E4F8C[1]);
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A816C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A81D4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8230);

void func_801A8270(void) {
    D_801E4F8C += 2;
}

void func_801A8288(void) {
    D_801E4F8C += 2;
}

void func_801A82A0(void) {
    s32 value = D_801E4F8C[2];

    ((D_801E4F7C_Struct *)((u8 *)D_801E4F7C + D_801E4F8C[1]))->unk14 = value;
    D_801E4F8C += 3;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A82D4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8334);

void func_801A8394(void) {
    D_801E4F88->unk12 = D_801E4F8C[1];
    D_801E4F8C += 2;
}

void func_801A83B8(void) {
    D_801E4F88->unk12 = D_801E4F8C[1] + D_801E4F88->unk1B;
    D_801E4F8C += 2;
}

void func_801A83E4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E4F8C[1] < value) {
        D_801E4F8C += 3;
    } else {
        // The offset is in bytes.
        value = D_801E4F8C[2];
        D_801E4F8C = (s16 *)((u8 *)D_801E4F8C + value);
    }
}

void func_801A8440(void) {
}

void func_801A8448(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8450);

void func_801A84F8(void) {
    D_801E4F8C++;
}

void func_801A8510(void) {
    D_801E4F84->unk6 = D_801E4F8C[1];
    D_801E4F8C += 2;
}

void func_801A8540(void) {
    D_801E4F88->unk48 = D_801E4F8C[1];
    D_801E4F8C += 2;
}

void func_801A8564(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A856C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A85D4);

void func_801A8634(void) {
}

void func_801A863C(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8644);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8784);

void func_801A8878(void) {
    s16 *p = D_801E4F8C;
    s32 value = p[1];

    p += 2;
    D_801E4F8C = p;
    value <<= 16;
    D_801E4F74->unk74 = D_801E4F74->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A88A8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A89A8);

void func_801A8A4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8A54);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8AD0);

void func_801A8C84(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8C8C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8EF0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8F38);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8FA0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A8FDC);

void func_801A91A4(void) {
    D_801E5E54 = 0;
}

void func_801A91B0(void) {
    // The script holds a single byte at this position.
    D_801E4F74->unkA2 = ((u8 *)D_801E4F8C)[2];
    D_801E4F8C += 2;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A91E0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9250);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A92B0);

void func_801A9328(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801E4F8C++;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A934C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A940C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A94A8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9520);

void func_801A9580(void) {
    D_801E4F8C += 2;
}

void func_801A9598(void) {
    D_801E4F8C += 3;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A95B0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A963C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A96B0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A97C0);

void func_801A983C(void) {
}

void func_801A9844(void) {
}

void func_801A984C(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9854);

static void func_801A9964(void) {
    s32 value = D_801E4F88->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801E4F8C[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801E4F70->unk4A >> 12) {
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
        D_801E4F88->unk4A = value;
        break;
    default:
        value |= mask;
        D_801E4F88->unk4A = value;
        break;
    jump:
        value = D_801E4F8C[2];
        D_801E4F8C = (s16 *)((u8 *)D_801E4F8C + value);
        return;
    skip:
        D_801E4F8C += 3;
        return;
    set_unk3E:
        D_801E4F70->unk3E = D_801E4F88->unkC8;
        return;
    }
    D_801E4F8C += 2;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9A80);

void func_801A9B2C(void) {
    D_801E4F8C += 2;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9B44);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9B98);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9BEC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9C74);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9CE0);

void func_801A9D40(void) {
}

void func_801A9D48(void) {
    D_801E4F8C++;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9D60);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9DD4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801A9E54);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA2A8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA3A0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA420);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA4C0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA510);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA620);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA730);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA7EC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA894);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA93C);

void func_801AA9D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AA9D8);

void func_801AAA50(void) {
}

void func_801AAA58(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AAA60);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AAAA8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AABA0);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AAC9C);

void func_801AAD80(void) {
}

void func_801AAD88(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AAD90);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AAF64);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB180);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB1C8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB318);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB43C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB51C);

void func_801AB5D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB5D8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB790);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB80C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB8B4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB968);

void func_801AB9C4(void) {
    s32 value = D_801E4F8C[1];

    D_801E4F8C++;
    D_801E4F88->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AB9E8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ABBF8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ABC38);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ABCE8);

void func_801ABD30(void) {
}

void func_801ABD38(void) {
    s32 index = D_801E4F6C->unkF0;

    D_801E4F88->unkC[index] = 0;
    D_801E4F88->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ABD64);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ABDE4);

void func_801ABEEC(void) {
}

void func_801ABEF4(void) {
    func_801A17B8(D_801E4F8C[1]);
    D_801E4F88->unk1E = 1;
    D_801E4F8C += 2;
}

void func_801ABF48(void) {
    func_801ABEF4();
    D_801E4F88->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ABF74);

void func_801ABFBC(void) {
    func_801ABEF4();
    D_801E4F88->unk1E = D_801E4F70->unk4A >> 12;
}

void func_801ABFF4(void) {
    func_801ABEF4();
    D_801E4F88->unk1E = 9;
}

void func_801AC020(void) {
    func_801ABEF4();
    D_801E4F88->unk1C = 5;
}

void func_801AC04C(void) {
    func_801ABEF4();
    D_801E4F88->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC078);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC0B8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC118);

void func_801AC15C(void) {
    D_801E4F88->unkCA |= D_801E4F88_STRUCT_UNKCA_FLAG_8000;
    D_801E4F8C++;
}

void func_801AC184(void) {
    D_801E4F88->unkCA &= ~D_801E4F88_STRUCT_UNKCA_FLAG_8000;
    D_801E4F8C++;
}

void func_801AC1AC(void) {
    func_801A10EC(D_801E4F70->unk42);
    D_801E4F8C++;
}

void func_801AC1E8(void) {
    func_801A10EC(D_801E4F70->unk42);
    D_801E4F8C++;
}

void func_801AC224(void) {
    func_801A114C(D_801E4F70->unk42);
    D_801E4F8C++;
}

void func_801AC260(void) {
    D_801E4F88->unkCA = D_801E4F8C[1];
    D_801E4F8C += 2;
}

void func_801AC284(void) {
}

void func_801AC28C(void) {
}

void func_801AC294(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC29C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC348);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC428);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC4B4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC5D8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC6B4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC748);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC790);

void func_801AC908(void) {
}

void func_801AC910(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AC918);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACA00);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACAC8);

void func_801ACB54(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACB5C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACBC8);

static void func_801ACD14(s32 arg0) {
    func_801ACF80(arg0);
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACD34);

void func_801ACDA4(void) {
    D_801E4F8C += 4;
}

void func_801ACDBC(void) {
    D_801E4F8C += 3;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACDD4);

void func_801ACDEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACDF4);

void func_801ACE9C(void) {
    D_801E4F88->unk92 = D_801E4F8C[1];
    D_801E4F88->unk9A = D_801E4F8C[2];
    D_801E4F8C += 3;
}

void func_801ACECC(void) {
}

void func_801ACED4(void) {
}

void func_801ACEDC(void) {
}

void func_801ACEE4(void) {
}

void func_801ACEEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACEF4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ACF80);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD020);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD0A4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD178);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD230);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD2E4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD3B8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD498);

void func_801AD528(void) {
    D_801E4F8C += 2;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD540);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD638);

void func_801AD6F4(void) {
    s32 value = D_801E4F8C[1];

    D_801E4F8C += 2;
    D_801E4F88->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD718);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD85C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AD938);

void func_801ADA04(void) {
}

void func_801ADA0C(void) {
}

void func_801ADA14(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ADA1C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ADAA4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ADBC0);

void func_801ADF30(void) {
}

void func_801ADF38(void) {
}

void func_801ADF40(void) {
    D_801E4F88->unkBC = NULL;
    D_801E4F88->unkCC &= 0x2FFFFFF;
    D_801E4F88->unkD8 = func_801A16FC(D_801E4F8C[1]);
    func_801A1188(1);
    D_801E4F8C += 2;
}

void func_801ADFBC(void) {
    func_801ADF40();
    D_801E4F88->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801ADFE8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE030);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE0C8);

void func_801AE150(void) {
    D_801E4F88->unkBC = D_801E4F8C + 1;
    D_801E4F8C += 4;
}

void func_801AE174(void) {
}

void func_801AE17C(void) {
}

void func_801AE184(void) {
}

void func_801AE18C(void) {
    D_801E4F88_Struct *temp;

    D_801E4F88->unkB8 = D_801E4F8C[1];
    func_801A1188(2);
    temp = D_801E4F88;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801E4F8C += 2;
}

void func_801AE1F4(void) {
    func_801AE18C();
    D_801E4F88->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE220);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE298);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE360);

void func_801AE42C(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE434);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE474);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE4DC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE544);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE55C);

void func_801AE788(void) {
    D_801E4F84->unk0 = 1;
    func_801AE55C();
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE7B4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE8C4);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE928);

void func_801AE99C(void) {
    s32 *unk8 = &D_801E4F84->unk8; // a D_801E4F84_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801E4F84->unk0 = 0;
    D_801E4F7C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AE9BC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AEAC8);

void func_801AECC0(void) {
    D_801E4F70->unk3E = (D_801E4F70->unk4A >> 9) << 7;
    D_801E4F8C++;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AECEC);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AEDE8);

void func_801AEE4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AEE54);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AEEAC);

void func_801AEF04(void) {
    D_801E4F8C += 2;
}

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AEF1C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AEF74);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AEFE8);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AF038);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AF07C);

INCLUDE_ASM("asm/ovl/effect_235/nonmatchings/effect_235", func_801AF26C);
