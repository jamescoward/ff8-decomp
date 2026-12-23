/**
 * @file effect_006.c
 * @brief Leviathan Summon (Tsunami)
 */
#include "common.h"
#include "effect/effect_006.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801916FC(s16 arg0);

void func_80191188(u8 arg0);

void func_80191B00(s16 arg0);

#define D_801A7630_FLAG_80 0x80

#define D_801A7630_VALUE_FF 0xFF

void func_801A1BC4(void);

void func_801A15F4(void);

void func_8019F458(void);

void func_801A2238(void);

s32 func_80191674(s32 arg0);

void func_8019114C(s32 arg0);

CdReadStatus func_80190214(void);

extern u8 D_801A846C;

void func_801910EC(s32 arg0);

s32 func_801A0634(s32 arg0);

void func_80191C80(u16 *arg0, s32 arg1, s32 arg2);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190000);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019008C);

static void func_801900DC(void) {
    D_801A758C->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190120);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190184);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190214);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190234);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190500);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190600);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190608);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190850);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190868);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801908D8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019098C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801909DC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190A20);

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190A74);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190AD8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190B44);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190BAC);

s32 func_80190E50(void) {
    return func_80190214();
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190E70);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190EF4);

static void func_80190F3C(void) {
    s32 *ptr = D_801A31D4;
    s32 i;


    for (i = 0; i < D_801A31D4_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_80190F60(void) {
}

void func_80190F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190F70);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80190FB4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191030);

void func_801910EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801A7630;

search:
    val = list[i];
    if (val == D_801A7630_VALUE_FF) {
        return;
    }
    if ((val & ~D_801A7630_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801A7630_VALUE_FF) {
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
    list = D_801A7630;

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

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191188);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801911DC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191324);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801913B4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191440);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801915C0);

static s32 func_80191604(s32 arg0) {
    s32 ret;

    ret = D_801A758C->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801A758C->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191638);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191674);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801916CC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801916FC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191748);

void func_80191A98(void) {
}

void func_80191AA0(void) {
}

void func_80191AA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191AB0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191B00);

RECT *func_80191C0C(void) {
    D_801A7594_Struct *p = D_801A7594;
    RECT *rect = D_801A81F0;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191C38);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191C80);

static void func_80191D0C(u16 *arg0, s32 arg1) {
    func_80191C80(arg0, arg1, 0x100);
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191D2C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191DF0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191E5C);

static s32 func_80191ED4(s32 arg0) {
    return ((D_801A758C->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801A758C->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191F0C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80191FAC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019210C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019222C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192388);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019240C);

void func_801924D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801924DC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192540);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192630);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801927C4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192970);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192A30);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192B60);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192BDC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192C58);

void func_80192CDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192CE4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192D90);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80192EFC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80193030);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019319C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80193268);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019333C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801933E8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801934CC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80193564);

void func_80193758(void) {
    D_801A75A0_Struct *temp = D_801A75A0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80193780(void) {
    D_801A75A0_Struct *temp = D_801A75A0;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801937A8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019380C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80193888);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801939D0);

void func_80193AA0(void) {
}

void func_80193AA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80193AB0);

void func_80193BBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80193BC4);

void func_80193CC0(void) {
    D_801A75A0_Struct *temp = D_801A75A0;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80193CE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80193CF0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80193EEC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019414C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801942AC);

void func_80195054(void) {
}

void func_8019505C(void) {
}

void func_80195064(void) {
}

void func_8019506C(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195074);

void func_80195360(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801953DC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195464);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195798);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195950);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195A18);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195D94);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195E6C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195EFC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80195FE0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019602C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019607C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801960D4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019617C);

void func_801961B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801961C0);

void func_80196248(void) {
}

void func_80196250(void) {
    D_801A75A4 += 4;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80196268);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80196474);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801966E4);

void func_8019687C(void) {
}

void func_80196884(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019688C);

void func_80196D2C(void) {
}

void func_80196D34(void) {
}

void func_80196D3C(void) {
}

void func_80196D44(void) {
}

void func_80196D4C(void) {
}

void func_80196D54(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80196D5C);

void func_80196DC0(void) {
}

void func_80196DC8(void) {
}

void func_80196DD0(void) {
}

void func_80196DD8(void) {
}

void func_80196DE0(void) {
}

void func_80196DE8(void) {
}

void func_80196DF0(void) {
}

void func_80196DF8(void) {
}

void func_80196E00(void) {
}

void func_80196E08(void) {
}

void func_80196E10(void) {
}

void func_80196E18(void) {
}

void func_80196E20(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80196E28);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197014);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197350);

void func_80197938(void) {
}

void func_80197940(void) {
}

void func_80197948(void) {
}

void func_80197950(void) {
}

void func_80197958(void) {
}

void func_80197960(void) {
}

void func_80197968(void) {
}

void func_80197970(void) {
}

void func_80197978(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197980);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801979C4);

void func_80197BCC(void) {
}

void func_80197BD4(void) {
}

void func_80197BDC(void) {
}

void func_80197BE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197BEC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197C34);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197C7C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197D04);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197DE8);

void func_80197E70(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80197E78);

void func_80198734(void) {
}

void func_8019873C(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80198744);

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

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801989CC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80198BA0);

void func_80198D94(void) {
}

void func_80198D9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80198DA4);

void func_80198FE0(void) {
}

void func_80198FE8(void) {
}

void func_80198FF0(void) {
}

void func_80198FF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199000);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801991E0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801993C4);

void func_801995F0(void) {
}

void func_801995F8(void) {
}

void func_80199600(void) {
}

void func_80199608(void) {
}

void func_80199610(void) {
}

void func_80199618(void) {
}

void func_80199620(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199628);

void func_801996E8(void) {
}

void func_801996F0(void) {
}

void func_801996F8(void) {
}

void func_80199700(void) {
}

void func_80199708(void) {
}

void func_80199710(void) {
}

void func_80199718(void) {
}

void func_80199720(void) {
}

void func_80199728(void) {
}

void func_80199730(void) {
}

void func_80199738(void) {
}

void func_80199740(void) {
}

void func_80199748(void) {
}

void func_80199750(void) {
}

void func_80199758(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199760);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019979C);

void func_80199844(void) {
}

void func_8019984C(void) {
}

void func_80199854(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019985C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199918);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801999CC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199A84);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199C60);

void func_80199FC4(void) {
}

void func_80199FCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_80199FD4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019A080);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019A238);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019A6E4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019A734);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019A7F8);

void func_8019A9AC(void) {
    D_801A7584_Struct_Unk44 *unk44;

    unk44 = D_801A7584->unk44;
    unk44->unk0 = 0;
    D_801A75A4 = NULL;
    D_801A7588->unk3E = D_801A7584->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_8019A9E4(void) {
    D_801A7588->unk3E = (D_801A7588->unk4A >> 8) << 7;
    D_801A75A4++;
}

void func_8019AA10(void) {

    D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[1]);
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AA30);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AA94);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AB58);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AC90);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AD0C);

void func_8019ADB4(void) {
    D_801A7584->unk44->unk37 = 2;
    D_801A75A4++;
}

void func_8019ADE4(void) {
    D_801A7584->unk44->unk37 = 3;
    D_801A75A0->unkB6 = D_801A75A4[1];
    D_801A75A4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AE1C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AEBC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AF10);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019AF64);

void func_8019AFDC(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801A75A4[1] < value) {
        D_801A75A4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801A75A4[2];
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B038);

void func_8019B0CC(void) {
    D_801A7584->unk44->unk34 = 0x7F80;
    D_801A75A4++;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B0F4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B1C4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B244);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B304);

void func_8019B398(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B3A0);

void func_8019B698(void) {
    D_801A75A4++;
}

void func_8019B6B0(void) {

    D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + D_801A75A4[1]);
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B6D0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B738);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B794);

void func_8019B7D4(void) {
    D_801A75A4 += 2;
}

void func_8019B7EC(void) {
    D_801A75A4 += 2;
}

void func_8019B804(void) {
    s32 value = D_801A75A4[2];

    ((D_801A7594_Struct *)((u8 *)D_801A7594 + D_801A75A4[1]))->unk14 = value;
    D_801A75A4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B838);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B898);

void func_8019B8F8(void) {
    D_801A75A0->unk12 = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019B91C(void) {
    D_801A75A0->unk12 = D_801A75A4[1] + D_801A75A0->unk1B;
    D_801A75A4 += 2;
}

void func_8019B948(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801A75A4[1] < value) {
        D_801A75A4 += 3;
    } else {
        // The offset is in bytes.
        value = D_801A75A4[2];
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
    }
}

void func_8019B9A4(void) {
}

void func_8019B9AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019B9B4);

void func_8019BA5C(void) {
    D_801A75A4++;
}

void func_8019BA74(void) {
    D_801A759C->unk6 = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019BAA4(void) {
    D_801A75A0->unk48 = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019BAC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019BAD0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019BB38);

void func_8019BB98(void) {
}

void func_8019BBA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019BBA8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019BCE8);

void func_8019BDDC(void) {
    s16 *p = D_801A75A4;
    s32 value = p[1];

    p += 2;
    D_801A75A4 = p;
    value <<= 16;
    D_801A758C->unk74 = D_801A758C->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019BE0C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019BF0C);

void func_8019BFB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019BFB8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C034);

void func_8019C1E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C1F0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C454);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C49C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C504);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C540);

void func_8019C708(void) {
    D_801A846C = 0;
}

void func_8019C714(void) {
    // The script holds a single byte at this position.
    D_801A758C->unkA2 = ((u8 *)D_801A75A4)[2];
    D_801A75A4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C744);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C7B4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C814);

void func_8019C88C(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801A75A4++;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C8B0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019C970);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CA0C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CA84);

void func_8019CAE4(void) {
    D_801A75A4 += 2;
}

void func_8019CAFC(void) {
    D_801A75A4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CB14);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CBA0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CC14);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CD24);

void func_8019CDA0(void) {
}

void func_8019CDA8(void) {
}

void func_8019CDB0(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CDB8);

static void func_8019CEC8(void) {
    s32 value = D_801A75A0->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801A75A4[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801A7588->unk4A >> 12) {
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
        D_801A75A0->unk4A = value;
        break;
    default:
        value |= mask;
        D_801A75A0->unk4A = value;
        break;
    jump:
        value = D_801A75A4[2];
        D_801A75A4 = (s16 *)((u8 *)D_801A75A4 + value);
        return;
    skip:
        D_801A75A4 += 3;
        return;
    set_unk3E:
        D_801A7588->unk3E = D_801A75A0->unkC8;
        return;
    }
    D_801A75A4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019CFE4);

void func_8019D090(void) {
    D_801A75A4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D0A8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D0FC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D150);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D1D8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D244);

void func_8019D2A4(void) {
}

void func_8019D2AC(void) {
    D_801A75A4++;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D2C4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D338);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D3B8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D80C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D904);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019D984);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DA24);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DA74);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DB84);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DC94);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DD50);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DDF8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DEA0);

void func_8019DF34(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DF3C);

void func_8019DFB4(void) {
}

void func_8019DFBC(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019DFC4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E00C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E104);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E200);

void func_8019E2E4(void) {
}

void func_8019E2EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E2F4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E4C8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E6E4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E72C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E87C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019E9A0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019EA80);

void func_8019EB34(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019EB3C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019ECF4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019ED70);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019EE18);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019EECC);

void func_8019EF28(void) {
    s32 value = D_801A75A4[1];

    D_801A75A4++;
    D_801A75A0->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019EF4C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F15C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F19C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F24C);

void func_8019F294(void) {
}

void func_8019F29C(void) {
    s32 index = D_801A7584->unkF0;

    D_801A75A0->unkC[index] = 0;
    D_801A75A0->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F2C8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F348);

void func_8019F450(void) {
}

void func_8019F458(void) {
    func_80191B00(D_801A75A4[1]);
    D_801A75A0->unk1E = 1;
    D_801A75A4 += 2;
}

void func_8019F4AC(void) {
    func_8019F458();
    D_801A75A0->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F4D8);

void func_8019F520(void) {
    func_8019F458();
    D_801A75A0->unk1E = D_801A7588->unk4A >> 12;
}

void func_8019F558(void) {
    func_8019F458();
    D_801A75A0->unk1E = 9;
}

void func_8019F584(void) {
    func_8019F458();
    D_801A75A0->unk1C = 5;
}

void func_8019F5B0(void) {
    func_8019F458();
    D_801A75A0->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F5DC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F61C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F67C);

void func_8019F6C0(void) {
    D_801A75A0->unkCA |= D_801A75A0_STRUCT_UNKCA_FLAG_8000;
    D_801A75A4++;
}

void func_8019F6E8(void) {
    D_801A75A0->unkCA &= ~D_801A75A0_STRUCT_UNKCA_FLAG_8000;
    D_801A75A4++;
}

void func_8019F710(void) {
    func_801910EC(D_801A7588->unk42);
    D_801A75A4++;
}

void func_8019F74C(void) {
    func_801910EC(D_801A7588->unk42);
    D_801A75A4++;
}

void func_8019F788(void) {
    func_8019114C(D_801A7588->unk42);
    D_801A75A4++;
}

void func_8019F7C4(void) {
    D_801A75A0->unkCA = D_801A75A4[1];
    D_801A75A4 += 2;
}

void func_8019F7E8(void) {
}

void func_8019F7F0(void) {
}

void func_8019F7F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F800);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F8AC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019F98C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019FA18);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019FB3C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019FC18);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019FCAC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019FCF4);

void func_8019FE6C(void) {
}

void func_8019FE74(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019FE7C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_8019FF64);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A002C);

void func_801A00B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A00C0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A012C);

static void func_801A0278(s32 arg0) {
    func_801A0634(arg0);
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0298);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0308);

void func_801A0470(void) {
    D_801A75A4 += 3;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0488);

void func_801A04A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A04A8);

void func_801A0550(void) {
    D_801A75A0->unk92 = D_801A75A4[1];
    D_801A75A0->unk9A = D_801A75A4[2];
    D_801A75A4 += 3;
}

void func_801A0580(void) {
}

void func_801A0588(void) {
}

void func_801A0590(void) {
}

void func_801A0598(void) {
}

void func_801A05A0(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A05A8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0634);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A06D4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0758);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A082C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A08E4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0998);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0A6C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0B4C);

void func_801A0BDC(void) {
    D_801A75A4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0BF4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0CEC);

void func_801A0DA8(void) {
    s32 value = D_801A75A4[1];

    D_801A75A4 += 2;
    D_801A75A0->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0DCC);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0F10);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A0FEC);

void func_801A10B8(void) {
}

void func_801A10C0(void) {
}

void func_801A10C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A10D0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A1158);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A1274);

void func_801A15E4(void) {
}

void func_801A15EC(void) {
}

void func_801A15F4(void) {
    D_801A75A0->unkBC = NULL;
    D_801A75A0->unkCC &= 0x2FFFFFF;
    D_801A75A0->unkD8 = func_801916FC(D_801A75A4[1]);
    func_80191188(1);
    D_801A75A4 += 2;
}

void func_801A1670(void) {
    func_801A15F4();
    D_801A75A0->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A169C);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A16E4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A177C);

void func_801A1804(void) {
    D_801A75A0->unkBC = D_801A75A4 + 1;
    D_801A75A4 += 4;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A1828);

void func_801A1BB4(void) {
}

void func_801A1BBC(void) {
}

void func_801A1BC4(void) {
    D_801A75A0_Struct *temp;

    D_801A75A0->unkB8 = D_801A75A4[1];
    func_80191188(2);
    temp = D_801A75A0;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801A75A4 += 2;
}

void func_801A1C2C(void) {
    func_801A1BC4();
    D_801A75A0->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A1C58);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A1CD0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A1D98);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A1E64);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2110);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2150);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A21B8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2220);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2238);

void func_801A2464(void) {
    D_801A759C->unk0 = 1;
    func_801A2238();
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2490);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A25A0);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2604);

void func_801A2678(void) {
    s32 *unk8 = &D_801A759C->unk8; // a D_801A759C_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801A759C->unk0 = 0;
    D_801A7594->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2698);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A27A4);

void func_801A299C(void) {
    D_801A7588->unk3E = (D_801A7588->unk4A >> 9) << 7;
    D_801A75A4++;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A29C8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2AC4);

void func_801A2B28(void) {
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2B30);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2B88);

void func_801A2BE0(void) {
    D_801A75A4 += 2;
}

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2BF8);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2C50);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2CC4);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2D14);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2D58);

INCLUDE_ASM("asm/ovl/effect_006/nonmatchings/effect_006", func_801A2F48);
