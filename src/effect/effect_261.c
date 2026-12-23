/**
 * @file effect_261.c
 * @brief Desperado
 */
#include "common.h"
#include "effect/effect_261.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A16FC(s16 arg0);

void func_801A1188(u8 arg0);

void func_801A17B8(s16 arg0);

#define D_801F89D4_FLAG_80 0x80

#define D_801F89D4_VALUE_FF 0xFF

void func_801B0278(void);

void func_801AFEA8(void);

void func_801AFB74(void);

s32 func_801AE97C(s32 arg0);

void func_801AD8F0(void);

s32 func_801A1674(s32 arg0);

void func_801A114C(s32 arg0);

void func_801A1938(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_801A0214(void);

extern u8 D_801F9810;

void func_801A10EC(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A008C);

static void func_801A00DC(void) {
    D_801F8930->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0A20);

void func_801A0A64(void) {
}

void func_801A0A6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0A74);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0AD8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0B44);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0BAC);

s32 func_801A0E50(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0E70);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0EF4);

static void func_801A0F3C(void) {
    s32 *ptr = D_801B11E0;
    s32 i;


    for (i = 0; i < D_801B11E0_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0F60(void) {
}

void func_801A0F68(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0F70);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A0FB4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1030);

void func_801A10EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801F89D4;

search:
    val = list[i];
    if (val == D_801F89D4_VALUE_FF) {
        return;
    }
    if ((val & ~D_801F89D4_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801F89D4_VALUE_FF) {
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
    list = D_801F89D4;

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

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1188);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A11DC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1324);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A13B4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1440);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A15C0);

static s32 func_801A1604(s32 arg0) {
    s32 ret;

    ret = D_801F8930->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801F8930->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1638);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1674);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A16CC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A16FC);

void func_801A1748(void) {
}

void func_801A1750(void) {
}

void func_801A1758(void) {
}

void func_801A1760(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1768);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A17B8);

RECT *func_801A18C4(void) {
    D_801F8938_Struct *p = D_801F8938;
    RECT *rect = D_801F9594;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A18F0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1938);

void func_801A19C4(s32 arg0, s32 arg1) {
    func_801A1938(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A19E4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1AA8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1B14);

static s32 func_801A1B8C(s32 arg0) {
    return ((D_801F8930->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801F8930->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1BC4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1C64);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1DC4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A1EE4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2040);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A20C4);

void func_801A218C(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2194);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A21F8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A22E8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A247C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2628);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A26E8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2818);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2894);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2910);

void func_801A2994(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A299C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2A48);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2BB4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2CE8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2E54);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2F20);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A2FF4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A30A0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A3184);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A321C);

void func_801A3410(void) {
    D_801F8944_Struct *temp = D_801F8944;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3438(void) {
    D_801F8944_Struct *temp = D_801F8944;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A3460);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A34C4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A3540);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A3688);

void func_801A3758(void) {
}

void func_801A3760(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A3768);

void func_801A3874(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A387C);

void func_801A3978(void) {
    D_801F8944_Struct *temp = D_801F8944;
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

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A39E8);

void func_801A3CD4(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A3D50);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A3DD8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A410C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A42C4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A438C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A4708);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A47E0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A4870);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A4954);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A49A0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A49F0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A4A48);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A4AF0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A4B2C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A4BB8);

void func_801A4C40(void) {
}

void func_801A4C48(void) {
    D_801F8948 += 4;
}

void func_801A4C60(void) {
}

void func_801A4C68(void) {
}

void func_801A4C70(void) {
}

void func_801A4C78(void) {
}

void func_801A4C80(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A4C88);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A5128);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A5410);

void func_801A57B0(void) {
}

void func_801A57B8(void) {
}

void func_801A57C0(void) {
}

void func_801A57C8(void) {
}

void func_801A57D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A57D8);

void func_801A583C(void) {
}

void func_801A5844(void) {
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

void func_801A5874(void) {
}

void func_801A587C(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A5884);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A596C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A5A24);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A5AD8);

void func_801A61DC(void) {
}

void func_801A61E4(void) {
}

void func_801A61EC(void) {
}

void func_801A61F4(void) {
}

void func_801A61FC(void) {
}

void func_801A6204(void) {
}

void func_801A620C(void) {
}

void func_801A6214(void) {
}

void func_801A621C(void) {
}

void func_801A6224(void) {
}

void func_801A622C(void) {
}

void func_801A6234(void) {
}

void func_801A623C(void) {
}

void func_801A6244(void) {
}

void func_801A624C(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A6254);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A6298);

void func_801A64A0(void) {
}

void func_801A64A8(void) {
}

void func_801A64B0(void) {
}

void func_801A64B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A64C0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A6508);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A6550);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A65D8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A66BC);

void func_801A6744(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A674C);

void func_801A7008(void) {
}

void func_801A7010(void) {
}

void func_801A7018(void) {
}

void func_801A7020(void) {
}

void func_801A7028(void) {
}

void func_801A7030(void) {
}

void func_801A7038(void) {
}

void func_801A7040(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A7048);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A721C);

void func_801A7410(void) {
}

void func_801A7418(void) {
}

void func_801A7420(void) {
}

void func_801A7428(void) {
}

void func_801A7430(void) {
}

void func_801A7438(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A7440);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A75D8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A77B8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A799C);

void func_801A7BC8(void) {
}

void func_801A7BD0(void) {
}

void func_801A7BD8(void) {
}

void func_801A7BE0(void) {
}

void func_801A7BE8(void) {
}

void func_801A7BF0(void) {
}

void func_801A7BF8(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A7C00);

void func_801A7CC0(void) {
}

void func_801A7CC8(void) {
}

void func_801A7CD0(void) {
}

void func_801A7CD8(void) {
}

void func_801A7CE0(void) {
}

void func_801A7CE8(void) {
}

void func_801A7CF0(void) {
}

void func_801A7CF8(void) {
}

void func_801A7D00(void) {
}

void func_801A7D08(void) {
}

void func_801A7D10(void) {
}

void func_801A7D18(void) {
}

void func_801A7D20(void) {
}

void func_801A7D28(void) {
}

void func_801A7D30(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A7D38);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A7D74);

void func_801A7E1C(void) {
}

void func_801A7E24(void) {
}

void func_801A7E2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A7E34);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A7EF0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A7FA4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A805C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A8238);

void func_801A859C(void) {
}

void func_801A85A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A85AC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A8658);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A8810);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A8CBC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A8D0C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A8DD0);

void func_801A8F84(void) {
    D_801F8928_Struct_Unk44 *unk44;

    unk44 = D_801F8928->unk44;
    unk44->unk0 = 0;
    D_801F8948 = NULL;
    D_801F892C->unk3E = D_801F8928->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A8FBC(void) {
    D_801F892C->unk3E = (D_801F892C->unk4A >> 8) << 7;
    D_801F8948++;
}

void func_801A8FE8(void) {

    D_801F8948 = (s16 *)((u8 *)D_801F8948 + D_801F8948[1]);
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9008);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A906C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9130);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9268);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A92E4);

void func_801A938C(void) {
    D_801F8928->unk44->unk37 = 2;
    D_801F8948++;
}

void func_801A93BC(void) {
    D_801F8928->unk44->unk37 = 3;
    D_801F8944->unkB6 = D_801F8948[1];
    D_801F8948 += 2;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A93F4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9494);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A94E8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A953C);

void func_801A95B4(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801F8948[1] < value) {
        D_801F8948 += 3;
    } else {
        // The offset is in bytes.
        value = D_801F8948[2];
        D_801F8948 = (s16 *)((u8 *)D_801F8948 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9610);

void func_801A96A4(void) {
    D_801F8928->unk44->unk34 = 0x7F80;
    D_801F8948++;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A96CC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A979C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A981C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A98DC);

void func_801A9970(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9978);

void func_801A9B30(void) {
    D_801F8948++;
}

void func_801A9B48(void) {

    D_801F8948 = (s16 *)((u8 *)D_801F8948 + D_801F8948[1]);
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9B68);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9BD0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9C2C);

void func_801A9C6C(void) {
    D_801F8948 += 2;
}

void func_801A9C84(void) {
    D_801F8948 += 2;
}

void func_801A9C9C(void) {
    s32 value = D_801F8948[2];

    ((D_801F8938_Struct *)((u8 *)D_801F8938 + D_801F8948[1]))->unk14 = value;
    D_801F8948 += 3;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9CD0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9D30);

void func_801A9D90(void) {
    D_801F8944->unk12 = D_801F8948[1];
    D_801F8948 += 2;
}

void func_801A9DB4(void) {
    D_801F8944->unk12 = D_801F8948[1] + D_801F8944->unk1B;
    D_801F8948 += 2;
}

void func_801A9DE0(void) {
    s32 value;

    value = func_801A1674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801F8948[1] < value) {
        D_801F8948 += 3;
    } else {
        // The offset is in bytes.
        value = D_801F8948[2];
        D_801F8948 = (s16 *)((u8 *)D_801F8948 + value);
    }
}

void func_801A9E3C(void) {
}

void func_801A9E44(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9E4C);

void func_801A9EF4(void) {
    D_801F8948++;
}

void func_801A9F0C(void) {
    D_801F8940->unk6 = D_801F8948[1];
    D_801F8948 += 2;
}

void func_801A9F3C(void) {
    D_801F8944->unk48 = D_801F8948[1];
    D_801F8948 += 2;
}

void func_801A9F60(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9F68);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801A9FD0);

void func_801AA030(void) {
}

void func_801AA038(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA040);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA180);

void func_801AA274(void) {
    s16 *p = D_801F8948;
    s32 value = p[1];

    p += 2;
    D_801F8948 = p;
    value <<= 16;
    D_801F8930->unk74 = D_801F8930->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA2A4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA3A4);

void func_801AA448(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA450);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA4CC);

void func_801AA680(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA688);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA8EC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA934);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA99C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AA9D8);

void func_801AABA0(void) {
    D_801F9810 = 0;
}

void func_801AABAC(void) {
    // The script holds a single byte at this position.
    D_801F8930->unkA2 = ((u8 *)D_801F8948)[2];
    D_801F8948 += 2;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AABDC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AAC4C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AACAC);

void func_801AAD24(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801F8948++;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AAD48);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AAE08);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AAEA4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AAF1C);

void func_801AAF7C(void) {
    D_801F8948 += 2;
}

void func_801AAF94(void) {
    D_801F8948 += 3;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AAFAC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB038);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB0AC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB1BC);

void func_801AB238(void) {
}

void func_801AB240(void) {
}

void func_801AB248(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB250);

static void func_801AB360(void) {
    s32 value = D_801F8944->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801F8948[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801F892C->unk4A >> 12) {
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
        D_801F8944->unk4A = value;
        break;
    default:
        value |= mask;
        D_801F8944->unk4A = value;
        break;
    jump:
        value = D_801F8948[2];
        D_801F8948 = (s16 *)((u8 *)D_801F8948 + value);
        return;
    skip:
        D_801F8948 += 3;
        return;
    set_unk3E:
        D_801F892C->unk3E = D_801F8944->unkC8;
        return;
    }
    D_801F8948 += 2;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB47C);

void func_801AB528(void) {
    D_801F8948 += 2;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB540);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB594);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB5E8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB670);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB6DC);

void func_801AB73C(void) {
}

void func_801AB744(void) {
    D_801F8948++;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB75C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB7D0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AB850);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ABCA4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ABD9C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ABE1C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ABEBC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ABF0C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC01C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC12C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC1E8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC290);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC338);

void func_801AC3CC(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC3D4);

void func_801AC44C(void) {
}

void func_801AC454(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC45C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC4A4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC59C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC698);

void func_801AC77C(void) {
}

void func_801AC784(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC78C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AC960);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ACB7C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ACBC4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ACD14);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ACE38);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ACF18);

void func_801ACFCC(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ACFD4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD18C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD208);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD2B0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD364);

void func_801AD3C0(void) {
    s32 value = D_801F8948[1];

    D_801F8948++;
    D_801F8944->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD3E4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD5F4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD634);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD6E4);

void func_801AD72C(void) {
}

void func_801AD734(void) {
    s32 index = D_801F8928->unkF0;

    D_801F8944->unkC[index] = 0;
    D_801F8944->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD760);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD7E0);

void func_801AD8E8(void) {
}

void func_801AD8F0(void) {
    func_801A17B8(D_801F8948[1]);
    D_801F8944->unk1E = 1;
    D_801F8948 += 2;
}

void func_801AD944(void) {
    func_801AD8F0();
    D_801F8944->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AD970);

void func_801AD9B8(void) {
    func_801AD8F0();
    D_801F8944->unk1E = D_801F892C->unk4A >> 12;
}

void func_801AD9F0(void) {
    func_801AD8F0();
    D_801F8944->unk1E = 9;
}

void func_801ADA1C(void) {
    func_801AD8F0();
    D_801F8944->unk1C = 5;
}

void func_801ADA48(void) {
    func_801AD8F0();
    D_801F8944->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ADA74);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ADAB4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ADB14);

void func_801ADB58(void) {
    D_801F8944->unkCA |= D_801F8944_STRUCT_UNKCA_FLAG_8000;
    D_801F8948++;
}

void func_801ADB80(void) {
    D_801F8944->unkCA &= ~D_801F8944_STRUCT_UNKCA_FLAG_8000;
    D_801F8948++;
}

void func_801ADBA8(void) {
    func_801A10EC(D_801F892C->unk42);
    D_801F8948++;
}

void func_801ADBE4(void) {
    func_801A10EC(D_801F892C->unk42);
    D_801F8948++;
}

void func_801ADC20(void) {
    func_801A114C(D_801F892C->unk42);
    D_801F8948++;
}

void func_801ADC5C(void) {
    D_801F8944->unkCA = D_801F8948[1];
    D_801F8948 += 2;
}

void func_801ADC80(void) {
}

void func_801ADC88(void) {
}

void func_801ADC90(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ADC98);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ADD44);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ADE24);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ADEB0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801ADFD4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE0B0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE144);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE18C);

void func_801AE304(void) {
}

void func_801AE30C(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE314);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE3FC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE4C4);

void func_801AE550(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE558);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE5C4);

static void func_801AE710(s32 arg0) {
    func_801AE97C(arg0);
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE730);

void func_801AE7A0(void) {
    D_801F8948 += 4;
}

void func_801AE7B8(void) {
    D_801F8948 += 3;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE7D0);

void func_801AE7E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE7F0);

void func_801AE898(void) {
    D_801F8944->unk92 = D_801F8948[1];
    D_801F8944->unk9A = D_801F8948[2];
    D_801F8948 += 3;
}

void func_801AE8C8(void) {
}

void func_801AE8D0(void) {
}

void func_801AE8D8(void) {
}

void func_801AE8E0(void) {
}

void func_801AE8E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE8F0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AE97C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AEA1C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AEAA0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AEB74);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AEC2C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AECE0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AEDB4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AEE94);

void func_801AEF24(void) {
    D_801F8948 += 2;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AEF3C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AF034);

void func_801AF0F0(void) {
    s32 value = D_801F8948[1];

    D_801F8948 += 2;
    D_801F8944->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AF114);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AF258);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AF334);

void func_801AF400(void) {
}

void func_801AF408(void) {
}

void func_801AF410(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AF418);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AF4A0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AF5BC);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AF92C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AFA60);

void func_801AFB74(void) {
    D_801F8944->unkBC = NULL;
    D_801F8944->unkCC &= 0x2FFFFFF;
    D_801F8944->unkD8 = func_801A16FC(D_801F8948[1]);
    func_801A1188(1);
    D_801F8948 += 2;
}

void func_801AFBF0(void) {
    func_801AFB74();
    D_801F8944->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AFC1C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AFC64);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AFCFC);

void func_801AFD84(void) {
    D_801F8944->unkBC = D_801F8948 + 1;
    D_801F8948 += 4;
}

void func_801AFDA8(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AFDB0);

void func_801AFEA0(void) {
}

void func_801AFEA8(void) {
    D_801F8944_Struct *temp;

    D_801F8944->unkB8 = D_801F8948[1];
    func_801A1188(2);
    temp = D_801F8944;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801F8948 += 2;
}

void func_801AFF10(void) {
    func_801AFEA8();
    D_801F8944->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AFF3C);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801AFFB4);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B007C);

void func_801B0148(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0150);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0190);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B01F8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0260);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0278);

void func_801B04A4(void) {
    D_801F8940->unk0 = 1;
    func_801B0278();
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B04D0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B05E0);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0644);

void func_801B06B8(void) {
    s32 *unk8 = &D_801F8940->unk8; // a D_801F8940_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801F8940->unk0 = 0;
    D_801F8938->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B06D8);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B07E4);

void func_801B09DC(void) {
    D_801F892C->unk3E = (D_801F892C->unk4A >> 9) << 7;
    D_801F8948++;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0A08);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0B04);

void func_801B0B68(void) {
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0B70);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0BC8);

void func_801B0C20(void) {
    D_801F8948 += 2;
}

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0C38);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0C90);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0D04);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0D54);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0D98);

INCLUDE_ASM("asm/ovl/effect_261/nonmatchings/effect_261", func_801B0F88);
