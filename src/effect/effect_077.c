/**
 * @file effect_077.c
 * @brief Ultimecia Final Form Death
 */
#include "common.h"
#include "effect/effect_077.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "battle/bc_object9.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_801A175C(s16 arg0);

void func_801A11E8(u8 arg0);

void func_801A1818(s16 arg0);

#define D_801C74BC_FLAG_80 0x80

#define D_801C74BC_VALUE_FF 0xFF

void func_801B3520(void);

void func_801B31EC(void);

void func_801B1074(void);

void func_801B38F0(void);

s32 func_801A16D4(s32 arg0);

void func_801A11AC(s32 arg0);

CdReadStatus func_801A0214(void);

extern u8 D_801C82F8;

void func_801A114C(s32 arg0);

s32 func_801B2100(s32 arg0);

void func_801A1998(u16 *arg0, s32 arg1, s32 arg2);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0000);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A008C);

static void func_801A00DC(void) {
    D_801C7418->unk0 = 0x5C00;
}

static void func_801A00F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0120);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0184);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0214);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0234);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0500);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0600);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0608);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0850);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0868);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A098C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A09DC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0A20);

void func_801A0A64(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0A6C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0AD4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0B38);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0BA4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0C0C);

s32 func_801A0EB0(void) {
    return func_801A0214();
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0ED0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0F54);

static void func_801A0F9C(void) {
    s32 *ptr = D_801B4820;
    s32 i;


    for (i = 0; i < D_801B4820_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_801A0FC0(void) {
}

void func_801A0FC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A0FD0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1014);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1090);

void func_801A114C(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C74BC;

search:
    val = list[i];
    if (val == D_801C74BC_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C74BC_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C74BC_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_801A11AC(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801C74BC;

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

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A11E8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A123C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1384);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1414);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A14A0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1620);

static s32 func_801A1664(s32 arg0) {
    s32 ret;

    ret = D_801C7418->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C7418->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1698);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A16D4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A172C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A175C);

void func_801A17A8(void) {
}

void func_801A17B0(void) {
}

void func_801A17B8(void) {
}

void func_801A17C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A17C8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1818);

RECT *func_801A1924(void) {
    D_801C7420_Struct *p = D_801C7420;
    RECT *rect = D_801C807C;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1950);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1998);

static void func_801A1A24(u16 *arg0, s32 arg1) {
    func_801A1998(arg0, arg1, 0x100);
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1A44);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1B08);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1B74);

static s32 func_801A1BEC(s32 arg0) {
    return ((D_801C7418->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C7418->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1C24);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1CC4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1E24);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A1F44);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A20A0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2124);

void func_801A21EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A21F4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2258);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2348);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A24DC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2688);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2748);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2878);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A28F4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2970);

void func_801A29F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A29FC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2AA8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2C14);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2D48);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2EB4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A2F80);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A3054);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A3100);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A31E4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A327C);

void func_801A3470(void) {
    D_801C742C_Struct *temp = D_801C742C;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3498(void) {
    D_801C742C_Struct *temp = D_801C742C;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A34C0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A3524);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A35A0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A36E8);

void func_801A37B8(void) {
}

void func_801A37C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A37C8);

void func_801A38D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A38DC);

void func_801A39D8(void) {
    D_801C742C_Struct *temp = D_801C742C;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_801A3A00(void) {
}

void func_801A3A08(void) {
}

void func_801A3A10(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A3A18);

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

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A3BA0);

void func_801A3E8C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A3F08);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A3F90);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A42C4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A447C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4544);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A48C0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4998);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4A28);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4B0C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4B58);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4BA8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4C00);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4CA8);

void func_801A4CE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4CEC);

void func_801A4D74(void) {
}

void func_801A4D7C(void) {
    D_801C7430 += 4;
}

void func_801A4D94(void) {
}

void func_801A4D9C(void) {
}

void func_801A4DA4(void) {
}

void func_801A4DAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A4DB4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A5660);

void func_801A5B00(void) {
}

void func_801A5B08(void) {
}

void func_801A5B10(void) {
}

void func_801A5B18(void) {
}

void func_801A5B20(void) {
}

void func_801A5B28(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A5B30);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A5B94);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A5FE4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A602C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A69B8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A6A0C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A6A78);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A6D2C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A7060);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A7134);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A71E8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A73A8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A7500);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A78D8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A7BC4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A7EF0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A80E4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A840C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A885C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A8BE8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9280);

void func_801A9364(void) {
}

void func_801A936C(void) {
}

void func_801A9374(void) {
}

void func_801A937C(void) {
}

void func_801A9384(void) {
}

void func_801A938C(void) {
}

void func_801A9394(void) {
}

void func_801A939C(void) {
}

void func_801A93A4(void) {
}

void func_801A93AC(void) {
}

void func_801A93B4(void) {
}

void func_801A93BC(void) {
}

void func_801A93C4(void) {
}

void func_801A93CC(void) {
}

void func_801A93D4(void) {
}

void func_801A93DC(void) {
}

void func_801A93E4(void) {
}

void func_801A93EC(void) {
}

void func_801A93F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A93FC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9598);

void func_801A9800(void) {
}

void func_801A9808(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9810);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9854);

void func_801A9A5C(void) {
}

void func_801A9A64(void) {
}

void func_801A9A6C(void) {
}

void func_801A9A74(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9A7C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9AC4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9B0C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9B94);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9C78);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9D00);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801A9D88);

void func_801AA644(void) {
}

void func_801AA64C(void) {
}

void func_801AA654(void) {
}

void func_801AA65C(void) {
}

void func_801AA664(void) {
}

void func_801AA66C(void) {
}

void func_801AA674(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AA67C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AA840);

void func_801AAA14(void) {
}

void func_801AAA1C(void) {
}

void func_801AAA24(void) {
}

void func_801AAA2C(void) {
}

void func_801AAA34(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AAA3C);

void func_801AABD0(void) {
}

void func_801AABD8(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AABE0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AADC0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AAFA4);

void func_801AB1D0(void) {
}

void func_801AB1D8(void) {
}

void func_801AB1E0(void) {
}

void func_801AB1E8(void) {
}

void func_801AB1F0(void) {
}

void func_801AB1F8(void) {
}

void func_801AB200(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AB208);

void func_801AB2C8(void) {
}

void func_801AB2D0(void) {
}

void func_801AB2D8(void) {
}

void func_801AB2E0(void) {
}

void func_801AB2E8(void) {
}

void func_801AB2F0(void) {
}

void func_801AB2F8(void) {
}

void func_801AB300(void) {
}

void func_801AB308(void) {
}

void func_801AB310(void) {
}

void func_801AB318(void) {
}

void func_801AB320(void) {
}

void func_801AB328(void) {
}

void func_801AB330(void) {
}

void func_801AB338(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AB340);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AB37C);

void func_801AB424(void) {
}

void func_801AB42C(void) {
}

void func_801AB434(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AB43C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AB4F8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AB5AC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AB664);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AB840);

void func_801ABBA4(void) {
}

void func_801ABBAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ABBB4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ABC60);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ABE18);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC2C4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC314);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC3D8);

void func_801AC58C(void) {
    D_801C7410_Struct_Unk44 *unk44;

    unk44 = D_801C7410->unk44;
    unk44->unk0 = 0;
    D_801C7430 = NULL;
    D_801C7414->unk3E = D_801C7410->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801AC5C4(void) {
    D_801C7414->unk3E = (D_801C7414->unk4A >> 8) << 7;
    D_801C7430++;
}

void func_801AC5F0(void) {

    D_801C7430 = (s16 *)((u8 *)D_801C7430 + D_801C7430[1]);
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC610);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC674);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC738);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC870);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC8EC);

void func_801AC994(void) {
    D_801C7410->unk44->unk37 = 2;
    D_801C7430++;
}

void func_801AC9C4(void) {
    D_801C7410->unk44->unk37 = 3;
    D_801C742C->unkB6 = D_801C7430[1];
    D_801C7430 += 2;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AC9FC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACA9C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACAF0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACB44);

void func_801ACBBC(void) {
    s32 value;

    value = func_801A16D4(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C7430[1] < value) {
        D_801C7430 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C7430[2];
        D_801C7430 = (s16 *)((u8 *)D_801C7430 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACC18);

void func_801ACCAC(void) {
    D_801C7410->unk44->unk34 = 0x7F80;
    D_801C7430++;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACCD4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACDA4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACE24);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACEE4);

void func_801ACF78(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ACF80);

void func_801AD138(void) {
    D_801C7430++;
}

void func_801AD150(void) {

    D_801C7430 = (s16 *)((u8 *)D_801C7430 + D_801C7430[1]);
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD170);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD1D8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD234);

void func_801AD274(void) {
    D_801C7430 += 2;
}

void func_801AD28C(void) {
    D_801C7430 += 2;
}

void func_801AD2A4(void) {
    s32 value = D_801C7430[2];

    ((D_801C7420_Struct *)((u8 *)D_801C7420 + D_801C7430[1]))->unk14 = value;
    D_801C7430 += 3;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD2D8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD338);

void func_801AD398(void) {
    D_801C742C->unk12 = D_801C7430[1];
    D_801C7430 += 2;
}

void func_801AD3BC(void) {
    D_801C742C->unk12 = D_801C7430[1] + D_801C742C->unk1B;
    D_801C7430 += 2;
}

void func_801AD3E8(void) {
    s32 value;

    value = func_801A16D4(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C7430[1] < value) {
        D_801C7430 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C7430[2];
        D_801C7430 = (s16 *)((u8 *)D_801C7430 + value);
    }
}

void func_801AD444(void) {
}

void func_801AD44C(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD454);

void func_801AD4FC(void) {
    D_801C7430++;
}

void func_801AD514(void) {
    D_801C7428->unk6 = D_801C7430[1];
    D_801C7430 += 2;
}

void func_801AD544(void) {
    D_801C742C->unk48 = D_801C7430[1];
    D_801C7430 += 2;
}

void func_801AD568(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD570);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD5D8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD638);

void func_801AD68C(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD694);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD7D4);

void func_801AD8C8(void) {
    s16 *p = D_801C7430;
    s32 value = p[1];

    p += 2;
    D_801C7430 = p;
    value <<= 16;
    D_801C7418->unk74 = D_801C7418->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD8F8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AD9F8);

void func_801ADA9C(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ADAA4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ADB20);

void func_801ADCD4(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ADCDC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ADF40);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ADF88);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801ADFF0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE02C);

void func_801AE1F4(void) {
    D_801C82F8 = 0;
}

void func_801AE200(void) {
    // The script holds a single byte at this position.
    D_801C7418->unkA2 = ((u8 *)D_801C7430)[2];
    D_801C7430 += 2;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE230);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE2A0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE300);

void func_801AE378(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C7430++;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE39C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE45C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE4F8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE570);

void func_801AE5D0(void) {
    D_801C7430 += 2;
}

void func_801AE5E8(void) {
    D_801C7430 += 3;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE600);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE68C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE700);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE810);

void func_801AE88C(void) {
}

void func_801AE894(void) {
}

void func_801AE89C(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AE8A4);

static void func_801AE9B4(void) {
    s32 value = D_801C742C->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C7430[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C7414->unk4A >> 12) {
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
        D_801C742C->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C742C->unk4A = value;
        break;
    jump:
        value = D_801C7430[2];
        D_801C7430 = (s16 *)((u8 *)D_801C7430 + value);
        return;
    skip:
        D_801C7430 += 3;
        return;
    set_unk3E:
        D_801C7414->unk3E = D_801C742C->unkC8;
        return;
    }
    D_801C7430 += 2;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AEAD0);

void func_801AEB7C(void) {
    D_801C7430 += 2;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AEB94);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AEBE8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AEC3C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AECC4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AED30);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AED90);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AEE10);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AEEE0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AEF54);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AEFD4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AF428);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AF520);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AF5A0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AF640);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AF690);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AF7A0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AF8B0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AF96C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AFA14);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AFABC);

void func_801AFB50(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AFB58);

void func_801AFBD0(void) {
}

void func_801AFBD8(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AFBE0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AFC28);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AFD20);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AFE1C);

void func_801AFF00(void) {
}

void func_801AFF08(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801AFF10);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B00E4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0300);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0348);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0498);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B05BC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B069C);

void func_801B0750(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0758);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0910);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B098C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0A34);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0AE8);

void func_801B0B44(void) {
    s32 value = D_801C7430[1];

    D_801C7430++;
    D_801C742C->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0B68);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0D78);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0DB8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0E68);

void func_801B0EB0(void) {
}

void func_801B0EB8(void) {
    s32 index = D_801C7410->unkF0;

    D_801C742C->unkC[index] = 0;
    D_801C742C->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0EE4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B0F64);

void func_801B106C(void) {
}

void func_801B1074(void) {
    func_801A1818(D_801C7430[1]);
    D_801C742C->unk1E = 1;
    D_801C7430 += 2;
}

void func_801B10C8(void) {
    func_801B1074();
    D_801C742C->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B10F4);

void func_801B113C(void) {
    func_801B1074();
    D_801C742C->unk1E = D_801C7414->unk4A >> 12;
}

void func_801B1174(void) {
    func_801B1074();
    D_801C742C->unk1E = 9;
}

void func_801B11A0(void) {
    func_801B1074();
    D_801C742C->unk1C = 5;
}

void func_801B11CC(void) {
    func_801B1074();
    D_801C742C->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B11F8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1238);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1298);

void func_801B12DC(void) {
    D_801C742C->unkCA |= D_801C742C_STRUCT_UNKCA_FLAG_8000;
    D_801C7430++;
}

void func_801B1304(void) {
    D_801C742C->unkCA &= ~D_801C742C_STRUCT_UNKCA_FLAG_8000;
    D_801C7430++;
}

void func_801B132C(void) {
    func_801A114C(D_801C7414->unk42);
    D_801C7430++;
}

void func_801B1368(void) {
    func_801A114C(D_801C7414->unk42);
    D_801C7430++;
}

void func_801B13A4(void) {
    func_801A11AC(D_801C7414->unk42);
    D_801C7430++;
}

void func_801B13E0(void) {
    D_801C742C->unkCA = D_801C7430[1];
    D_801C7430 += 2;
}

void func_801B1404(void) {
}

void func_801B140C(void) {
}

void func_801B1414(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B141C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B14C8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B15A8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1634);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1758);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1834);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B18C8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1910);

void func_801B1A88(void) {
}

void func_801B1A90(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1A98);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1B80);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1C48);

void func_801B1CD4(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1CDC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1D48);

static void func_801B1E94(s32 arg0) {
    func_801B2100(arg0);
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1EB4);

void func_801B1F24(void) {
    D_801C7430 += 4;
}

void func_801B1F3C(void) {
    D_801C7430 += 3;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1F54);

void func_801B1F6C(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B1F74);

void func_801B201C(void) {
    D_801C742C->unk92 = D_801C7430[1];
    D_801C742C->unk9A = D_801C7430[2];
    D_801C7430 += 3;
}

void func_801B204C(void) {
}

void func_801B2054(void) {
}

void func_801B205C(void) {
}

void func_801B2064(void) {
}

void func_801B206C(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2074);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2100);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B21A0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2224);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B22F8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B23B0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2464);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2538);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2618);

void func_801B26A8(void) {
    D_801C7430 += 2;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B26C0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B27B8);

void func_801B2874(void) {
    s32 value = D_801C7430[1];

    D_801C7430 += 2;
    D_801C742C->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2898);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B29DC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2AB8);

void func_801B2B84(void) {
}

void func_801B2B8C(void) {
}

void func_801B2B94(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2B9C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2C24);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B2D40);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B30B0);

void func_801B31E4(void) {
}

void func_801B31EC(void) {
    D_801C742C->unkBC = NULL;
    D_801C742C->unkCC &= 0x2FFFFFF;
    D_801C742C->unkD8 = func_801A175C(D_801C7430[1]);
    func_801A11E8(1);
    D_801C7430 += 2;
}

void func_801B3268(void) {
    func_801B31EC();
    D_801C742C->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3294);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B32DC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3374);

void func_801B33FC(void) {
    D_801C742C->unkBC = D_801C7430 + 1;
    D_801C7430 += 4;
}

void func_801B3420(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3428);

void func_801B3518(void) {
}

void func_801B3520(void) {
    D_801C742C_Struct *temp;

    D_801C742C->unkB8 = D_801C7430[1];
    func_801A11E8(2);
    temp = D_801C742C;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C7430 += 2;
}

void func_801B3588(void) {
    func_801B3520();
    D_801C742C->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B35B4);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B362C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B36F4);

void func_801B37C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B37C8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3808);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3870);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B38D8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B38F0);

void func_801B3B1C(void) {
    D_801C7428->unk0 = 1;
    func_801B38F0();
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3B48);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3C58);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3CBC);

void func_801B3D30(void) {
    s32 *unk8 = &D_801C7428->unk8; // a D_801C7428_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C7428->unk0 = 0;
    D_801C7420->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3D50);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B3E5C);

void func_801B4054(void) {
    D_801C7414->unk3E = (D_801C7414->unk4A >> 9) << 7;
    D_801C7430++;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B4080);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B417C);

void func_801B41E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B41E8);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B4240);

void func_801B4298(void) {
    D_801C7430 += 2;
}

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B42B0);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B4308);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B437C);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B43CC);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B4410);

INCLUDE_ASM("asm/ovl/effect_077/nonmatchings/effect_077", func_801B4600);
