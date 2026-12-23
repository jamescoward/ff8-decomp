/**
 * @file effect_204.c
 * @brief Alexander Summon (Holy Judgment)
 */
#include "common.h"
#include "effect/effect_204.h"
#include "cd.h"
#include "battle.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801916FC(s16 arg0);

void func_80191188(u8 arg0);

void func_801917B8(s16 arg0);

#define D_801B4A0C_FLAG_80 0x80

#define D_801B4A0C_VALUE_FF 0xFF

void func_801A083C(void);

void func_801A05F0(void);

void func_8019E5A4(void);

void func_801A0C0C(void);

s32 func_8019F630(s32 arg0);

s32 func_80191674(s32 arg0);

void func_8019114C(s32 arg0);

void func_80191938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_80190214(void);

extern u8 D_801B5848;

void func_801910EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190000);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019008C);

static void func_801900DC(void) {
    D_801B4968->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190120);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190184);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190214);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190234);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190500);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190600);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190608);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190850);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190868);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801908D8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019098C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801909DC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190A20);

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190A74);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190AD8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190B44);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190BAC);

s32 func_80190E50(void) {
    return func_80190214();
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190E70);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190EF4);

static void func_80190F3C(void) {
    s32 *ptr = D_801A1BEC;
    s32 i;


    for (i = 0; i < D_801A1BEC_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_80190F60(void) {
}

void func_80190F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190F70);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80190FB4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191030);

void func_801910EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801B4A0C;

search:
    val = list[i];
    if (val == D_801B4A0C_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B4A0C_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B4A0C_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_8019114C(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801B4A0C;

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

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191188);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801911DC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191324);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801913B4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191440);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801915C0);

static s32 func_80191604(s32 arg0) {
    s32 ret;

    ret = D_801B4968->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B4968->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191638);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191674);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801916CC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801916FC);

void func_80191748(void) {
}

void func_80191750(void) {
}

void func_80191758(void) {
}

void func_80191760(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191768);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801917B8);

RECT *func_801918C4(void) {
    D_801B4970_Struct *p = D_801B4970;
    RECT *rect = D_801B55CC;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801918F0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191938);

void func_801919C4(s32 arg0, s32 arg1) {
    func_80191938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801919E4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191AA8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191B14);

static s32 func_80191B8C(s32 arg0) {
    return ((D_801B4968->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B4968->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191BC4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191C64);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191DC4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80191EE4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192040);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801920C4);

void func_8019218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192194);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801921F8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801922E8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019247C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192628);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801926E8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192818);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192894);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192910);

void func_80192994(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019299C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192A48);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192BB4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192CE8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192E54);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192F20);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80192FF4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801930A0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193184);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019321C);

void func_80193410(void) {
    D_801B497C_Struct *temp = D_801B497C;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80193438(void) {
    D_801B497C_Struct *temp = D_801B497C;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193460);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801934C4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193540);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193688);

void func_80193758(void) {
}

void func_80193760(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193768);

void func_80193874(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019387C);

void func_80193978(void) {
    D_801B497C_Struct *temp = D_801B497C;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801939A0(void) {
}

void func_801939A8(void) {
}

void func_801939B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801939B8);

void func_80193B18(void) {
}

void func_80193B20(void) {
}

void func_80193B28(void) {
}

void func_80193B30(void) {
}

void func_80193B38(void) {
}

void func_80193B40(void) {
}

void func_80193B48(void) {
}

void func_80193B50(void) {
}

void func_80193B58(void) {
}

void func_80193B60(void) {
}

void func_80193B68(void) {
}

void func_80193B70(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193B78);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193C50);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193CE0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193DC4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193E10);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193E60);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193EB8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193F60);

void func_80193F9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80193FA4);

void func_8019402C(void) {
}

void func_80194034(void) {
    D_801B4980 += 4;
}

void func_8019404C(void) {
}

void func_80194054(void) {
}

void func_8019405C(void) {
}

void func_80194064(void) {
}

void func_8019406C(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80194074);

void func_80194514(void) {
}

void func_8019451C(void) {
}

void func_80194524(void) {
}

void func_8019452C(void) {
}

void func_80194534(void) {
}

void func_8019453C(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80194544);

void func_801945A8(void) {
}

void func_801945B0(void) {
}

void func_801945B8(void) {
}

void func_801945C0(void) {
}

void func_801945C8(void) {
}

void func_801945D0(void) {
}

void func_801945D8(void) {
}

void func_801945E0(void) {
}

void func_801945E8(void) {
}

void func_801945F0(void) {
}

void func_801945F8(void) {
}

void func_80194600(void) {
}

void func_80194608(void) {
}

void func_80194610(void) {
}

void func_80194618(void) {
}

void func_80194620(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80194628);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801954B8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019551C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019565C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801956EC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80195780);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019593C);

void func_80195BE4(void) {
}

void func_80195BEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80195BF4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80195F20);

void func_80196F0C(void) {
}

void func_80196F14(void) {
}

void func_80196F1C(void) {
}

void func_80196F24(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80196F2C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80196F70);

void func_80197178(void) {
}

void func_80197180(void) {
}

void func_80197188(void) {
}

void func_80197190(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197198);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801971E0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197228);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801972B0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197394);

void func_8019741C(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197424);

void func_80197CE0(void) {
}

void func_80197CE8(void) {
}

void func_80197CF0(void) {
}

void func_80197CF8(void) {
}

void func_80197D00(void) {
}

void func_80197D08(void) {
}

void func_80197D10(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197D18);

void func_80197EDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80197EE4);

void func_801980D8(void) {
}

void func_801980E0(void) {
}

void func_801980E8(void) {
}

void func_801980F0(void) {
}

void func_801980F8(void) {
}

void func_80198100(void) {
}

void func_80198108(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198110);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801982F0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801984D4);

void func_80198700(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198708);

void func_8019888C(void) {
}

void func_80198894(void) {
}

void func_8019889C(void) {
}

void func_801988A4(void) {
}

void func_801988AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801988B4);

void func_80198974(void) {
}

void func_8019897C(void) {
}

void func_80198984(void) {
}

void func_8019898C(void) {
}

void func_80198994(void) {
}

void func_8019899C(void) {
}

void func_801989A4(void) {
}

void func_801989AC(void) {
}

void func_801989B4(void) {
}

void func_801989BC(void) {
}

void func_801989C4(void) {
}

void func_801989CC(void) {
}

void func_801989D4(void) {
}

void func_801989DC(void) {
}

void func_801989E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801989EC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198A28);

void func_80198AD0(void) {
}

void func_80198AD8(void) {
}

void func_80198AE0(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198AE8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198BA4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198C58);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198D10);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80198EEC);

void func_80199250(void) {
}

void func_80199258(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80199260);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019930C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801994C4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80199970);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801999C0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80199A84);

void func_80199C38(void) {
    D_801B4960_Struct_Unk44 *unk44;

    unk44 = D_801B4960->unk44;
    unk44->unk0 = 0;
    D_801B4980 = NULL;
    D_801B4964->unk3E = D_801B4960->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_80199C70(void) {
    D_801B4964->unk3E = (D_801B4964->unk4A >> 8) << 7;
    D_801B4980++;
}

void func_80199C9C(void) {

    D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[1]);
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80199CBC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80199D20);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80199DE4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80199F1C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_80199F98);

void func_8019A040(void) {
    D_801B4960->unk44->unk37 = 2;
    D_801B4980++;
}

void func_8019A070(void) {
    D_801B4960->unk44->unk37 = 3;
    D_801B497C->unkB6 = D_801B4980[1];
    D_801B4980 += 2;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A0A8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A148);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A19C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A1F0);

void func_8019A268(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B4980[1] < value) {
        D_801B4980 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B4980[2];
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A2C4);

void func_8019A358(void) {
    D_801B4960->unk44->unk34 = 0x7F80;
    D_801B4980++;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A380);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A450);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A4D0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A590);

void func_8019A624(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A62C);

void func_8019A7E4(void) {
    D_801B4980++;
}

void func_8019A7FC(void) {

    D_801B4980 = (s16 *)((u8 *)D_801B4980 + D_801B4980[1]);
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A81C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A884);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A8E0);

void func_8019A920(void) {
    D_801B4980 += 2;
}

void func_8019A938(void) {
    D_801B4980 += 2;
}

void func_8019A950(void) {
    s32 value = D_801B4980[2];

    ((D_801B4970_Struct *)((u8 *)D_801B4970 + D_801B4980[1]))->unk14 = value;
    D_801B4980 += 3;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A984);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019A9E4);

void func_8019AA44(void) {
    D_801B497C->unk12 = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019AA68(void) {
    D_801B497C->unk12 = D_801B4980[1] + D_801B497C->unk1B;
    D_801B4980 += 2;
}

void func_8019AA94(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B4980[1] < value) {
        D_801B4980 += 3;
    } else {
        // The offset is in bytes.
        value = D_801B4980[2];
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
    }
}

void func_8019AAF0(void) {
}

void func_8019AAF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019AB00);

void func_8019ABA8(void) {
    D_801B4980++;
}

void func_8019ABC0(void) {
    D_801B4978->unk6 = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019ABF0(void) {
    D_801B497C->unk48 = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019AC14(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019AC1C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019AC84);

void func_8019ACE4(void) {
}

void func_8019ACEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019ACF4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019AE34);

void func_8019AF28(void) {
    s16 *p = D_801B4980;
    s32 value = p[1];

    p += 2;
    D_801B4980 = p;
    value <<= 16;
    D_801B4968->unk74 = D_801B4968->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019AF58);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B058);

void func_8019B0FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B104);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B180);

void func_8019B334(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B33C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B5A0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B5E8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B650);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B68C);

void func_8019B854(void) {
    D_801B5848 = 0;
}

void func_8019B860(void) {
    // The script holds a single byte at this position.
    D_801B4968->unkA2 = ((u8 *)D_801B4980)[2];
    D_801B4980 += 2;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B890);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B900);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B960);

void func_8019B9D8(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B4980++;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019B9FC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BABC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BB58);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BBD0);

void func_8019BC30(void) {
    D_801B4980 += 2;
}

void func_8019BC48(void) {
    D_801B4980 += 3;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BC60);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BCEC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BD60);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BE70);

void func_8019BEEC(void) {
}

void func_8019BEF4(void) {
}

void func_8019BEFC(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019BF04);

static void func_8019C014(void) {
    s32 value = D_801B497C->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801B4980[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801B4964->unk4A >> 12) {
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
        D_801B497C->unk4A = value;
        break;
    default:
        value |= mask;
        D_801B497C->unk4A = value;
        break;
    jump:
        value = D_801B4980[2];
        D_801B4980 = (s16 *)((u8 *)D_801B4980 + value);
        return;
    skip:
        D_801B4980 += 3;
        return;
    set_unk3E:
        D_801B4964->unk3E = D_801B497C->unkC8;
        return;
    }
    D_801B4980 += 2;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C130);

void func_8019C1DC(void) {
    D_801B4980 += 2;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C1F4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C248);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C29C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C324);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C390);

void func_8019C3F0(void) {
}

void func_8019C3F8(void) {
    D_801B4980++;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C410);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C484);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C504);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019C958);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CA50);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CAD0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CB70);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CBC0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CCD0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CDE0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CE9C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CF44);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019CFEC);

void func_8019D080(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D088);

void func_8019D100(void) {
}

void func_8019D108(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D110);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D158);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D250);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D34C);

void func_8019D430(void) {
}

void func_8019D438(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D440);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D614);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D830);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D878);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019D9C8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019DAEC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019DBCC);

void func_8019DC80(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019DC88);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019DE40);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019DEBC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019DF64);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E018);

void func_8019E074(void) {
    s32 value = D_801B4980[1];

    D_801B4980++;
    D_801B497C->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E098);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E2A8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E2E8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E398);

void func_8019E3E0(void) {
}

void func_8019E3E8(void) {
    s32 index = D_801B4960->unkF0;

    D_801B497C->unkC[index] = 0;
    D_801B497C->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E414);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E494);

void func_8019E59C(void) {
}

void func_8019E5A4(void) {
    func_801917B8(D_801B4980[1]);
    D_801B497C->unk1E = 1;
    D_801B4980 += 2;
}

void func_8019E5F8(void) {
    func_8019E5A4();
    D_801B497C->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E624);

void func_8019E66C(void) {
    func_8019E5A4();
    D_801B497C->unk1E = D_801B4964->unk4A >> 12;
}

void func_8019E6A4(void) {
    func_8019E5A4();
    D_801B497C->unk1E = 9;
}

void func_8019E6D0(void) {
    func_8019E5A4();
    D_801B497C->unk1C = 5;
}

void func_8019E6FC(void) {
    func_8019E5A4();
    D_801B497C->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E728);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E768);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E7C8);

void func_8019E80C(void) {
    D_801B497C->unkCA |= D_801B497C_STRUCT_UNKCA_FLAG_8000;
    D_801B4980++;
}

void func_8019E834(void) {
    D_801B497C->unkCA &= ~D_801B497C_STRUCT_UNKCA_FLAG_8000;
    D_801B4980++;
}

void func_8019E85C(void) {
    func_801910EC(D_801B4964->unk42);
    D_801B4980++;
}

void func_8019E898(void) {
    func_801910EC(D_801B4964->unk42);
    D_801B4980++;
}

void func_8019E8D4(void) {
    func_8019114C(D_801B4964->unk42);
    D_801B4980++;
}

void func_8019E910(void) {
    D_801B497C->unkCA = D_801B4980[1];
    D_801B4980 += 2;
}

void func_8019E934(void) {
}

void func_8019E93C(void) {
}

void func_8019E944(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E94C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019E9F8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019EAD8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019EB64);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019EC88);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019ED64);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019EDF8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019EE40);

void func_8019EFB8(void) {
}

void func_8019EFC0(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019EFC8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F0B0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F178);

void func_8019F204(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F20C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F278);

static void func_8019F3C4(s32 arg0) {
    func_8019F630(arg0);
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F3E4);

void func_8019F454(void) {
    D_801B4980 += 4;
}

void func_8019F46C(void) {
    D_801B4980 += 3;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F484);

void func_8019F49C(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F4A4);

void func_8019F54C(void) {
    D_801B497C->unk92 = D_801B4980[1];
    D_801B497C->unk9A = D_801B4980[2];
    D_801B4980 += 3;
}

void func_8019F57C(void) {
}

void func_8019F584(void) {
}

void func_8019F58C(void) {
}

void func_8019F594(void) {
}

void func_8019F59C(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F5A4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F630);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F6D0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F754);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F828);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F8E0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019F994);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019FA68);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019FB48);

void func_8019FBD8(void) {
    D_801B4980 += 2;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019FBF0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019FCE8);

void func_8019FDA4(void) {
    s32 value = D_801B4980[1];

    D_801B4980 += 2;
    D_801B497C->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019FDC8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019FF0C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_8019FFE8);

void func_801A00B4(void) {
}

void func_801A00BC(void) {
}

void func_801A00C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A00CC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0154);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0270);

void func_801A05E0(void) {
}

void func_801A05E8(void) {
}

void func_801A05F0(void) {
    D_801B497C->unkBC = NULL;
    D_801B497C->unkCC &= 0x2FFFFFF;
    D_801B497C->unkD8 = func_801916FC(D_801B4980[1]);
    func_80191188(1);
    D_801B4980 += 2;
}

void func_801A066C(void) {
    func_801A05F0();
    D_801B497C->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0698);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A06E0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0778);

void func_801A0800(void) {
    D_801B497C->unkBC = D_801B4980 + 1;
    D_801B4980 += 4;
}

void func_801A0824(void) {
}

void func_801A082C(void) {
}

void func_801A0834(void) {
}

void func_801A083C(void) {
    D_801B497C_Struct *temp;

    D_801B497C->unkB8 = D_801B4980[1];
    func_80191188(2);
    temp = D_801B497C;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B4980 += 2;
}

void func_801A08A4(void) {
    func_801A083C();
    D_801B497C->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A08D0);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0948);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0A10);

void func_801A0ADC(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0AE4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0B24);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0B8C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0BF4);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0C0C);

void func_801A0E38(void) {
    D_801B4978->unk0 = 1;
    func_801A0C0C();
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0E64);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0F74);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A0FD8);

void func_801A104C(void) {
    s32 *unk8 = &D_801B4978->unk8; // a D_801B4978_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B4978->unk0 = 0;
    D_801B4970->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A106C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A1178);

void func_801A1370(void) {
    D_801B4964->unk3E = (D_801B4964->unk4A >> 9) << 7;
    D_801B4980++;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A139C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A1498);

void func_801A14FC(void) {
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A1504);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A155C);

void func_801A15B4(void) {
    D_801B4980 += 2;
}

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A15CC);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A1624);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A1698);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A16E8);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A172C);

INCLUDE_ASM("asm/ovl/effect_204/nonmatchings/effect_204", func_801A191C);
