/**
 * @file effect_246.c
 * @brief BGH251F2 4th Turret Exploding
 */
#include "common.h"
#include "cd.h"
#include "battle.h"
#include "effect/effect_246.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801CD008_FLAG_80 0x80

#define D_801CD008_VALUE_FF 0xFF

void func_801AD094(void);

void func_801ACE48(void);

void func_801AADFC(void);

void func_801AD464(void);

void func_801A0FB4(s32 arg0);

void func_801AD8C4(void);

s32 func_801ABE88(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A10EC(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

static void func_801A0214(void);

extern u8 D_801CDE44;

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A008C);

static void func_801A00DC(void) {
    D_801CCF64->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0184);

static void func_801A0214(void) {
    func_800B36B8(384);
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0BAC);

void func_801A0E50(void) {
    func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AE294;
    s32 i;


    for (i = 0; i < D_801AE294_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801CD008;

search:
    val = list[i];
    if (val == D_801CD008_VALUE_FF) {
        return;
    }
    if ((val & ~D_801CD008_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801CD008_VALUE_FF) {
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
    list = D_801CD008;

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

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801CCF64->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801CCF64->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801CCF6C_Struct *p = D_801CCF6C;
    RECT *rect = D_801CDBC8;

    rect += p->unk40.bytes[3]++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801CCF64->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801CCF64->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A321C);

void func_801A3410(void) {
    D_801CCF78_Struct *temp = D_801CCF78;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801CCF78_Struct *temp = D_801CCF78;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A387C);

void func_801A3978(void) {
    D_801CCF78_Struct *temp = D_801CCF78;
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
    D_801CCF7C += 4;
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

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A3AB8);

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

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A3F88);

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

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A40B4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A40F8);

void func_801A4300(void) {
}

void func_801A4308(void) {
}

void func_801A4310(void) {
}

void func_801A4318(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A4320);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A4368);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A43B0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A4438);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A451C);

void func_801A45A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A45AC);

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

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A4EA8);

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

void func_801A50C4(void) {
}

void func_801A50CC(void) {
}

void func_801A50D4(void) {
}

void func_801A50DC(void) {
}

void func_801A50E4(void) {
}

void func_801A50EC(void) {
}

void func_801A50F4(void) {
}

void func_801A50FC(void) {
}

void func_801A5104(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A510C);

void func_801A51CC(void) {
}

void func_801A51D4(void) {
}

void func_801A51DC(void) {
}

void func_801A51E4(void) {
}

void func_801A51EC(void) {
}

void func_801A51F4(void) {
}

void func_801A51FC(void) {
}

void func_801A5204(void) {
}

void func_801A520C(void) {
}

void func_801A5214(void) {
}

void func_801A521C(void) {
}

void func_801A5224(void) {
}

void func_801A522C(void) {
}

void func_801A5234(void) {
}

void func_801A523C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A5244);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A5280);

void func_801A5328(void) {
}

void func_801A5330(void) {
}

void func_801A5338(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A5340);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A53FC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A54B0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A5568);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A5744);

void func_801A5AA8(void) {
}

void func_801A5AB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A5AB8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A5B64);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A5D1C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A61C8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6218);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A62DC);

void func_801A6490(void) {
    D_801CCF5C_Struct_Unk44 *unk44;

    unk44 = D_801CCF5C->unk44;
    unk44->unk0 = 0;
    D_801CCF7C = NULL;
    D_801CCF60->unk3E = D_801CCF5C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A64C8(void) {
    D_801CCF60->unk3E = (D_801CCF60->unk4A >> 8) << 7;
    D_801CCF7C++;
}

void func_801A64F4(void) {

    D_801CCF7C = (s16 *)((u8 *)D_801CCF7C + D_801CCF7C[1]);
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6514);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6578);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A663C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6774);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A67F0);

void func_801A6898(void) {
    D_801CCF5C->unk44->unk37 = 2;
    D_801CCF7C++;
}

void func_801A68C8(void) {
    D_801CCF5C->unk44->unk37 = 3;
    D_801CCF78->unkB6 = D_801CCF7C[1];
    D_801CCF7C += 2;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6900);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A69A0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A69F4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6A48);

void func_801A6AC0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801CCF7C[1] < value) {
        D_801CCF7C += 3;
    } else {
        // The offset is in bytes.
        value = D_801CCF7C[2];
        D_801CCF7C = (s16 *)((u8 *)D_801CCF7C + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6B1C);

void func_801A6BB0(void) {
    D_801CCF5C->unk44->unk34 = 0x7F80;
    D_801CCF7C++;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6BD8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6CA8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6D28);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6DE8);

void func_801A6E7C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A6E84);

void func_801A703C(void) {
    D_801CCF7C++;
}

void func_801A7054(void) {

    D_801CCF7C = (s16 *)((u8 *)D_801CCF7C + D_801CCF7C[1]);
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7074);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A70DC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7138);

void func_801A7178(void) {
    D_801CCF7C += 2;
}

void func_801A7190(void) {
    D_801CCF7C += 2;
}

void func_801A71A8(void) {
    s32 index = D_801CCF7C[1];
    s32 value = D_801CCF7C[2];

    D_801CCF6C->unk14.bytes[index] = value;
    D_801CCF7C += 3;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A71DC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A723C);

void func_801A729C(void) {
    D_801CCF78->unk12 = D_801CCF7C[1];
    D_801CCF7C += 2;
}

void func_801A72C0(void) {
    D_801CCF78->unk12 = D_801CCF7C[1] + D_801CCF78->unk1B;
    D_801CCF7C += 2;
}

void func_801A72EC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801CCF7C[1] < value) {
        D_801CCF7C += 3;
    } else {
        // The offset is in bytes.
        value = D_801CCF7C[2];
        D_801CCF7C = (s16 *)((u8 *)D_801CCF7C + value);
    }
}

void func_801A7348(void) {
}

void func_801A7350(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7358);

void func_801A7400(void) {
    D_801CCF7C++;
}

void func_801A7418(void) {
    D_801CCF74->unk6 = D_801CCF7C[1];
    D_801CCF7C += 2;
}

void func_801A7448(void) {
    D_801CCF78->unk48 = D_801CCF7C[1];
    D_801CCF7C += 2;
}

void func_801A746C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7474);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A74DC);

void func_801A753C(void) {
}

void func_801A7544(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A754C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A768C);

void func_801A7780(void) {
    s16 *p = D_801CCF7C;
    s32 value = p[1];

    p += 2;
    D_801CCF7C = p;
    value <<= 16;
    D_801CCF64->unk74 = D_801CCF64->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A77B0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A78B0);

void func_801A7954(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A795C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A79D8);

void func_801A7B8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7B94);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7DF8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7E40);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7EA8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A7EE4);

void func_801A80AC(void) {
    D_801CDE44 = 0;
}

void func_801A80B8(void) {
    // The script holds a single byte at this position.
    D_801CCF64->unkA2 = ((u8 *)D_801CCF7C)[2];
    D_801CCF7C += 2;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A80E8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8158);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A81B8);

void func_801A8230(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801CCF7C++;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8254);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8314);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A83B0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8428);

void func_801A8488(void) {
    D_801CCF7C += 2;
}

void func_801A84A0(void) {
    D_801CCF7C += 3;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A84B8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8544);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A85B8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A86C8);

void func_801A8744(void) {
}

void func_801A874C(void) {
}

void func_801A8754(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A875C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A886C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8988);

void func_801A8A34(void) {
    D_801CCF7C += 2;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8A4C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8AA0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8AF4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8B7C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8BE8);

void func_801A8C48(void) {
}

void func_801A8C50(void) {
    D_801CCF7C++;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8C68);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8CDC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A8D5C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A91B0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A92A8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9328);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A93C8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9418);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9528);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9638);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A96F4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A979C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9844);

void func_801A98D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A98E0);

void func_801A9958(void) {
}

void func_801A9960(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9968);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A99B0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9AA8);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9BA4);

void func_801A9C88(void) {
}

void func_801A9C90(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9C98);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801A9E6C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA088);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA0D0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA220);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA344);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA424);

void func_801AA4D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA4E0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA698);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA714);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA7BC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA870);

void func_801AA8CC(void) {
    s32 value = D_801CCF7C[1];

    D_801CCF7C++;
    D_801CCF78->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AA8F0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AAB00);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AAB40);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AABF0);

void func_801AAC38(void) {
}

void func_801AAC40(void) {
    s32 index = D_801CCF5C->unkF0;

    D_801CCF78->unkC[index] = 0;
    D_801CCF78->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AAC6C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AACEC);

void func_801AADF4(void) {
}

void func_801AADFC(void) {
    func_801A17B8(D_801CCF7C[1]);
    D_801CCF78->unk1E = 1;
    D_801CCF7C += 2;
}

void func_801AAE50(void) {
    func_801AADFC();
    D_801CCF78->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AAE7C);

void func_801AAEC4(void) {
    func_801AADFC();
    D_801CCF78->unk1E = D_801CCF60->unk4A >> 12;
}

void func_801AAEFC(void) {
    func_801AADFC();
    D_801CCF78->unk1E = 9;
}

void func_801AAF28(void) {
    func_801AADFC();
    D_801CCF78->unk1C = 5;
}

void func_801AAF54(void) {
    func_801AADFC();
    D_801CCF78->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AAF80);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AAFC0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB020);

void func_801AB064(void) {
    D_801CCF78->unkCA |= D_801CCF78_STRUCT_UNKCA_FLAG_8000;
    D_801CCF7C++;
}

void func_801AB08C(void) {
    D_801CCF78->unkCA &= ~D_801CCF78_STRUCT_UNKCA_FLAG_8000;
    D_801CCF7C++;
}

void func_801AB0B4(void) {
    func_801A10EC(D_801CCF60->unk42);
    D_801CCF7C++;
}

void func_801AB0F0(void) {
    func_801A10EC(D_801CCF60->unk42);
    D_801CCF7C++;
}

void func_801AB12C(void) {
    func_801A114C(D_801CCF60->unk42);
    D_801CCF7C++;
}

void func_801AB168(void) {
    D_801CCF78->unkCA = D_801CCF7C[1];
    D_801CCF7C += 2;
}

void func_801AB18C(void) {
}

void func_801AB194(void) {
}

void func_801AB19C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB1A4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB250);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB330);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB3BC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB4E0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB5BC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB650);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB698);

void func_801AB810(void) {
}

void func_801AB818(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB820);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB908);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AB9D0);

void func_801ABA5C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABA64);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABAD0);

static void func_801ABC1C(s32 arg0) {
    func_801ABE88(arg0);
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABC3C);

void func_801ABCAC(void) {
    D_801CCF7C += 4;
}

void func_801ABCC4(void) {
    D_801CCF7C += 3;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABCDC);

void func_801ABCF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABCFC);

void func_801ABDA4(void) {
    D_801CCF78->unk92 = D_801CCF7C[1];
    D_801CCF78->unk9A = D_801CCF7C[2];
    D_801CCF7C += 3;
}

void func_801ABDD4(void) {
}

void func_801ABDDC(void) {
}

void func_801ABDE4(void) {
}

void func_801ABDEC(void) {
}

void func_801ABDF4(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABDFC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABE88);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABF28);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ABFAC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC080);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC138);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC1EC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC2C0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC3A0);

void func_801AC430(void) {
    D_801CCF7C += 2;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC448);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC540);

void func_801AC5FC(void) {
    s32 value = D_801CCF7C[1];

    D_801CCF7C += 2;
    D_801CCF78->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC620);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC764);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC840);

void func_801AC90C(void) {
}

void func_801AC914(void) {
}

void func_801AC91C(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC924);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AC9AC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ACAC8);

void func_801ACE38(void) {
}

void func_801ACE40(void) {
}

void func_801ACE48(void) {
    D_801CCF78->unkBC = NULL;
    D_801CCF78->unkCC &= 0x2FFFFFF;
    D_801CCF78->unkD8 = func_801A16FC(D_801CCF7C[1]);
    func_801A1188(1);
    D_801CCF7C += 2;
}

void func_801ACEC4(void) {
    func_801ACE48();
    D_801CCF78->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ACEF0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ACF38);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ACFD0);

void func_801AD058(void) {
    D_801CCF78->unkBC = D_801CCF7C + 1;
    D_801CCF7C += 4;
}

void func_801AD07C(void) {
}

void func_801AD084(void) {
}

void func_801AD08C(void) {
}

void func_801AD094(void) {
    D_801CCF78_Struct *temp;

    D_801CCF78->unkB8 = D_801CCF7C[1];
    func_801A1188(2);
    temp = D_801CCF78;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801CCF7C += 2;
}

void func_801AD0FC(void) {
    func_801AD094();
    D_801CCF78->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD128);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD1A0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD268);

void func_801AD334(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD33C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD37C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD3E4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD44C);

void func_801AD464(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    s32 (*unkD8)[2];
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801CCF74->unk8;
    *word = 0x80000000;
    D_801CCF64->unk74 = D_801CCF64->unk70;
    word = D_801CC9F8[1];
    value = word[7];
    D_801CCF78 = D_801CCF64->unk90 = (D_801CCF78_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801CD008;
    word = (s32 *)D_801CCF88;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801CD008_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801CCF88[0] = 0;
    D_801CCF6C->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801CCF6C->unk40.word;
    *word = 0;
    D_801CCF6C->unk0 = -0x8000;
    D_801CCF6C->unk2 = 0;
    D_801CCF6C->unk1A = 0;
    D_801CCF74->unkC = 0x04000080;
    D_801CCF6C->unk38 = 8;
    word = &D_801CCF6C->unk14.word;
    *word = 0;
    D_801CCF6C->unk3A = 0;
    D_801CDE44 = 0;
    D_801CDE45 = 0xFF;
    D_801CCF60->unk45 = 0;
    D_801CCF64->unkA2 = 0;
    D_801CCF6C->unk168[2] = 0;
    D_801CCF6C->unk168[1] = 0;
    D_801CCF6C->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801CD908;
    for (i = 0; i < D_801CD908_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801CCF78 or walking it with a struct pointer doesn't match.
    word = &D_801CCF78->unk0;
    for (i = 0; i < D_801CCF6C->unk38; i++) {
        *word = 0;
        word += sizeof(D_801CCF78_Struct) / sizeof(s32);
    }
    func_801A0FB4(0);
    D_801CCF78->unk12 = 0;
    func_801AD8C4();
    // The match needs word for unk84 here, so its rows are indexed by hand.
    word = D_801CCF6C->unk84[0];
    unkD8 = D_801CCF6C->unkD8;
    unk120 = D_801CCF6C->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801CCF6C->unk60[i] = slot;
        // Each pair of halfwords is copied as one word.
        dst = &word[i * 2];
        dst[0] = *(s32 *)&slot->pos.vx;
        dst[1] = *(s32 *)&slot->pos.vz;
        dst = unk120[i];
        dst[0] = *(s32 *)&slot->unk094;
        dst[1] = *(s32 *)&slot->unk098;
        dst = unkD8[i];
        dst[0] = *(s32 *)&slot->unkC;
        dst[1] = *(s32 *)&slot->unk10;
    }
    D_801CCF78->unk0 = D_801CCF64->unk94;
}

void func_801AD690(void) {
    D_801CCF74->unk0 = 1;
    func_801AD464();
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD6BC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD7CC);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD830);

void func_801AD8A4(void) {
    s32 *unk8 = &D_801CCF74->unk8; // a D_801CCF74_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801CCF74->unk0 = 0;
    D_801CCF6C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD8C4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AD9D0);

void func_801ADBC8(void) {
    D_801CCF60->unk3E = (D_801CCF60->unk4A >> 9) << 7;
    D_801CCF7C++;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADBF4);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADCF0);

void func_801ADD54(void) {
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADD5C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADDB4);

void func_801ADE0C(void) {
    D_801CCF7C += 2;
}

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADE24);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADE7C);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADEF0);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADF40);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801ADF84);

INCLUDE_ASM("asm/ovl/effect_246/nonmatchings/effect_246", func_801AE174);
