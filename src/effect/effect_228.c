/**
 * @file effect_228.c
 * @brief Ice Strike
 */
#include "common.h"
#include "effect/effect_228.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801BCCE0_FLAG_80 0x80

#define D_801BCCE0_VALUE_FF 0xFF

void func_801ADD64(void);

void func_801ADB18(void);

void func_801AB9A0(void);

void func_801AE134(void);

s32 func_801ACA2C(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801BDB1C;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A008C);

static void func_801A00DC(void) {
    D_801BCC3C->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801AEF9C;
    s32 i;


    for (i = 0; i < D_801AEF9C_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801BCCE0;

search:
    val = list[i];
    if (val == D_801BCCE0_VALUE_FF) {
        return;
    }
    if ((val & ~D_801BCCE0_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801BCCE0_VALUE_FF) {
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
    list = D_801BCCE0;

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

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801BCC3C->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801BCC3C->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801BCC44_Struct *p = D_801BCC44;
    RECT *rect = D_801BD8A0;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801BCC3C->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801BCC3C->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A321C);

void func_801A3410(void) {
    D_801BCC50_Struct *temp = D_801BCC50;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801BCC50_Struct *temp = D_801BCC50;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A387C);

void func_801A3978(void) {
    D_801BCC50_Struct *temp = D_801BCC50;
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

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A39B8);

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

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A3BB8);

void func_801A3C44(void) {
}

void func_801A3C4C(void) {
}

void func_801A3C54(void) {
    D_801BCC54 += 4;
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

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A3C94);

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

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A4164);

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

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A4290);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A42D4);

void func_801A44DC(void) {
}

void func_801A44E4(void) {
}

void func_801A44EC(void) {
}

void func_801A44F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A44FC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A4544);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A458C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A4614);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A46F8);

void func_801A4780(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A4788);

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

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A507C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5240);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5414);

void func_801A5608(void) {
}

void func_801A5610(void) {
}

void func_801A5618(void) {
}

void func_801A5620(void) {
}

void func_801A5628(void) {
}

void func_801A5630(void) {
}

void func_801A5638(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5640);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5820);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5A04);

void func_801A5C30(void) {
}

void func_801A5C38(void) {
}

void func_801A5C40(void) {
}

void func_801A5C48(void) {
}

void func_801A5C50(void) {
}

void func_801A5C58(void) {
}

void func_801A5C60(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5C68);

void func_801A5D28(void) {
}

void func_801A5D30(void) {
}

void func_801A5D38(void) {
}

void func_801A5D40(void) {
}

void func_801A5D48(void) {
}

void func_801A5D50(void) {
}

void func_801A5D58(void) {
}

void func_801A5D60(void) {
}

void func_801A5D68(void) {
}

void func_801A5D70(void) {
}

void func_801A5D78(void) {
}

void func_801A5D80(void) {
}

void func_801A5D88(void) {
}

void func_801A5D90(void) {
}

void func_801A5D98(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5DA0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5DDC);

void func_801A5E84(void) {
}

void func_801A5E8C(void) {
}

void func_801A5E94(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5E9C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A5F58);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A600C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A60C4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A62A0);

void func_801A6604(void) {
}

void func_801A660C(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A6614);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A66C0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A6878);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A6D24);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A6D74);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A6E38);

void func_801A6FEC(void) {
    D_801BCC34_Struct_Unk44 *unk44;

    unk44 = D_801BCC34->unk44;
    unk44->unk0 = 0;
    D_801BCC54 = NULL;
    D_801BCC38->unk3E = D_801BCC34->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A7024(void) {
    D_801BCC38->unk3E = (D_801BCC38->unk4A >> 8) << 7;
    D_801BCC54++;
}

void func_801A7050(void) {

    D_801BCC54 = (s16 *)((u8 *)D_801BCC54 + D_801BCC54[1]);
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7070);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A70D4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7198);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A72D0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A734C);

void func_801A73F4(void) {
    D_801BCC34->unk44->unk37 = 2;
    D_801BCC54++;
}

void func_801A7424(void) {
    D_801BCC34->unk44->unk37 = 3;
    D_801BCC50->unkB6 = D_801BCC54[1];
    D_801BCC54 += 2;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A745C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A74FC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7550);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A75A4);

void func_801A761C(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801BCC54[1] < value) {
        D_801BCC54 += 3;
    } else {
        // The offset is in bytes.
        value = D_801BCC54[2];
        D_801BCC54 = (s16 *)((u8 *)D_801BCC54 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7678);

void func_801A770C(void) {
    D_801BCC34->unk44->unk34 = 0x7F80;
    D_801BCC54++;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7734);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7804);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7884);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7944);

void func_801A79D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A79E0);

void func_801A7B98(void) {
    D_801BCC54++;
}

void func_801A7BB0(void) {

    D_801BCC54 = (s16 *)((u8 *)D_801BCC54 + D_801BCC54[1]);
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7BD0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7C38);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7C94);

void func_801A7CD4(void) {
    D_801BCC54 += 2;
}

void func_801A7CEC(void) {
    D_801BCC54 += 2;
}

void func_801A7D04(void) {
    s32 value = D_801BCC54[2];

    ((D_801BCC44_Struct *)((u8 *)D_801BCC44 + D_801BCC54[1]))->unk14 = value;
    D_801BCC54 += 3;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7D38);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7D98);

void func_801A7DF8(void) {
    D_801BCC50->unk12 = D_801BCC54[1];
    D_801BCC54 += 2;
}

void func_801A7E1C(void) {
    D_801BCC50->unk12 = D_801BCC54[1] + D_801BCC50->unk1B;
    D_801BCC54 += 2;
}

void func_801A7E48(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801BCC54[1] < value) {
        D_801BCC54 += 3;
    } else {
        // The offset is in bytes.
        value = D_801BCC54[2];
        D_801BCC54 = (s16 *)((u8 *)D_801BCC54 + value);
    }
}

void func_801A7EA4(void) {
}

void func_801A7EAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7EB4);

void func_801A7F5C(void) {
    D_801BCC54++;
}

void func_801A7F74(void) {
    D_801BCC4C->unk6 = D_801BCC54[1];
    D_801BCC54 += 2;
}

void func_801A7FA4(void) {
    D_801BCC50->unk48 = D_801BCC54[1];
    D_801BCC54 += 2;
}

void func_801A7FC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A7FD0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8038);

void func_801A8098(void) {
}

void func_801A80A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A80A8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A81E8);

void func_801A82DC(void) {
    s16 *p = D_801BCC54;
    s32 value = p[1];

    p += 2;
    D_801BCC54 = p;
    value <<= 16;
    D_801BCC3C->unk74 = D_801BCC3C->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A830C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A840C);

void func_801A84B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A84B8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8534);

void func_801A86E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A86F0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A899C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A89E4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8A4C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8A88);

void func_801A8C50(void) {
    D_801BDB1C = 0;
}

void func_801A8C5C(void) {
    // The script holds a single byte at this position.
    D_801BCC3C->unkA2 = ((u8 *)D_801BCC54)[2];
    D_801BCC54 += 2;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8C8C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8CFC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8D5C);

void func_801A8DD4(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801BCC54++;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8DF8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8EB8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8F54);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A8FCC);

void func_801A902C(void) {
    D_801BCC54 += 2;
}

void func_801A9044(void) {
    D_801BCC54 += 3;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A905C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A90E8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A915C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A926C);

void func_801A92E8(void) {
}

void func_801A92F0(void) {
}

void func_801A92F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9300);

static void func_801A9410(void) {
    s32 value = D_801BCC50->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801BCC54[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801BCC38->unk4A >> 12) {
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
        D_801BCC50->unk4A = value;
        break;
    default:
        value |= mask;
        D_801BCC50->unk4A = value;
        break;
    jump:
        value = D_801BCC54[2];
        D_801BCC54 = (s16 *)((u8 *)D_801BCC54 + value);
        return;
    skip:
        D_801BCC54 += 3;
        return;
    set_unk3E:
        D_801BCC38->unk3E = D_801BCC50->unkC8;
        return;
    }
    D_801BCC54 += 2;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A952C);

void func_801A95D8(void) {
    D_801BCC54 += 2;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A95F0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9644);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9698);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9720);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A978C);

void func_801A97EC(void) {
}

void func_801A97F4(void) {
    D_801BCC54++;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A980C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9880);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9900);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9D54);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9E4C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9ECC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9F6C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801A9FBC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA0CC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA1DC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA298);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA340);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA3E8);

void func_801AA47C(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA484);

void func_801AA4FC(void) {
}

void func_801AA504(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA50C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA554);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA64C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA748);

void func_801AA82C(void) {
}

void func_801AA834(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AA83C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AAA10);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AAC2C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AAC74);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AADC4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AAEE8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AAFC8);

void func_801AB07C(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB084);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB23C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB2B8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB360);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB414);

void func_801AB470(void) {
    s32 value = D_801BCC54[1];

    D_801BCC54++;
    D_801BCC50->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB494);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB6A4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB6E4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB794);

void func_801AB7DC(void) {
}

void func_801AB7E4(void) {
    s32 index = D_801BCC34->unkF0;

    D_801BCC50->unkC[index] = 0;
    D_801BCC50->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB810);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AB890);

void func_801AB998(void) {
}

void func_801AB9A0(void) {
    func_801A17B8(D_801BCC54[1]);
    D_801BCC50->unk1E = 1;
    D_801BCC54 += 2;
}

void func_801AB9F4(void) {
    func_801AB9A0();
    D_801BCC50->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ABA20);

void func_801ABA68(void) {
    func_801AB9A0();
    D_801BCC50->unk1E = D_801BCC38->unk4A >> 12;
}

void func_801ABAA0(void) {
    func_801AB9A0();
    D_801BCC50->unk1E = 9;
}

void func_801ABACC(void) {
    func_801AB9A0();
    D_801BCC50->unk1C = 5;
}

void func_801ABAF8(void) {
    func_801AB9A0();
    D_801BCC50->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ABB24);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ABB64);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ABBC4);

void func_801ABC08(void) {
    D_801BCC50->unkCA |= D_801BCC50_STRUCT_UNKCA_FLAG_8000;
    D_801BCC54++;
}

void func_801ABC30(void) {
    D_801BCC50->unkCA &= ~D_801BCC50_STRUCT_UNKCA_FLAG_8000;
    D_801BCC54++;
}

void func_801ABC58(void) {
    func_801A10EC(D_801BCC38->unk42);
    D_801BCC54++;
}

void func_801ABC94(void) {
    func_801A10EC(D_801BCC38->unk42);
    D_801BCC54++;
}

void func_801ABCD0(void) {
    func_801A114C(D_801BCC38->unk42);
    D_801BCC54++;
}

void func_801ABD0C(void) {
    D_801BCC50->unkCA = D_801BCC54[1];
    D_801BCC54 += 2;
}

void func_801ABD30(void) {
}

void func_801ABD38(void) {
}

void func_801ABD40(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ABD48);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ABDF4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ABED4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ABF60);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC084);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC160);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC1F4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC23C);

void func_801AC3B4(void) {
}

void func_801AC3BC(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC3C4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC4AC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC574);

void func_801AC600(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC608);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC674);

static void func_801AC7C0(s32 arg0) {
    func_801ACA2C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC7E0);

void func_801AC850(void) {
    D_801BCC54 += 4;
}

void func_801AC868(void) {
    D_801BCC54 += 3;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC880);

void func_801AC898(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC8A0);

void func_801AC948(void) {
    D_801BCC50->unk92 = D_801BCC54[1];
    D_801BCC50->unk9A = D_801BCC54[2];
    D_801BCC54 += 3;
}

void func_801AC978(void) {
}

void func_801AC980(void) {
}

void func_801AC988(void) {
}

void func_801AC990(void) {
}

void func_801AC998(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AC9A0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACA2C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACACC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACB50);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACC24);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACCDC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACD90);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACE64);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACF44);

void func_801ACFD4(void) {
    D_801BCC54 += 2;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ACFEC);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AD0E4);

void func_801AD1A0(void) {
    s32 value = D_801BCC54[1];

    D_801BCC54 += 2;
    D_801BCC50->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AD1C4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AD308);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AD3E4);

void func_801AD4B0(void) {
}

void func_801AD4B8(void) {
}

void func_801AD4C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AD4C8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AD550);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AD66C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AD9DC);

void func_801ADB10(void) {
}

void func_801ADB18(void) {
    D_801BCC50->unkBC = NULL;
    D_801BCC50->unkCC &= 0x2FFFFFF;
    D_801BCC50->unkD8 = func_801A16FC(D_801BCC54[1]);
    func_801A1188(1);
    D_801BCC54 += 2;
}

void func_801ADB94(void) {
    func_801ADB18();
    D_801BCC50->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ADBC0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ADC08);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ADCA0);

void func_801ADD28(void) {
    D_801BCC50->unkBC = D_801BCC54 + 1;
    D_801BCC54 += 4;
}

void func_801ADD4C(void) {
}

void func_801ADD54(void) {
}

void func_801ADD5C(void) {
}

void func_801ADD64(void) {
    D_801BCC50_Struct *temp;

    D_801BCC50->unkB8 = D_801BCC54[1];
    func_801A1188(2);
    temp = D_801BCC50;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801BCC54 += 2;
}

void func_801ADDCC(void) {
    func_801ADD64();
    D_801BCC50->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ADDF8);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ADE70);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801ADF38);

void func_801AE004(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE00C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE04C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE0B4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE11C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE134);

void func_801AE360(void) {
    D_801BCC4C->unk0 = 1;
    func_801AE134();
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE38C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE49C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE500);

void func_801AE574(void) {
    s32 *unk8 = &D_801BCC4C->unk8; // a D_801BCC4C_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801BCC4C->unk0 = 0;
    D_801BCC44->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE594);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE6A0);

void func_801AE898(void) {
    D_801BCC38->unk3E = (D_801BCC38->unk4A >> 9) << 7;
    D_801BCC54++;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE8C4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AE9C0);

void func_801AEA24(void) {
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AEA2C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AEA84);

void func_801AEADC(void) {
    D_801BCC54 += 2;
}

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AEAF4);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AEB4C);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AEBC0);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AEC10);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AEC54);

INCLUDE_ASM("asm/ovl/effect_228/nonmatchings/effect_228", func_801AEE44);
