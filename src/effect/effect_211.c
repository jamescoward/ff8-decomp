/**
 * @file effect_211.c
 * @brief Adel Death
 */
#include "common.h"
#include "effect/effect_211.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801E8528_FLAG_80 0x80

#define D_801E8528_VALUE_FF 0xFF

void func_801B2B98(void);

void func_801B294C(void);

void func_801B0844(void);

void func_801B2F68(void);

s32 func_801B198C(s32 arg0);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801E9364;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A008C);

static void func_801A00DC(void) {
    D_801E8484->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B3E70;
    s32 i;


    for (i = 0; i < D_801B3E70_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801E8528;

search:
    val = list[i];
    if (val == D_801E8528_VALUE_FF) {
        return;
    }
    if ((val & ~D_801E8528_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801E8528_VALUE_FF) {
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
    list = D_801E8528;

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

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801E8484->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801E8484->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801E848C_Struct *p = D_801E848C;
    RECT *rect = D_801E90E8;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801E8484->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801E8484->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2B88);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2E5C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A2FFC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A32C0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A336C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A34D8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A360C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3778);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3844);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3918);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A39C4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3AA8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3B40);

void func_801A3D34(void) {
    D_801E8498_Struct *temp = D_801E8498;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3D5C(void) {
    D_801E8498_Struct *temp = D_801E8498;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3D84);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3DE8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3E64);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A3FAC);

void func_801A407C(void) {
}

void func_801A4084(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A408C);

void func_801A4198(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A41A0);

void func_801A429C(void) {
    D_801E8498_Struct *temp = D_801E8498;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A42C4(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A42CC);

void func_801A44C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A44D0);

void func_801A4630(void) {
}

void func_801A4638(void) {
}

void func_801A4640(void) {
}

void func_801A4648(void) {
}

void func_801A4650(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A4658);

void func_801A4944(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A49C0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A4A48);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A4D7C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A4F34);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A4FFC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5378);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5450);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A54E0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A55C4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5610);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5660);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A56B8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5760);

void func_801A579C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A57A4);

void func_801A582C(void) {
}

void func_801A5834(void) {
    D_801E849C += 4;
}

void func_801A584C(void) {
}

void func_801A5854(void) {
}

void func_801A585C(void) {
}

void func_801A5864(void) {
}

void func_801A586C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5874);

void func_801A5D14(void) {
}

void func_801A5D1C(void) {
}

void func_801A5D24(void) {
}

void func_801A5D2C(void) {
}

void func_801A5D34(void) {
}

void func_801A5D3C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5D44);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A5DA8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A61F8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A6240);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A6BCC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A6C20);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A6C8C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A6F40);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A7274);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A7348);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A73FC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A75BC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A7714);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A7AEC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A7DD8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A8104);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A82F8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A8620);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A8A70);

void func_801A8DFC(void) {
}

void func_801A8E04(void) {
}

void func_801A8E0C(void) {
}

void func_801A8E14(void) {
}

void func_801A8E1C(void) {
}

void func_801A8E24(void) {
}

void func_801A8E2C(void) {
}

void func_801A8E34(void) {
}

void func_801A8E3C(void) {
}

void func_801A8E44(void) {
}

void func_801A8E4C(void) {
}

void func_801A8E54(void) {
}

void func_801A8E5C(void) {
}

void func_801A8E64(void) {
}

void func_801A8E6C(void) {
}

void func_801A8E74(void) {
}

void func_801A8E7C(void) {
}

void func_801A8E84(void) {
}

void func_801A8E8C(void) {
}

void func_801A8E94(void) {
}

void func_801A8E9C(void) {
}

void func_801A8EA4(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A8EAC);

void func_801A8F98(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A8FA0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A8FE4);

void func_801A91EC(void) {
}

void func_801A91F4(void) {
}

void func_801A91FC(void) {
}

void func_801A9204(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A920C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9254);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A929C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9324);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9408);

void func_801A9490(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9498);

void func_801A9D54(void) {
}

void func_801A9D5C(void) {
}

void func_801A9D64(void) {
}

void func_801A9D6C(void) {
}

void func_801A9D74(void) {
}

void func_801A9D7C(void) {
}

void func_801A9D84(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9D8C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801A9F50);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA124);

void func_801AA318(void) {
}

void func_801AA320(void) {
}

void func_801AA328(void) {
}

void func_801AA330(void) {
}

void func_801AA338(void) {
}

void func_801AA340(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA348);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA4E0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA6C0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AA8A4);

void func_801AAAD0(void) {
}

void func_801AAAD8(void) {
}

void func_801AAAE0(void) {
}

void func_801AAAE8(void) {
}

void func_801AAAF0(void) {
}

void func_801AAAF8(void) {
}

void func_801AAB00(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AAB08);

void func_801AABC8(void) {
}

void func_801AABD0(void) {
}

void func_801AABD8(void) {
}

void func_801AABE0(void) {
}

void func_801AABE8(void) {
}

void func_801AABF0(void) {
}

void func_801AABF8(void) {
}

void func_801AAC00(void) {
}

void func_801AAC08(void) {
}

void func_801AAC10(void) {
}

void func_801AAC18(void) {
}

void func_801AAC20(void) {
}

void func_801AAC28(void) {
}

void func_801AAC30(void) {
}

void func_801AAC38(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AAC40);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AAC7C);

void func_801AAD24(void) {
}

void func_801AAD2C(void) {
}

void func_801AAD34(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AAD3C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AADF8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AAEAC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AAF64);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AB140);

void func_801AB4A4(void) {
}

void func_801AB4AC(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AB4B4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AB560);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AB718);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ABBC4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ABC14);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ABCD8);

void func_801ABE8C(void) {
    D_801E847C_Struct_Unk44 *unk44;

    unk44 = D_801E847C->unk44;
    unk44->unk0 = 0;
    D_801E849C = NULL;
    D_801E8480->unk3E = D_801E847C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801ABEC4(void) {
    D_801E8480->unk3E = (D_801E8480->unk4A >> 8) << 7;
    D_801E849C++;
}

void func_801ABEF0(void) {

    D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[1]);
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ABF10);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ABF74);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC038);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC170);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC1EC);

void func_801AC294(void) {
    D_801E847C->unk44->unk37 = 2;
    D_801E849C++;
}

void func_801AC2C4(void) {
    D_801E847C->unk44->unk37 = 3;
    D_801E8498->unkB6 = D_801E849C[1];
    D_801E849C += 2;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC2FC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC39C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC3F0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC444);

void func_801AC4BC(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E849C[1] < value) {
        D_801E849C += 3;
    } else {
        // The offset is in bytes.
        value = D_801E849C[2];
        D_801E849C = (s16 *)((u8 *)D_801E849C + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC518);

void func_801AC5AC(void) {
    D_801E847C->unk44->unk34 = 0x7F80;
    D_801E849C++;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC5D4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC6A4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC724);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC7E4);

void func_801AC878(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AC880);

void func_801ACA38(void) {
    D_801E849C++;
}

void func_801ACA50(void) {

    D_801E849C = (s16 *)((u8 *)D_801E849C + D_801E849C[1]);
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACA70);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACAD8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACB34);

void func_801ACB74(void) {
    D_801E849C += 2;
}

void func_801ACB8C(void) {
    D_801E849C += 2;
}

void func_801ACBA4(void) {
    s32 value = D_801E849C[2];

    ((D_801E848C_Struct *)((u8 *)D_801E848C + D_801E849C[1]))->unk14 = value;
    D_801E849C += 3;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACBD8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACC38);

void func_801ACC98(void) {
    D_801E8498->unk12 = D_801E849C[1];
    D_801E849C += 2;
}

void func_801ACCBC(void) {
    D_801E8498->unk12 = D_801E849C[1] + D_801E8498->unk1B;
    D_801E849C += 2;
}

void func_801ACCE8(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801E849C[1] < value) {
        D_801E849C += 3;
    } else {
        // The offset is in bytes.
        value = D_801E849C[2];
        D_801E849C = (s16 *)((u8 *)D_801E849C + value);
    }
}

void func_801ACD44(void) {
}

void func_801ACD4C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACD54);

void func_801ACDFC(void) {
    D_801E849C++;
}

void func_801ACE14(void) {
    D_801E8494->unk6 = D_801E849C[1];
    D_801E849C += 2;
}

void func_801ACE44(void) {
    D_801E8498->unk48 = D_801E849C[1];
    D_801E849C += 2;
}

void func_801ACE68(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACE70);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACED8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACF38);

void func_801ACF8C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ACF94);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD0D4);

void func_801AD1C8(void) {
    s16 *p = D_801E849C;
    s32 value = p[1];

    p += 2;
    D_801E849C = p;
    value <<= 16;
    D_801E8484->unk74 = D_801E8484->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD1F8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD2F8);

void func_801AD39C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD3A4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD420);

void func_801AD5D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD5DC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD840);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD888);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD8F0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AD92C);

void func_801ADAF4(void) {
    D_801E9364 = 0;
}

void func_801ADB00(void) {
    // The script holds a single byte at this position.
    D_801E8484->unkA2 = ((u8 *)D_801E849C)[2];
    D_801E849C += 2;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADB30);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADBA0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADC00);

void func_801ADC78(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801E849C++;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADC9C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADD5C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADDF8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADE70);

void func_801ADED0(void) {
    D_801E849C += 2;
}

void func_801ADEE8(void) {
    D_801E849C += 3;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADF00);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801ADF8C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE000);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE110);

void func_801AE18C(void) {
}

void func_801AE194(void) {
}

void func_801AE19C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE1A4);

static void func_801AE2B4(void) {
    s32 value = D_801E8498->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801E849C[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801E8480->unk4A >> 12) {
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
        D_801E8498->unk4A = value;
        break;
    default:
        value |= mask;
        D_801E8498->unk4A = value;
        break;
    jump:
        value = D_801E849C[2];
        D_801E849C = (s16 *)((u8 *)D_801E849C + value);
        return;
    skip:
        D_801E849C += 3;
        return;
    set_unk3E:
        D_801E8480->unk3E = D_801E8498->unkC8;
        return;
    }
    D_801E849C += 2;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE3D0);

void func_801AE47C(void) {
    D_801E849C += 2;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE494);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE4E8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE53C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE5C4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE630);

void func_801AE690(void) {
}

void func_801AE698(void) {
    D_801E849C++;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE6B0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE724);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AE7A4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AEBF8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AECF0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AED70);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AEE10);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AEE60);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AEF70);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF080);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF13C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF1E4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF28C);

void func_801AF320(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF328);

void func_801AF3A0(void) {
}

void func_801AF3A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF3B0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF3F8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF4F0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF5EC);

void func_801AF6D0(void) {
}

void func_801AF6D8(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF6E0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AF8B4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AFAD0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AFB18);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AFC68);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AFD8C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AFE6C);

void func_801AFF20(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801AFF28);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B00E0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B015C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0204);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B02B8);

void func_801B0314(void) {
    s32 value = D_801E849C[1];

    D_801E849C++;
    D_801E8498->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0338);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0548);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0588);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0638);

void func_801B0680(void) {
}

void func_801B0688(void) {
    s32 index = D_801E847C->unkF0;

    D_801E8498->unkC[index] = 0;
    D_801E8498->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B06B4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0734);

void func_801B083C(void) {
}

void func_801B0844(void) {
    func_801A17B8(D_801E849C[1]);
    D_801E8498->unk1E = 1;
    D_801E849C += 2;
}

void func_801B0898(void) {
    func_801B0844();
    D_801E8498->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B08C4);

void func_801B090C(void) {
    func_801B0844();
    D_801E8498->unk1E = D_801E8480->unk4A >> 12;
}

void func_801B0944(void) {
    func_801B0844();
    D_801E8498->unk1E = 9;
}

void func_801B0970(void) {
    func_801B0844();
    D_801E8498->unk1C = 5;
}

void func_801B099C(void) {
    func_801B0844();
    D_801E8498->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B09C8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0A08);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0A68);

void func_801B0AAC(void) {
    D_801E8498->unkCA |= D_801E8498_STRUCT_UNKCA_FLAG_8000;
    D_801E849C++;
}

void func_801B0AD4(void) {
    D_801E8498->unkCA &= ~D_801E8498_STRUCT_UNKCA_FLAG_8000;
    D_801E849C++;
}

void func_801B0AFC(void) {
    func_801A10EC(D_801E8480->unk42);
    D_801E849C++;
}

void func_801B0B38(void) {
    func_801A10EC(D_801E8480->unk42);
    D_801E849C++;
}

void func_801B0B74(void) {
    func_801A114C(D_801E8480->unk42);
    D_801E849C++;
}

void func_801B0BB0(void) {
    D_801E8498->unkCA = D_801E849C[1];
    D_801E849C += 2;
}

void func_801B0BD4(void) {
}

void func_801B0BDC(void) {
}

void func_801B0BE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0BEC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0C98);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0D78);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0E04);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B0F28);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1004);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1098);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B10E0);

void func_801B1258(void) {
}

void func_801B1260(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1268);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1350);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1418);

void func_801B14A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B14AC);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1518);

static void func_801B1664(s32 arg0) {
    func_801B198C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1684);

void func_801B16F4(void) {
    D_801E849C += 4;
}

void func_801B170C(void) {
    D_801E849C += 3;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1724);

void func_801B173C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1744);

void func_801B17EC(void) {
    D_801E8498->unk92 = D_801E849C[1];
    D_801E8498->unk9A = D_801E849C[2];
    D_801E849C += 3;
}

void func_801B181C(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1824);

void func_801B18E8(void) {
}

void func_801B18F0(void) {
}

void func_801B18F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1900);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B198C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1A2C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1AB0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1B84);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1C3C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1CF0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1DC4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1EA4);

void func_801B1F34(void) {
    D_801E849C += 2;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B1F4C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2044);

void func_801B2100(void) {
    s32 value = D_801E849C[1];

    D_801E849C += 2;
    D_801E8498->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2124);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2268);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2344);

void func_801B2410(void) {
}

void func_801B2418(void) {
}

void func_801B2420(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2428);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B24B0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B25CC);

void func_801B293C(void) {
}

void func_801B2944(void) {
}

void func_801B294C(void) {
    D_801E8498->unkBC = NULL;
    D_801E8498->unkCC &= 0x2FFFFFF;
    D_801E8498->unkD8 = func_801A16FC(D_801E849C[1]);
    func_801A1188(1);
    D_801E849C += 2;
}

void func_801B29C8(void) {
    func_801B294C();
    D_801E8498->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B29F4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2A3C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2AD4);

void func_801B2B5C(void) {
    D_801E8498->unkBC = D_801E849C + 1;
    D_801E849C += 4;
}

void func_801B2B80(void) {
}

void func_801B2B88(void) {
}

void func_801B2B90(void) {
}

void func_801B2B98(void) {
    D_801E8498_Struct *temp;

    D_801E8498->unkB8 = D_801E849C[1];
    func_801A1188(2);
    temp = D_801E8498;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801E849C += 2;
}

void func_801B2C00(void) {
    func_801B2B98();
    D_801E8498->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2C2C);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2CA4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2D6C);

void func_801B2E38(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2E40);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2E80);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2EE8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2F50);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B2F68);

void func_801B3194(void) {
    D_801E8494->unk0 = 1;
    func_801B2F68();
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B31C0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B32D0);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B3334);

void func_801B33A8(void) {
    s32 *unk8 = &D_801E8494->unk8; // a D_801E8494_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801E8494->unk0 = 0;
    D_801E848C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B33C8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B34D4);

void func_801B36CC(void) {
    D_801E8480->unk3E = (D_801E8480->unk4A >> 9) << 7;
    D_801E849C++;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B36F8);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B37F4);

void func_801B3858(void) {
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B3860);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B38B8);

void func_801B3910(void) {
    D_801E849C += 2;
}

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B3928);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B3980);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B39F4);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B3A44);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B3A88);

INCLUDE_ASM("asm/ovl/effect_211/nonmatchings/effect_211", func_801B3C78);
