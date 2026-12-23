/**
 * @file effect_236.c
 * @brief Gas
 */
#include "common.h"
#include "effect/effect_236.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801F4DD8_FLAG_80 0x80

#define D_801F4DD8_VALUE_FF 0xFF

void func_801ADE88(void);

void func_801ADC3C(void);

void func_801ABBF0(void);

void func_801AE258(void);

s32 func_801ACC7C(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801F5C14;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A008C);

static void func_801A00DC(void) {
    D_801F4D34->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AF0C0;
    s32 i;


    for (i = 0; i < D_801AF0C0_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801F4DD8;

search:
    val = list[i];
    if (val == D_801F4DD8_VALUE_FF) {
        return;
    }
    if ((val & ~D_801F4DD8_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801F4DD8_VALUE_FF) {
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
    list = D_801F4DD8;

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

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801F4D34->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801F4D34->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801F4D3C_Struct *p = D_801F4D3C;
    RECT *rect = D_801F5998;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801F4D34->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801F4D34->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A321C);

void func_801A3410(void) {
    D_801F4D48_Struct *temp = D_801F4D48;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801F4D48_Struct *temp = D_801F4D48;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A3688);

void func_801A3758(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A3760);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A38EC);

void func_801A39F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A3A00);

void func_801A3AFC(void) {
    D_801F4D48_Struct *temp = D_801F4D48;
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
    D_801F4D4C += 4;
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

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A3C3C);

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

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A410C);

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

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A4238);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A427C);

void func_801A4484(void) {
}

void func_801A448C(void) {
}

void func_801A4494(void) {
}

void func_801A449C(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A44A4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A44EC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A4534);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A45BC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A46A0);

void func_801A4728(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A4730);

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

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A5024);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A51E8);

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

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A53FC);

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

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A560C);

void func_801A57F0(void) {
}

void func_801A57F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A5800);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A58C0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A5B70);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A5DC0);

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

void func_801A6018(void) {
}

void func_801A6020(void) {
}

void func_801A6028(void) {
}

void func_801A6030(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A6038);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A6074);

void func_801A611C(void) {
}

void func_801A6124(void) {
}

void func_801A612C(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A6134);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A61F0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A62A4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A635C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A6538);

void func_801A689C(void) {
}

void func_801A68A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A68AC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A6958);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A6B10);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A6FBC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A700C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A70D0);

void func_801A7284(void) {
    D_801F4D2C_Struct_Unk44 *unk44;

    unk44 = D_801F4D2C->unk44;
    unk44->unk0 = 0;
    D_801F4D4C = NULL;
    D_801F4D30->unk3E = D_801F4D2C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A72BC(void) {
    D_801F4D30->unk3E = (D_801F4D30->unk4A >> 8) << 7;
    D_801F4D4C++;
}

void func_801A72E8(void) {

    D_801F4D4C = (s16 *)((u8 *)D_801F4D4C + D_801F4D4C[1]);
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7308);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A736C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7430);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7568);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A75E4);

void func_801A768C(void) {
    D_801F4D2C->unk44->unk37 = 2;
    D_801F4D4C++;
}

void func_801A76BC(void) {
    D_801F4D2C->unk44->unk37 = 3;
    D_801F4D48->unkB6 = D_801F4D4C[1];
    D_801F4D4C += 2;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A76F4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7794);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A77E8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A783C);

void func_801A78B4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801F4D4C[1] < value) {
        D_801F4D4C += 3;
    } else {
        // The offset is in bytes.
        value = D_801F4D4C[2];
        D_801F4D4C = (s16 *)((u8 *)D_801F4D4C + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7910);

void func_801A79A4(void) {
    D_801F4D2C->unk44->unk34 = 0x7F80;
    D_801F4D4C++;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A79CC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7A9C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7B1C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7BDC);

void func_801A7C70(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7C78);

void func_801A7E30(void) {
    D_801F4D4C++;
}

void func_801A7E48(void) {

    D_801F4D4C = (s16 *)((u8 *)D_801F4D4C + D_801F4D4C[1]);
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7E68);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7ED0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7F2C);

void func_801A7F6C(void) {
    D_801F4D4C += 2;
}

void func_801A7F84(void) {
    D_801F4D4C += 2;
}

void func_801A7F9C(void) {
    s32 value = D_801F4D4C[2];

    ((D_801F4D3C_Struct *)((u8 *)D_801F4D3C + D_801F4D4C[1]))->unk14 = value;
    D_801F4D4C += 3;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A7FD0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8030);

void func_801A8090(void) {
    D_801F4D48->unk12 = D_801F4D4C[1];
    D_801F4D4C += 2;
}

void func_801A80B4(void) {
    D_801F4D48->unk12 = D_801F4D4C[1] + D_801F4D48->unk1B;
    D_801F4D4C += 2;
}

void func_801A80E0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801F4D4C[1] < value) {
        D_801F4D4C += 3;
    } else {
        // The offset is in bytes.
        value = D_801F4D4C[2];
        D_801F4D4C = (s16 *)((u8 *)D_801F4D4C + value);
    }
}

void func_801A813C(void) {
}

void func_801A8144(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A814C);

void func_801A81F4(void) {
    D_801F4D4C++;
}

void func_801A820C(void) {
    D_801F4D44->unk6 = D_801F4D4C[1];
    D_801F4D4C += 2;
}

void func_801A823C(void) {
    D_801F4D48->unk48 = D_801F4D4C[1];
    D_801F4D4C += 2;
}

void func_801A8260(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8268);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A82D0);

void func_801A8330(void) {
}

void func_801A8338(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8340);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8480);

void func_801A8574(void) {
    s16 *p = D_801F4D4C;
    s32 value = p[1];

    p += 2;
    D_801F4D4C = p;
    value <<= 16;
    D_801F4D34->unk74 = D_801F4D34->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A85A4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A86A4);

void func_801A8748(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8750);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A87CC);

void func_801A8980(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8988);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8BEC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8C34);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8C9C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8CD8);

void func_801A8EA0(void) {
    D_801F5C14 = 0;
}

void func_801A8EAC(void) {
    // The script holds a single byte at this position.
    D_801F4D34->unkA2 = ((u8 *)D_801F4D4C)[2];
    D_801F4D4C += 2;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8EDC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8F4C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A8FAC);

void func_801A9024(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801F4D4C++;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9048);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9108);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A91A4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A921C);

void func_801A927C(void) {
    D_801F4D4C += 2;
}

void func_801A9294(void) {
    D_801F4D4C += 3;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A92AC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9338);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A93AC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A94BC);

void func_801A9538(void) {
}

void func_801A9540(void) {
}

void func_801A9548(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9550);

static void func_801A9660(void) {
    s32 value = D_801F4D48->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801F4D4C[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801F4D30->unk4A >> 12) {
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
        D_801F4D48->unk4A = value;
        break;
    default:
        value |= mask;
        D_801F4D48->unk4A = value;
        break;
    jump:
        value = D_801F4D4C[2];
        D_801F4D4C = (s16 *)((u8 *)D_801F4D4C + value);
        return;
    skip:
        D_801F4D4C += 3;
        return;
    set_unk3E:
        D_801F4D30->unk3E = D_801F4D48->unkC8;
        return;
    }
    D_801F4D4C += 2;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A977C);

void func_801A9828(void) {
    D_801F4D4C += 2;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9840);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9894);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A98E8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9970);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A99DC);

void func_801A9A3C(void) {
}

void func_801A9A44(void) {
    D_801F4D4C++;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9A5C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9AD0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9B50);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801A9FA4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA09C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA11C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA1BC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA20C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA31C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA42C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA4E8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA590);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA638);

void func_801AA6CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA6D4);

void func_801AA74C(void) {
}

void func_801AA754(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA75C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA7A4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA89C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AA998);

void func_801AAA7C(void) {
}

void func_801AAA84(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AAA8C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AAC60);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AAE7C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AAEC4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB014);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB138);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB218);

void func_801AB2CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB2D4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB48C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB508);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB5B0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB664);

void func_801AB6C0(void) {
    s32 value = D_801F4D4C[1];

    D_801F4D4C++;
    D_801F4D48->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB6E4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB8F4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB934);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AB9E4);

void func_801ABA2C(void) {
}

void func_801ABA34(void) {
    s32 index = D_801F4D2C->unkF0;

    D_801F4D48->unkC[index] = 0;
    D_801F4D48->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ABA60);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ABAE0);

void func_801ABBE8(void) {
}

void func_801ABBF0(void) {
    func_801A17B8(D_801F4D4C[1]);
    D_801F4D48->unk1E = 1;
    D_801F4D4C += 2;
}

void func_801ABC44(void) {
    func_801ABBF0();
    D_801F4D48->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ABC70);

void func_801ABCB8(void) {
    func_801ABBF0();
    D_801F4D48->unk1E = D_801F4D30->unk4A >> 12;
}

void func_801ABCF0(void) {
    func_801ABBF0();
    D_801F4D48->unk1E = 9;
}

void func_801ABD1C(void) {
    func_801ABBF0();
    D_801F4D48->unk1C = 5;
}

void func_801ABD48(void) {
    func_801ABBF0();
    D_801F4D48->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ABD74);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ABDB4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ABE14);

void func_801ABE58(void) {
    D_801F4D48->unkCA |= D_801F4D48_STRUCT_UNKCA_FLAG_8000;
    D_801F4D4C++;
}

void func_801ABE80(void) {
    D_801F4D48->unkCA &= ~D_801F4D48_STRUCT_UNKCA_FLAG_8000;
    D_801F4D4C++;
}

void func_801ABEA8(void) {
    func_801A10EC(D_801F4D30->unk42);
    D_801F4D4C++;
}

void func_801ABEE4(void) {
    func_801A10EC(D_801F4D30->unk42);
    D_801F4D4C++;
}

void func_801ABF20(void) {
    func_801A114C(D_801F4D30->unk42);
    D_801F4D4C++;
}

void func_801ABF5C(void) {
    D_801F4D48->unkCA = D_801F4D4C[1];
    D_801F4D4C += 2;
}

void func_801ABF80(void) {
}

void func_801ABF88(void) {
}

void func_801ABF90(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ABF98);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC044);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC124);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC1B0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC2D4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC3B0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC444);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC48C);

void func_801AC604(void) {
}

void func_801AC60C(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC614);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC6FC);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC7C4);

void func_801AC850(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC858);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AC8C4);

static void func_801ACA10(s32 arg0) {
    func_801ACC7C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACA30);

void func_801ACAA0(void) {
    D_801F4D4C += 4;
}

void func_801ACAB8(void) {
    D_801F4D4C += 3;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACAD0);

void func_801ACAE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACAF0);

void func_801ACB98(void) {
    D_801F4D48->unk92 = D_801F4D4C[1];
    D_801F4D48->unk9A = D_801F4D4C[2];
    D_801F4D4C += 3;
}

void func_801ACBC8(void) {
}

void func_801ACBD0(void) {
}

void func_801ACBD8(void) {
}

void func_801ACBE0(void) {
}

void func_801ACBE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACBF0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACC7C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACD1C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACDA0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACE74);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACF2C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ACFE0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD0B4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD194);

void func_801AD224(void) {
    D_801F4D4C += 2;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD23C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD334);

void func_801AD3F0(void) {
    s32 value = D_801F4D4C[1];

    D_801F4D4C += 2;
    D_801F4D48->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD414);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD558);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD634);

void func_801AD700(void) {
}

void func_801AD708(void) {
}

void func_801AD710(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD718);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD7A0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AD8BC);

void func_801ADC2C(void) {
}

void func_801ADC34(void) {
}

void func_801ADC3C(void) {
    D_801F4D48->unkBC = NULL;
    D_801F4D48->unkCC &= 0x2FFFFFF;
    D_801F4D48->unkD8 = func_801A16FC(D_801F4D4C[1]);
    func_801A1188(1);
    D_801F4D4C += 2;
}

void func_801ADCB8(void) {
    func_801ADC3C();
    D_801F4D48->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ADCE4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ADD2C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ADDC4);

void func_801ADE4C(void) {
    D_801F4D48->unkBC = D_801F4D4C + 1;
    D_801F4D4C += 4;
}

void func_801ADE70(void) {
}

void func_801ADE78(void) {
}

void func_801ADE80(void) {
}

void func_801ADE88(void) {
    D_801F4D48_Struct *temp;

    D_801F4D48->unkB8 = D_801F4D4C[1];
    func_801A1188(2);
    temp = D_801F4D48;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801F4D4C += 2;
}

void func_801ADEF0(void) {
    func_801ADE88();
    D_801F4D48->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ADF1C);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801ADF94);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE05C);

void func_801AE128(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE130);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE170);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE1D8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE240);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE258);

void func_801AE484(void) {
    D_801F4D44->unk0 = 1;
    func_801AE258();
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE4B0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE5C0);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE624);

void func_801AE698(void) {
    s32 *unk8 = &D_801F4D44->unk8; // a D_801F4D44_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801F4D44->unk0 = 0;
    D_801F4D3C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE6B8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE7C4);

void func_801AE9BC(void) {
    D_801F4D30->unk3E = (D_801F4D30->unk4A >> 9) << 7;
    D_801F4D4C++;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AE9E8);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AEAE4);

void func_801AEB48(void) {
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AEB50);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AEBA8);

void func_801AEC00(void) {
    D_801F4D4C += 2;
}

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AEC18);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AEC70);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AECE4);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AED34);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AED78);

INCLUDE_ASM("asm/ovl/effect_236/nonmatchings/effect_236", func_801AEF68);
