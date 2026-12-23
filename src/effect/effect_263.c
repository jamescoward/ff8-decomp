/**
 * @file effect_263.c
 * @brief Massive Anchor
 */
#include "common.h"
#include "effect/effect_263.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801EAB38_FLAG_80 0x80

#define D_801EAB38_VALUE_FF 0xFF

void func_801ADC34(void);

void func_801AD9E8(void);

void func_801AB99C(void);

void func_801AE004(void);

s32 func_801ACA28(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801EB974;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A008C);

static void func_801A00DC(void) {
    D_801EAA94->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AEE9C;
    s32 i;


    for (i = 0; i < D_801AEE9C_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801EAB38;

search:
    val = list[i];
    if (val == D_801EAB38_VALUE_FF) {
        return;
    }
    if ((val & ~D_801EAB38_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801EAB38_VALUE_FF) {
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
    list = D_801EAB38;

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

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801EAA94->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801EAA94->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801EAA9C_Struct *p = D_801EAA9C;
    RECT *rect = D_801EB6F8;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801EAA94->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801EAA94->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A321C);

void func_801A3410(void) {
    D_801EAAA8_Struct *temp = D_801EAAA8;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801EAAA8_Struct *temp = D_801EAAA8;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A387C);

void func_801A3978(void) {
    D_801EAAA8_Struct *temp = D_801EAAA8;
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

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A39B8);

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

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A3BB8);

void func_801A3C44(void) {
}

void func_801A3C4C(void) {
}

void func_801A3C54(void) {
    D_801EAAAC += 4;
}

void func_801A3C6C(void) {
}

void func_801A3C74(void) {
}

void func_801A3C7C(void) {
}

void func_801A3C84(void) {
}

void func_801A3C8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A3C94);

void func_801A4134(void) {
}

void func_801A413C(void) {
}

void func_801A4144(void) {
}

void func_801A414C(void) {
}

void func_801A4154(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A415C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A41A8);

void func_801A420C(void) {
}

void func_801A4214(void) {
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

void func_801A4244(void) {
}

void func_801A424C(void) {
}

void func_801A4254(void) {
}

void func_801A425C(void) {
}

void func_801A4264(void) {
}

void func_801A426C(void) {
}

void func_801A4274(void) {
}

void func_801A427C(void) {
}

void func_801A4284(void) {
}

void func_801A428C(void) {
}

void func_801A4294(void) {
}

void func_801A429C(void) {
}

void func_801A42A4(void) {
}

void func_801A42AC(void) {
}

void func_801A42B4(void) {
}

void func_801A42BC(void) {
}

void func_801A42C4(void) {
}

void func_801A42CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A42D4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A4318);

void func_801A4520(void) {
}

void func_801A4528(void) {
}

void func_801A4530(void) {
}

void func_801A4538(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A4540);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A4588);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A45D0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A4658);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A473C);

void func_801A47C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A47CC);

void func_801A5088(void) {
}

void func_801A5090(void) {
}

void func_801A5098(void) {
}

void func_801A50A0(void) {
}

void func_801A50A8(void) {
}

void func_801A50B0(void) {
}

void func_801A50B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A50C0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5284);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5458);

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

void func_801A567C(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5684);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5864);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5A48);

void func_801A5C74(void) {
}

void func_801A5C7C(void) {
}

void func_801A5C84(void) {
}

void func_801A5C8C(void) {
}

void func_801A5C94(void) {
}

void func_801A5C9C(void) {
}

void func_801A5CA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5CAC);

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

void func_801A5DBC(void) {
}

void func_801A5DC4(void) {
}

void func_801A5DCC(void) {
}

void func_801A5DD4(void) {
}

void func_801A5DDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5DE4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5E20);

void func_801A5EC8(void) {
}

void func_801A5ED0(void) {
}

void func_801A5ED8(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5EE0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A5F9C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A6050);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A6108);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A62E4);

void func_801A6648(void) {
}

void func_801A6650(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A6658);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A6704);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A68BC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A6D68);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A6DB8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A6E7C);

void func_801A7030(void) {
    D_801EAA8C_Struct_Unk44 *unk44;

    unk44 = D_801EAA8C->unk44;
    unk44->unk0 = 0;
    D_801EAAAC = NULL;
    D_801EAA90->unk3E = D_801EAA8C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A7068(void) {
    D_801EAA90->unk3E = (D_801EAA90->unk4A >> 8) << 7;
    D_801EAAAC++;
}

void func_801A7094(void) {

    D_801EAAAC = (s16 *)((u8 *)D_801EAAAC + D_801EAAAC[1]);
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A70B4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7118);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A71DC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7314);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7390);

void func_801A7438(void) {
    D_801EAA8C->unk44->unk37 = 2;
    D_801EAAAC++;
}

void func_801A7468(void) {
    D_801EAA8C->unk44->unk37 = 3;
    D_801EAAA8->unkB6 = D_801EAAAC[1];
    D_801EAAAC += 2;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A74A0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7540);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7594);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A75E8);

void func_801A7660(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801EAAAC[1] < value) {
        D_801EAAAC += 3;
    } else {
        // The offset is in bytes.
        value = D_801EAAAC[2];
        D_801EAAAC = (s16 *)((u8 *)D_801EAAAC + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A76BC);

void func_801A7750(void) {
    D_801EAA8C->unk44->unk34 = 0x7F80;
    D_801EAAAC++;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7778);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7848);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A78C8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7988);

void func_801A7A1C(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7A24);

void func_801A7BDC(void) {
    D_801EAAAC++;
}

void func_801A7BF4(void) {

    D_801EAAAC = (s16 *)((u8 *)D_801EAAAC + D_801EAAAC[1]);
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7C14);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7C7C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7CD8);

void func_801A7D18(void) {
    D_801EAAAC += 2;
}

void func_801A7D30(void) {
    D_801EAAAC += 2;
}

void func_801A7D48(void) {
    s32 value = D_801EAAAC[2];

    ((D_801EAA9C_Struct *)((u8 *)D_801EAA9C + D_801EAAAC[1]))->unk14 = value;
    D_801EAAAC += 3;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7D7C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7DDC);

void func_801A7E3C(void) {
    D_801EAAA8->unk12 = D_801EAAAC[1];
    D_801EAAAC += 2;
}

void func_801A7E60(void) {
    D_801EAAA8->unk12 = D_801EAAAC[1] + D_801EAAA8->unk1B;
    D_801EAAAC += 2;
}

void func_801A7E8C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801EAAAC[1] < value) {
        D_801EAAAC += 3;
    } else {
        // The offset is in bytes.
        value = D_801EAAAC[2];
        D_801EAAAC = (s16 *)((u8 *)D_801EAAAC + value);
    }
}

void func_801A7EE8(void) {
}

void func_801A7EF0(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A7EF8);

void func_801A7FA0(void) {
    D_801EAAAC++;
}

void func_801A7FB8(void) {
    D_801EAAA4->unk6 = D_801EAAAC[1];
    D_801EAAAC += 2;
}

void func_801A7FE8(void) {
    D_801EAAA8->unk48 = D_801EAAAC[1];
    D_801EAAAC += 2;
}

void func_801A800C(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8014);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A807C);

void func_801A80DC(void) {
}

void func_801A80E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A80EC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A822C);

void func_801A8320(void) {
    s16 *p = D_801EAAAC;
    s32 value = p[1];

    p += 2;
    D_801EAAAC = p;
    value <<= 16;
    D_801EAA94->unk74 = D_801EAA94->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8350);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8450);

void func_801A84F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A84FC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8578);

void func_801A872C(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8734);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8998);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A89E0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8A48);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8A84);

void func_801A8C4C(void) {
    D_801EB974 = 0;
}

void func_801A8C58(void) {
    // The script holds a single byte at this position.
    D_801EAA94->unkA2 = ((u8 *)D_801EAAAC)[2];
    D_801EAAAC += 2;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8C88);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8CF8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8D58);

void func_801A8DD0(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801EAAAC++;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8DF4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8EB4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8F50);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A8FC8);

void func_801A9028(void) {
    D_801EAAAC += 2;
}

void func_801A9040(void) {
    D_801EAAAC += 3;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9058);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A90E4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9158);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9268);

void func_801A92E4(void) {
}

void func_801A92EC(void) {
}

void func_801A92F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A92FC);

static void func_801A940C(void) {
    s32 value = D_801EAAA8->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801EAAAC[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801EAA90->unk4A >> 12) {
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
        D_801EAAA8->unk4A = value;
        break;
    default:
        value |= mask;
        D_801EAAA8->unk4A = value;
        break;
    jump:
        value = D_801EAAAC[2];
        D_801EAAAC = (s16 *)((u8 *)D_801EAAAC + value);
        return;
    skip:
        D_801EAAAC += 3;
        return;
    set_unk3E:
        D_801EAA90->unk3E = D_801EAAA8->unkC8;
        return;
    }
    D_801EAAAC += 2;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9528);

void func_801A95D4(void) {
    D_801EAAAC += 2;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A95EC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9640);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9694);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A971C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9788);

void func_801A97E8(void) {
}

void func_801A97F0(void) {
    D_801EAAAC++;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9808);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A987C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A98FC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9D50);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9E48);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9EC8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9F68);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801A9FB8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA0C8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA1D8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA294);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA33C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA3E4);

void func_801AA478(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA480);

void func_801AA4F8(void) {
}

void func_801AA500(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA508);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA550);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA648);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA744);

void func_801AA828(void) {
}

void func_801AA830(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AA838);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AAA0C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AAC28);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AAC70);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AADC0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AAEE4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AAFC4);

void func_801AB078(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB080);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB238);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB2B4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB35C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB410);

void func_801AB46C(void) {
    s32 value = D_801EAAAC[1];

    D_801EAAAC++;
    D_801EAAA8->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB490);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB6A0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB6E0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB790);

void func_801AB7D8(void) {
}

void func_801AB7E0(void) {
    s32 index = D_801EAA8C->unkF0;

    D_801EAAA8->unkC[index] = 0;
    D_801EAAA8->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB80C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AB88C);

void func_801AB994(void) {
}

void func_801AB99C(void) {
    func_801A17B8(D_801EAAAC[1]);
    D_801EAAA8->unk1E = 1;
    D_801EAAAC += 2;
}

void func_801AB9F0(void) {
    func_801AB99C();
    D_801EAAA8->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ABA1C);

void func_801ABA64(void) {
    func_801AB99C();
    D_801EAAA8->unk1E = D_801EAA90->unk4A >> 12;
}

void func_801ABA9C(void) {
    func_801AB99C();
    D_801EAAA8->unk1E = 9;
}

void func_801ABAC8(void) {
    func_801AB99C();
    D_801EAAA8->unk1C = 5;
}

void func_801ABAF4(void) {
    func_801AB99C();
    D_801EAAA8->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ABB20);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ABB60);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ABBC0);

void func_801ABC04(void) {
    D_801EAAA8->unkCA |= D_801EAAA8_STRUCT_UNKCA_FLAG_8000;
    D_801EAAAC++;
}

void func_801ABC2C(void) {
    D_801EAAA8->unkCA &= ~D_801EAAA8_STRUCT_UNKCA_FLAG_8000;
    D_801EAAAC++;
}

void func_801ABC54(void) {
    func_801A10EC(D_801EAA90->unk42);
    D_801EAAAC++;
}

void func_801ABC90(void) {
    func_801A10EC(D_801EAA90->unk42);
    D_801EAAAC++;
}

void func_801ABCCC(void) {
    func_801A114C(D_801EAA90->unk42);
    D_801EAAAC++;
}

void func_801ABD08(void) {
    D_801EAAA8->unkCA = D_801EAAAC[1];
    D_801EAAAC += 2;
}

void func_801ABD2C(void) {
}

void func_801ABD34(void) {
}

void func_801ABD3C(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ABD44);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ABDF0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ABED0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ABF5C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC080);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC15C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC1F0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC238);

void func_801AC3B0(void) {
}

void func_801AC3B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC3C0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC4A8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC570);

void func_801AC5FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC604);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC670);

static void func_801AC7BC(s32 arg0) {
    func_801ACA28(arg0);
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC7DC);

void func_801AC84C(void) {
    D_801EAAAC += 4;
}

void func_801AC864(void) {
    D_801EAAAC += 3;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC87C);

void func_801AC894(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC89C);

void func_801AC944(void) {
    D_801EAAA8->unk92 = D_801EAAAC[1];
    D_801EAAA8->unk9A = D_801EAAAC[2];
    D_801EAAAC += 3;
}

void func_801AC974(void) {
}

void func_801AC97C(void) {
}

void func_801AC984(void) {
}

void func_801AC98C(void) {
}

void func_801AC994(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AC99C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACA28);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACAC8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACB4C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACC20);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACCD8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACD8C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACE60);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACF40);

void func_801ACFD0(void) {
    D_801EAAAC += 2;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ACFE8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AD0E0);

void func_801AD19C(void) {
    s32 value = D_801EAAAC[1];

    D_801EAAAC += 2;
    D_801EAAA8->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AD1C0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AD304);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AD3E0);

void func_801AD4AC(void) {
}

void func_801AD4B4(void) {
}

void func_801AD4BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AD4C4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AD54C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AD668);

void func_801AD9D8(void) {
}

void func_801AD9E0(void) {
}

void func_801AD9E8(void) {
    D_801EAAA8->unkBC = NULL;
    D_801EAAA8->unkCC &= 0x2FFFFFF;
    D_801EAAA8->unkD8 = func_801A16FC(D_801EAAAC[1]);
    func_801A1188(1);
    D_801EAAAC += 2;
}

void func_801ADA64(void) {
    func_801AD9E8();
    D_801EAAA8->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADA90);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADAD8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADB70);

void func_801ADBF8(void) {
    D_801EAAA8->unkBC = D_801EAAAC + 1;
    D_801EAAAC += 4;
}

void func_801ADC1C(void) {
}

void func_801ADC24(void) {
}

void func_801ADC2C(void) {
}

void func_801ADC34(void) {
    D_801EAAA8_Struct *temp;

    D_801EAAA8->unkB8 = D_801EAAAC[1];
    func_801A1188(2);
    temp = D_801EAAA8;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801EAAAC += 2;
}

void func_801ADC9C(void) {
    func_801ADC34();
    D_801EAAA8->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADCC8);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADD40);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADE08);

void func_801ADED4(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADEDC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADF1C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADF84);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801ADFEC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE004);

void func_801AE230(void) {
    D_801EAAA4->unk0 = 1;
    func_801AE004();
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE25C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE36C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE3D0);

void func_801AE444(void) {
    s32 *unk8 = &D_801EAAA4->unk8; // a D_801EAAA4_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801EAAA4->unk0 = 0;
    D_801EAA9C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE464);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE570);

void func_801AE768(void) {
    D_801EAA90->unk3E = (D_801EAA90->unk4A >> 9) << 7;
    D_801EAAAC++;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE794);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE890);

void func_801AE8F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE8FC);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE954);

void func_801AE9AC(void) {
    D_801EAAAC += 2;
}

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AE9C4);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AEA1C);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AEA90);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AEAE0);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AEB24);

INCLUDE_ASM("asm/ovl/effect_263/nonmatchings/effect_263", func_801AED14);
