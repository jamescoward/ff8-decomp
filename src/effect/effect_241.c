/**
 * @file effect_241.c
 * @brief BGH251F2 Gatling Gun
 */
#include "common.h"
#include "effect/effect_241.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801D446C_FLAG_80 0x80

#define D_801D446C_VALUE_FF 0xFF

void func_801AD270(void);

void func_801AD024(void);

void func_801AAFD8(void);

void func_801AD640(void);

s32 func_801AC064(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801D52A8;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A008C);

static void func_801A00DC(void) {
    D_801D43C8->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AE48C;
    s32 i;


    for (i = 0; i < D_801AE48C_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801D446C;

search:
    val = list[i];
    if (val == D_801D446C_VALUE_FF) {
        return;
    }
    if ((val & ~D_801D446C_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801D446C_VALUE_FF) {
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
    list = D_801D446C;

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

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801D43C8->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801D43C8->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801D43D0_Struct *p = D_801D43D0;
    RECT *rect = D_801D502C;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801D43C8->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801D43C8->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A321C);

void func_801A3410(void) {
    D_801D43DC_Struct *temp = D_801D43DC;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801D43DC_Struct *temp = D_801D43DC;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A387C);

void func_801A3978(void) {
    D_801D43DC_Struct *temp = D_801D43DC;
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

void func_801A3A60(void) {
}

void func_801A3A68(void) {
}

void func_801A3A70(void) {
}

void func_801A3A78(void) {
    D_801D43E0 += 4;
}

void func_801A3A90(void) {
}

void func_801A3A98(void) {
}

void func_801A3AA0(void) {
}

void func_801A3AA8(void) {
}

void func_801A3AB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A3AB8);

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

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A3F88);

void func_801A3FEC(void) {
}

void func_801A3FF4(void) {
}

void func_801A3FFC(void) {
}

void func_801A4004(void) {
}

void func_801A400C(void) {
}

void func_801A4014(void) {
}

void func_801A401C(void) {
}

void func_801A4024(void) {
}

void func_801A402C(void) {
}

void func_801A4034(void) {
}

void func_801A403C(void) {
}

void func_801A4044(void) {
}

void func_801A404C(void) {
}

void func_801A4054(void) {
}

void func_801A405C(void) {
}

void func_801A4064(void) {
}

void func_801A406C(void) {
}

void func_801A4074(void) {
}

void func_801A407C(void) {
}

void func_801A4084(void) {
}

void func_801A408C(void) {
}

void func_801A4094(void) {
}

void func_801A409C(void) {
}

void func_801A40A4(void) {
}

void func_801A40AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A40B4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A40F8);

void func_801A4300(void) {
}

void func_801A4308(void) {
}

void func_801A4310(void) {
}

void func_801A4318(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A4320);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A4368);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A43B0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A4438);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A451C);

void func_801A45A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A45AC);

void func_801A4E68(void) {
}

void func_801A4E70(void) {
}

void func_801A4E78(void) {
}

void func_801A4E80(void) {
}

void func_801A4E88(void) {
}

void func_801A4E90(void) {
}

void func_801A4E98(void) {
}

void func_801A4EA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A4EA8);

void func_801A507C(void) {
}

void func_801A5084(void) {
}

void func_801A508C(void) {
}

void func_801A5094(void) {
}

void func_801A509C(void) {
}

void func_801A50A4(void) {
}

void func_801A50AC(void) {
}

void func_801A50B4(void) {
}

void func_801A50BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A50C4);

void func_801A52A8(void) {
}

void func_801A52B0(void) {
}

void func_801A52B8(void) {
}

void func_801A52C0(void) {
}

void func_801A52C8(void) {
}

void func_801A52D0(void) {
}

void func_801A52D8(void) {
}

void func_801A52E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A52E8);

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

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A5420);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A545C);

void func_801A5504(void) {
}

void func_801A550C(void) {
}

void func_801A5514(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A551C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A55D8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A568C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A5744);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A5920);

void func_801A5C84(void) {
}

void func_801A5C8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A5C94);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A5D40);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A5EF8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A63A4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A63F4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A64B8);

void func_801A666C(void) {
    D_801D43C0_Struct_Unk44 *unk44;

    unk44 = D_801D43C0->unk44;
    unk44->unk0 = 0;
    D_801D43E0 = NULL;
    D_801D43C4->unk3E = D_801D43C0->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A66A4(void) {
    D_801D43C4->unk3E = (D_801D43C4->unk4A >> 8) << 7;
    D_801D43E0++;
}

void func_801A66D0(void) {

    D_801D43E0 = (s16 *)((u8 *)D_801D43E0 + D_801D43E0[1]);
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A66F0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6754);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6818);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6950);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A69CC);

void func_801A6A74(void) {
    D_801D43C0->unk44->unk37 = 2;
    D_801D43E0++;
}

void func_801A6AA4(void) {
    D_801D43C0->unk44->unk37 = 3;
    D_801D43DC->unkB6 = D_801D43E0[1];
    D_801D43E0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6ADC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6B7C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6BD0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6C24);

void func_801A6C9C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D43E0[1] < value) {
        D_801D43E0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D43E0[2];
        D_801D43E0 = (s16 *)((u8 *)D_801D43E0 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6CF8);

void func_801A6D8C(void) {
    D_801D43C0->unk44->unk34 = 0x7F80;
    D_801D43E0++;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6DB4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6E84);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6F04);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A6FC4);

void func_801A7058(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7060);

void func_801A7218(void) {
    D_801D43E0++;
}

void func_801A7230(void) {

    D_801D43E0 = (s16 *)((u8 *)D_801D43E0 + D_801D43E0[1]);
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7250);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A72B8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7314);

void func_801A7354(void) {
    D_801D43E0 += 2;
}

void func_801A736C(void) {
    D_801D43E0 += 2;
}

void func_801A7384(void) {
    s32 value = D_801D43E0[2];

    ((D_801D43D0_Struct *)((u8 *)D_801D43D0 + D_801D43E0[1]))->unk14 = value;
    D_801D43E0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A73B8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7418);

void func_801A7478(void) {
    D_801D43DC->unk12 = D_801D43E0[1];
    D_801D43E0 += 2;
}

void func_801A749C(void) {
    D_801D43DC->unk12 = D_801D43E0[1] + D_801D43DC->unk1B;
    D_801D43E0 += 2;
}

void func_801A74C8(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801D43E0[1] < value) {
        D_801D43E0 += 3;
    } else {
        // The offset is in bytes.
        value = D_801D43E0[2];
        D_801D43E0 = (s16 *)((u8 *)D_801D43E0 + value);
    }
}

void func_801A7524(void) {
}

void func_801A752C(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7534);

void func_801A75DC(void) {
    D_801D43E0++;
}

void func_801A75F4(void) {
    D_801D43D8->unk6 = D_801D43E0[1];
    D_801D43E0 += 2;
}

void func_801A7624(void) {
    D_801D43DC->unk48 = D_801D43E0[1];
    D_801D43E0 += 2;
}

void func_801A7648(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7650);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A76B8);

void func_801A7718(void) {
}

void func_801A7720(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7728);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7868);

void func_801A795C(void) {
    s16 *p = D_801D43E0;
    s32 value = p[1];

    p += 2;
    D_801D43E0 = p;
    value <<= 16;
    D_801D43C8->unk74 = D_801D43C8->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A798C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7A8C);

void func_801A7B30(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7B38);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7BB4);

void func_801A7D68(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7D70);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A7FD4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A801C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8084);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A80C0);

void func_801A8288(void) {
    D_801D52A8 = 0;
}

void func_801A8294(void) {
    // The script holds a single byte at this position.
    D_801D43C8->unkA2 = ((u8 *)D_801D43E0)[2];
    D_801D43E0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A82C4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8334);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8394);

void func_801A840C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801D43E0++;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8430);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A84F0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A858C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8604);

void func_801A8664(void) {
    D_801D43E0 += 2;
}

void func_801A867C(void) {
    D_801D43E0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8694);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8720);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8794);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A88A4);

void func_801A8920(void) {
}

void func_801A8928(void) {
}

void func_801A8930(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8938);

static void func_801A8A48(void) {
    s32 value = D_801D43DC->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801D43E0[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801D43C4->unk4A >> 12) {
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
        D_801D43DC->unk4A = value;
        break;
    default:
        value |= mask;
        D_801D43DC->unk4A = value;
        break;
    jump:
        value = D_801D43E0[2];
        D_801D43E0 = (s16 *)((u8 *)D_801D43E0 + value);
        return;
    skip:
        D_801D43E0 += 3;
        return;
    set_unk3E:
        D_801D43C4->unk3E = D_801D43DC->unkC8;
        return;
    }
    D_801D43E0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8B64);

void func_801A8C10(void) {
    D_801D43E0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8C28);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8C7C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8CD0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8D58);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8DC4);

void func_801A8E24(void) {
}

void func_801A8E2C(void) {
    D_801D43E0++;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8E44);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8EB8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A8F38);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A938C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9484);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9504);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A95A4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A95F4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9704);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9814);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A98D0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9978);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9A20);

void func_801A9AB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9ABC);

void func_801A9B34(void) {
}

void func_801A9B3C(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9B44);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9B8C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9C84);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9D80);

void func_801A9E64(void) {
}

void func_801A9E6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801A9E74);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA048);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA264);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA2AC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA3FC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA520);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA600);

void func_801AA6B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA6BC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA874);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA8F0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AA998);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AAA4C);

void func_801AAAA8(void) {
    s32 value = D_801D43E0[1];

    D_801D43E0++;
    D_801D43DC->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AAACC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AACDC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AAD1C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AADCC);

void func_801AAE14(void) {
}

void func_801AAE1C(void) {
    s32 index = D_801D43C0->unkF0;

    D_801D43DC->unkC[index] = 0;
    D_801D43DC->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AAE48);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AAEC8);

void func_801AAFD0(void) {
}

void func_801AAFD8(void) {
    func_801A17B8(D_801D43E0[1]);
    D_801D43DC->unk1E = 1;
    D_801D43E0 += 2;
}

void func_801AB02C(void) {
    func_801AAFD8();
    D_801D43DC->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB058);

void func_801AB0A0(void) {
    func_801AAFD8();
    D_801D43DC->unk1E = D_801D43C4->unk4A >> 12;
}

void func_801AB0D8(void) {
    func_801AAFD8();
    D_801D43DC->unk1E = 9;
}

void func_801AB104(void) {
    func_801AAFD8();
    D_801D43DC->unk1C = 5;
}

void func_801AB130(void) {
    func_801AAFD8();
    D_801D43DC->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB15C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB19C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB1FC);

void func_801AB240(void) {
    D_801D43DC->unkCA |= D_801D43DC_STRUCT_UNKCA_FLAG_8000;
    D_801D43E0++;
}

void func_801AB268(void) {
    D_801D43DC->unkCA &= ~D_801D43DC_STRUCT_UNKCA_FLAG_8000;
    D_801D43E0++;
}

void func_801AB290(void) {
    func_801A10EC(D_801D43C4->unk42);
    D_801D43E0++;
}

void func_801AB2CC(void) {
    func_801A10EC(D_801D43C4->unk42);
    D_801D43E0++;
}

void func_801AB308(void) {
    func_801A114C(D_801D43C4->unk42);
    D_801D43E0++;
}

void func_801AB344(void) {
    D_801D43DC->unkCA = D_801D43E0[1];
    D_801D43E0 += 2;
}

void func_801AB368(void) {
}

void func_801AB370(void) {
}

void func_801AB378(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB380);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB42C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB50C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB598);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB6BC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB798);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB82C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB874);

void func_801AB9EC(void) {
}

void func_801AB9F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AB9FC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ABAE4);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ABBAC);

void func_801ABC38(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ABC40);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ABCAC);

static void func_801ABDF8(s32 arg0) {
    func_801AC064(arg0);
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ABE18);

void func_801ABE88(void) {
    D_801D43E0 += 4;
}

void func_801ABEA0(void) {
    D_801D43E0 += 3;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ABEB8);

void func_801ABED0(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ABED8);

void func_801ABF80(void) {
    D_801D43DC->unk92 = D_801D43E0[1];
    D_801D43DC->unk9A = D_801D43E0[2];
    D_801D43E0 += 3;
}

void func_801ABFB0(void) {
}

void func_801ABFB8(void) {
}

void func_801ABFC0(void) {
}

void func_801ABFC8(void) {
}

void func_801ABFD0(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ABFD8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC064);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC104);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC188);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC25C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC314);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC3C8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC49C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC57C);

void func_801AC60C(void) {
    D_801D43E0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC624);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC71C);

void func_801AC7D8(void) {
    s32 value = D_801D43E0[1];

    D_801D43E0 += 2;
    D_801D43DC->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC7FC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AC940);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ACA1C);

void func_801ACAE8(void) {
}

void func_801ACAF0(void) {
}

void func_801ACAF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ACB00);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ACB88);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ACCA4);

void func_801AD014(void) {
}

void func_801AD01C(void) {
}

void func_801AD024(void) {
    D_801D43DC->unkBC = NULL;
    D_801D43DC->unkCC &= 0x2FFFFFF;
    D_801D43DC->unkD8 = func_801A16FC(D_801D43E0[1]);
    func_801A1188(1);
    D_801D43E0 += 2;
}

void func_801AD0A0(void) {
    func_801AD024();
    D_801D43DC->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD0CC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD114);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD1AC);

void func_801AD234(void) {
    D_801D43DC->unkBC = D_801D43E0 + 1;
    D_801D43E0 += 4;
}

void func_801AD258(void) {
}

void func_801AD260(void) {
}

void func_801AD268(void) {
}

void func_801AD270(void) {
    D_801D43DC_Struct *temp;

    D_801D43DC->unkB8 = D_801D43E0[1];
    func_801A1188(2);
    temp = D_801D43DC;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801D43E0 += 2;
}

void func_801AD2D8(void) {
    func_801AD270();
    D_801D43DC->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD304);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD37C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD444);

void func_801AD510(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD518);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD558);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD5C0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD628);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD640);

void func_801AD86C(void) {
    D_801D43D8->unk0 = 1;
    func_801AD640();
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD898);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AD9A8);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ADA0C);

void func_801ADA80(void) {
    s32 *unk8 = &D_801D43D8->unk8; // a D_801D43D8_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801D43D8->unk0 = 0;
    D_801D43D0->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ADAA0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ADBAC);

void func_801ADDA4(void) {
    D_801D43C4->unk3E = (D_801D43C4->unk4A >> 9) << 7;
    D_801D43E0++;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ADDD0);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ADECC);

void func_801ADF30(void) {
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ADF38);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801ADF90);

void func_801ADFE8(void) {
    D_801D43E0 += 2;
}

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AE000);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AE058);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AE0CC);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AE11C);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AE160);

INCLUDE_ASM("asm/ovl/effect_241/nonmatchings/effect_241", func_801AE350);
