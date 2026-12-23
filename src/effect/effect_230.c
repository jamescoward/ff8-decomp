/**
 * @file effect_230.c
 * @brief Fire Breath (Quistis)
 */
#include "common.h"
#include "effect/effect_230.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801E927C_FLAG_80 0x80

#define D_801E927C_VALUE_FF 0xFF

void func_801ADA24(void);

void func_801AD7D8(void);

void func_801AB78C(void);

void func_801ADDF4(void);

s32 func_801AC818(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801EA0B8;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A008C);

static void func_801A00DC(void) {
    D_801E91D8->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AEC74;
    s32 i;


    for (i = 0; i < D_801AEC74_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801E927C;

search:
    val = list[i];
    if (val == D_801E927C_VALUE_FF) {
        return;
    }
    if ((val & ~D_801E927C_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801E927C_VALUE_FF) {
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
    list = D_801E927C;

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

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801E91D8->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801E91D8->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801E91E0_Struct *p = D_801E91E0;
    RECT *rect = D_801E9E3C;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801E91D8->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801E91D8->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A321C);

void func_801A3410(void) {
    D_801E91EC_Struct *temp = D_801E91EC;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801E91EC_Struct *temp = D_801E91EC;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A387C);

void func_801A3978(void) {
    D_801E91EC_Struct *temp = D_801E91EC;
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

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A39B8);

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

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A3BB8);

void func_801A3C44(void) {
}

void func_801A3C4C(void) {
}

void func_801A3C54(void) {
    D_801E91F0 += 4;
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

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A3C94);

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

void func_801A415C(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A4164);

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

void func_801A4238(void) {
}

void func_801A4240(void) {
}

void func_801A4248(void) {
}

void func_801A4250(void) {
}

void func_801A4258(void) {
}

void func_801A4260(void) {
}

void func_801A4268(void) {
}

void func_801A4270(void) {
}

void func_801A4278(void) {
}

void func_801A4280(void) {
}

void func_801A4288(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A4290);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A42D4);

void func_801A44DC(void) {
}

void func_801A44E4(void) {
}

void func_801A44EC(void) {
}

void func_801A44F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A44FC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A4544);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A458C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A4614);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A46F8);

void func_801A4780(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A4788);

void func_801A5044(void) {
}

void func_801A504C(void) {
}

void func_801A5054(void) {
}

void func_801A505C(void) {
}

void func_801A5064(void) {
}

void func_801A506C(void) {
}

void func_801A5074(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A507C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A5240);

void func_801A5414(void) {
}

void func_801A541C(void) {
}

void func_801A5424(void) {
}

void func_801A542C(void) {
}

void func_801A5434(void) {
}

void func_801A543C(void) {
}

void func_801A5444(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A544C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A55E4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A57C4);

void func_801A59A8(void) {
}

void func_801A59B0(void) {
}

void func_801A59B8(void) {
}

void func_801A59C0(void) {
}

void func_801A59C8(void) {
}

void func_801A59D0(void) {
}

void func_801A59D8(void) {
}

void func_801A59E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A59E8);

void func_801A5AA8(void) {
}

void func_801A5AB0(void) {
}

void func_801A5AB8(void) {
}

void func_801A5AC0(void) {
}

void func_801A5AC8(void) {
}

void func_801A5AD0(void) {
}

void func_801A5AD8(void) {
}

void func_801A5AE0(void) {
}

void func_801A5AE8(void) {
}

void func_801A5AF0(void) {
}

void func_801A5AF8(void) {
}

void func_801A5B00(void) {
}

void func_801A5B08(void) {
}

void func_801A5B10(void) {
}

void func_801A5B18(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A5B20);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A5B5C);

void func_801A5C04(void) {
}

void func_801A5C0C(void) {
}

void func_801A5C14(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A5C1C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A5CD8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A5D8C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A5E44);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6020);

void func_801A6384(void) {
}

void func_801A638C(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6394);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6440);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A65F8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6AA4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6AF4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6BB8);

void func_801A6D6C(void) {
    D_801E91D0_Struct_Unk44 *unk44;

    unk44 = D_801E91D0->unk44;
    unk44->unk0 = 0;
    D_801E91F0 = NULL;
    D_801E91D4->unk3E = D_801E91D0->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A6DA4(void) {
    D_801E91D4->unk3E = (D_801E91D4->unk4A >> 8) << 7;
    D_801E91F0++;
}

void func_801A6DD0(void) {

    D_801E91F0 = (s16 *)((u8 *)D_801E91F0 + D_801E91F0[1]);
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6DF0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6E54);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A6F18);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7050);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A70CC);

void func_801A7174(void) {
    D_801E91D0->unk44->unk37 = 2;
    D_801E91F0++;
}

void func_801A71A4(void) {
    D_801E91D0->unk44->unk37 = 3;
    D_801E91EC->unkB6 = D_801E91F0[1];
    D_801E91F0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A71DC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A727C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A72D0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7324);

void func_801A739C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E91F0[1] < value) {
        D_801E91F0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801E91F0[2];
        D_801E91F0 = (s16 *)((u8 *)D_801E91F0 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A73F8);

void func_801A748C(void) {
    D_801E91D0->unk44->unk34 = 0x7F80;
    D_801E91F0++;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A74B4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7584);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7604);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A76C4);

void func_801A7758(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7760);

void func_801A7918(void) {
    D_801E91F0++;
}

void func_801A7930(void) {

    D_801E91F0 = (s16 *)((u8 *)D_801E91F0 + D_801E91F0[1]);
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7950);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A79B8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7A14);

void func_801A7A54(void) {
    D_801E91F0 += 2;
}

void func_801A7A6C(void) {
    D_801E91F0 += 2;
}

void func_801A7A84(void) {
    s32 value = D_801E91F0[2];

    ((D_801E91E0_Struct *)((u8 *)D_801E91E0 + D_801E91F0[1]))->unk14 = value;
    D_801E91F0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7AB8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7B18);

void func_801A7B78(void) {
    D_801E91EC->unk12 = D_801E91F0[1];
    D_801E91F0 += 2;
}

void func_801A7B9C(void) {
    D_801E91EC->unk12 = D_801E91F0[1] + D_801E91EC->unk1B;
    D_801E91F0 += 2;
}

void func_801A7BC8(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E91F0[1] < value) {
        D_801E91F0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801E91F0[2];
        D_801E91F0 = (s16 *)((u8 *)D_801E91F0 + value);
    }
}

void func_801A7C24(void) {
}

void func_801A7C2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7C34);

void func_801A7CDC(void) {
    D_801E91F0++;
}

void func_801A7CF4(void) {
    D_801E91E8->unk6 = D_801E91F0[1];
    D_801E91F0 += 2;
}

void func_801A7D24(void) {
    D_801E91EC->unk48 = D_801E91F0[1];
    D_801E91F0 += 2;
}

void func_801A7D48(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7D50);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7DB8);

void func_801A7E18(void) {
}

void func_801A7E20(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7E28);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A7F68);

void func_801A805C(void) {
    s16 *p = D_801E91F0;
    s32 value = p[1];

    p += 2;
    D_801E91F0 = p;
    value <<= 16;
    D_801E91D8->unk74 = D_801E91D8->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A808C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A818C);

void func_801A8230(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8238);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A82B4);

void func_801A8468(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8470);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A86D4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A871C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8784);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A87C0);

void func_801A8988(void) {
    D_801EA0B8 = 0;
}

void func_801A8994(void) {
    // The script holds a single byte at this position.
    D_801E91D8->unkA2 = ((u8 *)D_801E91F0)[2];
    D_801E91F0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A89C4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8A34);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8A94);

void func_801A8B0C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801E91F0++;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8B30);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8BF0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8C8C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8D04);

void func_801A8D64(void) {
    D_801E91F0 += 2;
}

void func_801A8D7C(void) {
    D_801E91F0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8D94);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8E20);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8E94);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A8FA4);

void func_801A9020(void) {
}

void func_801A9028(void) {
}

void func_801A9030(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9038);

static void func_801A9148(void) {
    s32 value = D_801E91EC->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801E91F0[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801E91D4->unk4A >> 12) {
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
        D_801E91EC->unk4A = value;
        break;
    default:
        value |= mask;
        D_801E91EC->unk4A = value;
        break;
    jump:
        value = D_801E91F0[2];
        D_801E91F0 = (s16 *)((u8 *)D_801E91F0 + value);
        return;
    skip:
        D_801E91F0 += 3;
        return;
    set_unk3E:
        D_801E91D4->unk3E = D_801E91EC->unkC8;
        return;
    }
    D_801E91F0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9264);

void func_801A9310(void) {
    D_801E91F0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9328);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A937C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A93D0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9458);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A94C4);

void func_801A9524(void) {
}

void func_801A952C(void) {
    D_801E91F0++;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9544);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A95B8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9638);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9A8C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9B84);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9C04);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9CA4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9CF4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9E04);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9F14);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801A9FD0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA078);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA120);

void func_801AA1B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA1BC);

void func_801AA234(void) {
}

void func_801AA23C(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA244);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA28C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA384);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA480);

void func_801AA564(void) {
}

void func_801AA56C(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA574);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA748);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA964);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AA9AC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AAAFC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AAC20);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AAD00);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AADB4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AAE70);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB028);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB0A4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB14C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB200);

void func_801AB25C(void) {
    s32 value = D_801E91F0[1];

    D_801E91F0++;
    D_801E91EC->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB280);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB490);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB4D0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB580);

void func_801AB5C8(void) {
}

void func_801AB5D0(void) {
    s32 index = D_801E91D0->unkF0;

    D_801E91EC->unkC[index] = 0;
    D_801E91EC->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB5FC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB67C);

void func_801AB784(void) {
}

void func_801AB78C(void) {
    func_801A17B8(D_801E91F0[1]);
    D_801E91EC->unk1E = 1;
    D_801E91F0 += 2;
}

void func_801AB7E0(void) {
    func_801AB78C();
    D_801E91EC->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB80C);

void func_801AB854(void) {
    func_801AB78C();
    D_801E91EC->unk1E = D_801E91D4->unk4A >> 12;
}

void func_801AB88C(void) {
    func_801AB78C();
    D_801E91EC->unk1E = 9;
}

void func_801AB8B8(void) {
    func_801AB78C();
    D_801E91EC->unk1C = 5;
}

void func_801AB8E4(void) {
    func_801AB78C();
    D_801E91EC->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB910);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB950);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AB9B0);

void func_801AB9F4(void) {
    D_801E91EC->unkCA |= D_801E91EC_STRUCT_UNKCA_FLAG_8000;
    D_801E91F0++;
}

void func_801ABA1C(void) {
    D_801E91EC->unkCA &= ~D_801E91EC_STRUCT_UNKCA_FLAG_8000;
    D_801E91F0++;
}

void func_801ABA44(void) {
    func_801A10EC(D_801E91D4->unk42);
    D_801E91F0++;
}

void func_801ABA80(void) {
    func_801A10EC(D_801E91D4->unk42);
    D_801E91F0++;
}

void func_801ABABC(void) {
    func_801A114C(D_801E91D4->unk42);
    D_801E91F0++;
}

void func_801ABAF8(void) {
    D_801E91EC->unkCA = D_801E91F0[1];
    D_801E91F0 += 2;
}

void func_801ABB1C(void) {
}

void func_801ABB24(void) {
}

void func_801ABB2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ABB34);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ABBE0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ABCC0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ABD4C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ABE70);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ABF4C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ABFE0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC028);

void func_801AC1A0(void) {
}

void func_801AC1A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC1B0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC298);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC360);

void func_801AC3EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC3F4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC460);

static void func_801AC5AC(s32 arg0) {
    func_801AC818(arg0);
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC5CC);

void func_801AC63C(void) {
    D_801E91F0 += 4;
}

void func_801AC654(void) {
    D_801E91F0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC66C);

void func_801AC684(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC68C);

void func_801AC734(void) {
    D_801E91EC->unk92 = D_801E91F0[1];
    D_801E91EC->unk9A = D_801E91F0[2];
    D_801E91F0 += 3;
}

void func_801AC764(void) {
}

void func_801AC76C(void) {
}

void func_801AC774(void) {
}

void func_801AC77C(void) {
}

void func_801AC784(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC78C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC818);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC8B8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AC93C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ACA10);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ACAC8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ACB7C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ACC50);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ACD30);

void func_801ACDC0(void) {
    D_801E91F0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ACDD8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ACED0);

void func_801ACF8C(void) {
    s32 value = D_801E91F0[1];

    D_801E91F0 += 2;
    D_801E91EC->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ACFB0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AD0F4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AD1D0);

void func_801AD29C(void) {
}

void func_801AD2A4(void) {
}

void func_801AD2AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AD2B4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AD33C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AD458);

void func_801AD7C8(void) {
}

void func_801AD7D0(void) {
}

void func_801AD7D8(void) {
    D_801E91EC->unkBC = NULL;
    D_801E91EC->unkCC &= 0x2FFFFFF;
    D_801E91EC->unkD8 = func_801A16FC(D_801E91F0[1]);
    func_801A1188(1);
    D_801E91F0 += 2;
}

void func_801AD854(void) {
    func_801AD7D8();
    D_801E91EC->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AD880);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AD8C8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AD960);

void func_801AD9E8(void) {
    D_801E91EC->unkBC = D_801E91F0 + 1;
    D_801E91F0 += 4;
}

void func_801ADA0C(void) {
}

void func_801ADA14(void) {
}

void func_801ADA1C(void) {
}

void func_801ADA24(void) {
    D_801E91EC_Struct *temp;

    D_801E91EC->unkB8 = D_801E91F0[1];
    func_801A1188(2);
    temp = D_801E91EC;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801E91F0 += 2;
}

void func_801ADA8C(void) {
    func_801ADA24();
    D_801E91EC->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ADAB8);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ADB30);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ADBF8);

void func_801ADCC4(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ADCCC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ADD0C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ADD74);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ADDDC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801ADDF4);

void func_801AE020(void) {
    D_801E91E8->unk0 = 1;
    func_801ADDF4();
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE04C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE15C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE1C0);

void func_801AE234(void) {
    s32 *unk8 = &D_801E91E8->unk8; // a D_801E91E8_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801E91E8->unk0 = 0;
    D_801E91E0->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE254);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE360);

void func_801AE558(void) {
    D_801E91D4->unk3E = (D_801E91D4->unk4A >> 9) << 7;
    D_801E91F0++;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE584);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE680);

void func_801AE6E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE6EC);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE744);

void func_801AE79C(void) {
    D_801E91F0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE7B4);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE80C);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE880);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE8D0);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AE914);

INCLUDE_ASM("asm/ovl/effect_230/nonmatchings/effect_230", func_801AEB04);
