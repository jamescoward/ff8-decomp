/**
 * @file effect_252.c
 * @brief Corona
 */
#include "common.h"
#include "effect/effect_252.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801B8B40_FLAG_80 0x80

#define D_801B8B40_VALUE_FF 0xFF

void func_801AD3EC(void);

void func_801AD1A0(void);

void func_801AB154(void);

void func_801AD7BC(void);

s32 func_801AC1E0(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801B997C;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A008C);

static void func_801A00DC(void) {
    D_801B8A9C->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AE5A0;
    s32 i;


    for (i = 0; i < D_801AE5A0_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801B8B40;

search:
    val = list[i];
    if (val == D_801B8B40_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B8B40_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B8B40_VALUE_FF) {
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
    list = D_801B8B40;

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

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801B8A9C->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B8A9C->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801B8AA4_Struct *p = D_801B8AA4;
    RECT *rect = D_801B9700;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801B8A9C->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B8A9C->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A321C);

void func_801A3410(void) {
    D_801B8AB0_Struct *temp = D_801B8AB0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801B8AB0_Struct *temp = D_801B8AB0;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A387C);

void func_801A3978(void) {
    D_801B8AB0_Struct *temp = D_801B8AB0;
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
    D_801B8AB4 += 4;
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

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A3AB8);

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

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A3F88);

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

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A40B4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A40F8);

void func_801A4300(void) {
}

void func_801A4308(void) {
}

void func_801A4310(void) {
}

void func_801A4318(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A4320);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A4368);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A43B0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A4438);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A451C);

void func_801A45A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A45AC);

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

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A4EA0);

void func_801A5064(void) {
}

void func_801A506C(void) {
}

void func_801A5074(void) {
}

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

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A50A4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A523C);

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

void func_801A544C(void) {
}

void func_801A5454(void) {
}

void func_801A545C(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A5464);

void func_801A5524(void) {
}

void func_801A552C(void) {
}

void func_801A5534(void) {
}

void func_801A553C(void) {
}

void func_801A5544(void) {
}

void func_801A554C(void) {
}

void func_801A5554(void) {
}

void func_801A555C(void) {
}

void func_801A5564(void) {
}

void func_801A556C(void) {
}

void func_801A5574(void) {
}

void func_801A557C(void) {
}

void func_801A5584(void) {
}

void func_801A558C(void) {
}

void func_801A5594(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A559C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A55D8);

void func_801A5680(void) {
}

void func_801A5688(void) {
}

void func_801A5690(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A5698);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A5754);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A5808);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A58C0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A5A9C);

void func_801A5E00(void) {
}

void func_801A5E08(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A5E10);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A5EBC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6074);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6520);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6570);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6634);

void func_801A67E8(void) {
    D_801B8A94_Struct_Unk44 *unk44;

    unk44 = D_801B8A94->unk44;
    unk44->unk0 = 0;
    D_801B8AB4 = NULL;
    D_801B8A98->unk3E = D_801B8A94->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A6820(void) {
    D_801B8A98->unk3E = (D_801B8A98->unk4A >> 8) << 7;
    D_801B8AB4++;
}

void func_801A684C(void) {

    D_801B8AB4 = (s16 *)((u8 *)D_801B8AB4 + D_801B8AB4[1]);
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A686C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A68D0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6994);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6ACC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6B48);

void func_801A6BF0(void) {
    D_801B8A94->unk44->unk37 = 2;
    D_801B8AB4++;
}

void func_801A6C20(void) {
    D_801B8A94->unk44->unk37 = 3;
    D_801B8AB0->unkB6 = D_801B8AB4[1];
    D_801B8AB4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6C58);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6CF8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6D4C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6DA0);

void func_801A6E18(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B8AB4[1] < value) {
        D_801B8AB4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B8AB4[2];
        D_801B8AB4 = (s16 *)((u8 *)D_801B8AB4 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6E74);

void func_801A6F08(void) {
    D_801B8A94->unk44->unk34 = 0x7F80;
    D_801B8AB4++;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A6F30);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7000);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7080);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7140);

void func_801A71D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A71DC);

void func_801A7394(void) {
    D_801B8AB4++;
}

void func_801A73AC(void) {

    D_801B8AB4 = (s16 *)((u8 *)D_801B8AB4 + D_801B8AB4[1]);
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A73CC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7434);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7490);

void func_801A74D0(void) {
    D_801B8AB4 += 2;
}

void func_801A74E8(void) {
    D_801B8AB4 += 2;
}

void func_801A7500(void) {
    s32 value = D_801B8AB4[2];

    ((D_801B8AA4_Struct *)((u8 *)D_801B8AA4 + D_801B8AB4[1]))->unk14 = value;
    D_801B8AB4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7534);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7594);

void func_801A75F4(void) {
    D_801B8AB0->unk12 = D_801B8AB4[1];
    D_801B8AB4 += 2;
}

void func_801A7618(void) {
    D_801B8AB0->unk12 = D_801B8AB4[1] + D_801B8AB0->unk1B;
    D_801B8AB4 += 2;
}

void func_801A7644(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B8AB4[1] < value) {
        D_801B8AB4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B8AB4[2];
        D_801B8AB4 = (s16 *)((u8 *)D_801B8AB4 + value);
    }
}

void func_801A76A0(void) {
}

void func_801A76A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A76B0);

void func_801A7758(void) {
    D_801B8AB4++;
}

void func_801A7770(void) {
    D_801B8AAC->unk6 = D_801B8AB4[1];
    D_801B8AB4 += 2;
}

void func_801A77A0(void) {
    D_801B8AB0->unk48 = D_801B8AB4[1];
    D_801B8AB4 += 2;
}

void func_801A77C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A77CC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7834);

void func_801A7894(void) {
}

void func_801A789C(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A78A4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A79E4);

void func_801A7AD8(void) {
    s16 *p = D_801B8AB4;
    s32 value = p[1];

    p += 2;
    D_801B8AB4 = p;
    value <<= 16;
    D_801B8A9C->unk74 = D_801B8A9C->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7B08);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7C08);

void func_801A7CAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7CB4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7D30);

void func_801A7EE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A7EEC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8150);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8198);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8200);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A823C);

void func_801A8404(void) {
    D_801B997C = 0;
}

void func_801A8410(void) {
    // The script holds a single byte at this position.
    D_801B8A9C->unkA2 = ((u8 *)D_801B8AB4)[2];
    D_801B8AB4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8440);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A84B0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8510);

void func_801A8588(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B8AB4++;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A85AC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A866C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8708);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8780);

void func_801A87E0(void) {
    D_801B8AB4 += 2;
}

void func_801A87F8(void) {
    D_801B8AB4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8810);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A889C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8910);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8A20);

void func_801A8A9C(void) {
}

void func_801A8AA4(void) {
}

void func_801A8AAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8AB4);

static void func_801A8BC4(void) {
    s32 value = D_801B8AB0->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801B8AB4[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801B8A98->unk4A >> 12) {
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
        D_801B8AB0->unk4A = value;
        break;
    default:
        value |= mask;
        D_801B8AB0->unk4A = value;
        break;
    jump:
        value = D_801B8AB4[2];
        D_801B8AB4 = (s16 *)((u8 *)D_801B8AB4 + value);
        return;
    skip:
        D_801B8AB4 += 3;
        return;
    set_unk3E:
        D_801B8A98->unk3E = D_801B8AB0->unkC8;
        return;
    }
    D_801B8AB4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8CE0);

void func_801A8D8C(void) {
    D_801B8AB4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8DA4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8DF8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8E4C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8ED4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8F40);

void func_801A8FA0(void) {
}

void func_801A8FA8(void) {
    D_801B8AB4++;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A8FC0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9034);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A90B4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9508);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9600);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9680);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9720);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9770);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9880);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9990);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9A4C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9AF4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9B9C);

void func_801A9C30(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9C38);

void func_801A9CB0(void) {
}

void func_801A9CB8(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9CC0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9D08);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9E00);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9EFC);

void func_801A9FE0(void) {
}

void func_801A9FE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801A9FF0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AA1C4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AA3E0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AA428);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AA578);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AA69C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AA77C);

void func_801AA830(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AA838);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AA9F0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AAA6C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AAB14);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AABC8);

void func_801AAC24(void) {
    s32 value = D_801B8AB4[1];

    D_801B8AB4++;
    D_801B8AB0->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AAC48);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AAE58);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AAE98);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AAF48);

void func_801AAF90(void) {
}

void func_801AAF98(void) {
    s32 index = D_801B8A94->unkF0;

    D_801B8AB0->unkC[index] = 0;
    D_801B8AB0->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AAFC4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB044);

void func_801AB14C(void) {
}

void func_801AB154(void) {
    func_801A17B8(D_801B8AB4[1]);
    D_801B8AB0->unk1E = 1;
    D_801B8AB4 += 2;
}

void func_801AB1A8(void) {
    func_801AB154();
    D_801B8AB0->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB1D4);

void func_801AB21C(void) {
    func_801AB154();
    D_801B8AB0->unk1E = D_801B8A98->unk4A >> 12;
}

void func_801AB254(void) {
    func_801AB154();
    D_801B8AB0->unk1E = 9;
}

void func_801AB280(void) {
    func_801AB154();
    D_801B8AB0->unk1C = 5;
}

void func_801AB2AC(void) {
    func_801AB154();
    D_801B8AB0->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB2D8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB318);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB378);

void func_801AB3BC(void) {
    D_801B8AB0->unkCA |= D_801B8AB0_STRUCT_UNKCA_FLAG_8000;
    D_801B8AB4++;
}

void func_801AB3E4(void) {
    D_801B8AB0->unkCA &= ~D_801B8AB0_STRUCT_UNKCA_FLAG_8000;
    D_801B8AB4++;
}

void func_801AB40C(void) {
    func_801A10EC(D_801B8A98->unk42);
    D_801B8AB4++;
}

void func_801AB448(void) {
    func_801A10EC(D_801B8A98->unk42);
    D_801B8AB4++;
}

void func_801AB484(void) {
    func_801A114C(D_801B8A98->unk42);
    D_801B8AB4++;
}

void func_801AB4C0(void) {
    D_801B8AB0->unkCA = D_801B8AB4[1];
    D_801B8AB4 += 2;
}

void func_801AB4E4(void) {
}

void func_801AB4EC(void) {
}

void func_801AB4F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB4FC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB5A8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB688);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB714);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB838);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB914);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB9A8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AB9F0);

void func_801ABB68(void) {
}

void func_801ABB70(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ABB78);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ABC60);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ABD28);

void func_801ABDB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ABDBC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ABE28);

static void func_801ABF74(s32 arg0) {
    func_801AC1E0(arg0);
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ABF94);

void func_801AC004(void) {
    D_801B8AB4 += 4;
}

void func_801AC01C(void) {
    D_801B8AB4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC034);

void func_801AC04C(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC054);

void func_801AC0FC(void) {
    D_801B8AB0->unk92 = D_801B8AB4[1];
    D_801B8AB0->unk9A = D_801B8AB4[2];
    D_801B8AB4 += 3;
}

void func_801AC12C(void) {
}

void func_801AC134(void) {
}

void func_801AC13C(void) {
}

void func_801AC144(void) {
}

void func_801AC14C(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC154);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC1E0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC280);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC304);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC3D8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC490);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC544);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC618);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC6F8);

void func_801AC788(void) {
    D_801B8AB4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC7A0);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC898);

void func_801AC954(void) {
    s32 value = D_801B8AB4[1];

    D_801B8AB4 += 2;
    D_801B8AB0->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AC978);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ACABC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ACB98);

void func_801ACC64(void) {
}

void func_801ACC6C(void) {
}

void func_801ACC74(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ACC7C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ACD04);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ACE20);

void func_801AD190(void) {
}

void func_801AD198(void) {
}

void func_801AD1A0(void) {
    D_801B8AB0->unkBC = NULL;
    D_801B8AB0->unkCC &= 0x2FFFFFF;
    D_801B8AB0->unkD8 = func_801A16FC(D_801B8AB4[1]);
    func_801A1188(1);
    D_801B8AB4 += 2;
}

void func_801AD21C(void) {
    func_801AD1A0();
    D_801B8AB0->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD248);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD290);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD328);

void func_801AD3B0(void) {
    D_801B8AB0->unkBC = D_801B8AB4 + 1;
    D_801B8AB4 += 4;
}

void func_801AD3D4(void) {
}

void func_801AD3DC(void) {
}

void func_801AD3E4(void) {
}

void func_801AD3EC(void) {
    D_801B8AB0_Struct *temp;

    D_801B8AB0->unkB8 = D_801B8AB4[1];
    func_801A1188(2);
    temp = D_801B8AB0;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B8AB4 += 2;
}

void func_801AD454(void) {
    func_801AD3EC();
    D_801B8AB0->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD480);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD4F8);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD5C0);

void func_801AD68C(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD694);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD6D4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD73C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD7A4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AD7BC);

void func_801AD9E8(void) {
    D_801B8AAC->unk0 = 1;
    func_801AD7BC();
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ADA14);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ADB24);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ADB88);

void func_801ADBFC(void) {
    s32 *unk8 = &D_801B8AAC->unk8; // a D_801B8AAC_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B8AAC->unk0 = 0;
    D_801B8AA4->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ADC1C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ADD28);

void func_801ADF20(void) {
    D_801B8A98->unk3E = (D_801B8A98->unk4A >> 9) << 7;
    D_801B8AB4++;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801ADF4C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE048);

void func_801AE0AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE0B4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE10C);

void func_801AE164(void) {
    D_801B8AB4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE17C);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE1D4);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE248);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE298);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE2DC);

INCLUDE_ASM("asm/ovl/effect_252/nonmatchings/effect_252", func_801AE4CC);
