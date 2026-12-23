/**
 * @file effect_206.c
 * @brief Eden Summon (Eternal Breath)
 */
#include "common.h"
#include "effect/effect_206.h"
#include "cd.h"
#include "battle.h"
#include "effect.h"
#include "psxsdk/libetc.h"
#include "battle/bc_object10.h"

s32 func_8019175C(s16 arg0);

void func_801911E8(u8 arg0);

void func_80191818(s16 arg0);

#define D_801C5BCC_FLAG_80 0x80

#define D_801C5BCC_VALUE_FF 0xFF

void func_801A72C4(void);

void func_801A6CF4(void);

void func_801A4C0C(void);

void func_801A7694(void);

s32 func_801A5D34(s32 arg0);

s32 func_801916D4(s32 arg0);

void func_801911AC(s32 arg0);

void func_80191998(s32 arg0, s32 arg1, s32 arg2);

CdReadStatus func_80190214(void);

extern u8 D_801C6A08;

void func_8019114C(s32 arg0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190000);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019008C);

static void func_801900DC(void) {
    D_801C5B28->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190120);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190184);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190214);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190234);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190500);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190600);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190608);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190850);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190868);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801908D8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019098C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801909DC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190A20);

void func_80190A64(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190A6C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190AD4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190B38);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190BA4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190C0C);

s32 func_80190EB0(void) {
    return func_80190214();
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190ED0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190F54);

static void func_80190F9C(void) {
    s32 *ptr = D_801A8D00;
    s32 i;


    for (i = 0; i < D_801A8D00_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_80190FC0(void) {
}

void func_80190FC8(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80190FD0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191014);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191090);

void func_8019114C(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801C5BCC;

search:
    val = list[i];
    if (val == D_801C5BCC_VALUE_FF) {
        return;
    }
    if ((val & ~D_801C5BCC_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801C5BCC_VALUE_FF) {
        list[i] = next;
        return;
    }
    list[i] = next;
    i = j;
    j++;
    goto shift;
}

void func_801911AC(s32 arg0) {
    s32 i;
    u8 val;
    u8 *list;

    i = 0;
    list = D_801C5BCC;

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

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801911E8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019123C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191384);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191414);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801914A0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191620);

static s32 func_80191664(s32 arg0) {
    s32 ret;

    ret = D_801C5B28->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801C5B28->unk74 = ret + arg0;
    return ret;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191698);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801916D4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019172C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019175C);

void func_801917A8(void) {
}

void func_801917B0(void) {
}

void func_801917B8(void) {
}

void func_801917C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801917C8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191818);

RECT *func_80191924(void) {
    D_801C5B30_Struct *p = D_801C5B30;
    RECT *rect = D_801C678C;

    rect += p->unk43++ & 0xF;
    return rect;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191950);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191998);

void func_80191A24(s32 arg0, s32 arg1) {
    func_80191998(arg0, arg1, 256);
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191A44);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191B08);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191B74);

static s32 func_80191BEC(s32 arg0) {
    return ((D_801C5B28->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801C5B28->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191C24);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191CC4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191E24);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80191F44);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801920A0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192124);

void func_801921EC(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801921F4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192258);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192348);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801924DC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192688);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192748);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192878);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801928F4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192970);

void func_801929F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801929FC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192AA8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192C14);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192D48);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192EB4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80192F80);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193054);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193100);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801931E4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019327C);

void func_80193470(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80193498(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;
    s32 val5E = temp->unk5E;
    s32 val62 = temp->unk62;
    s32 val66 = temp->unk66;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801934C0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193524);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801935A0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801936E8);

void func_801937B8(void) {
}

void func_801937C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801937C8);

void func_801938D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801938DC);

void func_801939D8(void) {
    D_801C5B3C_Struct *temp = D_801C5B3C;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80193A00(void) {
}

void func_80193A08(void) {
}

void func_80193A10(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193A18);

void func_80193B78(void) {
}

void func_80193B80(void) {
}

void func_80193B88(void) {
}

void func_80193B90(void) {
}

void func_80193B98(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193BA0);

void func_80193E8C(struct EffectAttachment *arg0, MATRIX *arg1) {
    EffectSkeleton *skeleton = arg0->mesh->skeleton;
    EffectJoint *joint = skeleton->joints;
    s32 i;

    for (i = 0; i < skeleton->count; i++) {
        CompMatrix(arg1, &joint->mtx, &joint->mtx);
        joint++;
    }
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193F08);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80193F90);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801942C4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019447C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194544);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801948C0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194998);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194A28);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194B0C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194B58);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194BA8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194C00);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194CA8);

void func_80194CE4(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194CEC);

void func_80194D74(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194D7C);

void func_80194EA0(void) {
}

void func_80194EA8(void) {
}

void func_80194EB0(void) {
}

void func_80194EB8(void) {
}

void func_80194EC0(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80194EC8);

void func_80195368(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80195370);

void func_80195710(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80195718);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019584C);

void func_80195BF4(void) {
}

void func_80195BFC(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80195C04);

void func_80195C68(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80195C70);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80196308);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801963EC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80196D64);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80196E80);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801974C4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80198210);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801986A0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80198BC8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80198E88);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801991AC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80199448);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80199750);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80199AA8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80199CD4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_80199F4C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019A228);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019A3DC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019A488);

void func_8019A6F4(void) {
}

void func_8019A6FC(void) {
}

void func_8019A704(void) {
}

void func_8019A70C(void) {
}

void func_8019A714(void) {
}

void func_8019A71C(void) {
}

void func_8019A724(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019A72C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019B5BC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019B620);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019B760);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019B7F0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019B884);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019BA40);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019BCE8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019BE50);

void func_8019C040(void) {
}

void func_8019C048(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C050);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C1EC);

void func_8019C454(void) {
}

void func_8019C45C(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C464);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C4A8);

void func_8019C6B0(void) {
}

void func_8019C6B8(void) {
}

void func_8019C6C0(void) {
}

void func_8019C6C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C6D0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C718);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C760);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C7E8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C8CC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C954);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019C9DC);

void func_8019D298(void) {
}

void func_8019D2A0(void) {
}

void func_8019D2A8(void) {
}

void func_8019D2B0(void) {
}

void func_8019D2B8(void) {
}

void func_8019D2C0(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019D2C8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019D45C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019D620);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019D7F4);

void func_8019D9E8(void) {
}

void func_8019D9F0(void) {
}

void func_8019D9F8(void) {
}

void func_8019DA00(void) {
}

void func_8019DA08(void) {
}

void func_8019DA10(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019DA18);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019DBB0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019DD90);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019DF74);

void func_8019E1A0(void) {
}

void func_8019E1A8(void) {
}

void func_8019E1B0(void) {
}

void func_8019E1B8(void) {
}

void func_8019E1C0(void) {
}

void func_8019E1C8(void) {
}

void func_8019E1D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019E1D8);

void func_8019E298(void) {
}

void func_8019E2A0(void) {
}

void func_8019E2A8(void) {
}

void func_8019E2B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019E2B8);

void func_8019E654(void) {
}

void func_8019E65C(void) {
}

void func_8019E664(void) {
}

void func_8019E66C(void) {
}

void func_8019E674(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019E67C);

void func_8019EDD4(void) {
}

void func_8019EDDC(void) {
}

void func_8019EDE4(void) {
}

void func_8019EDEC(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019EDF4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019EE30);

void func_8019EED8(void) {
}

void func_8019EEE0(void) {
}

void func_8019EEE8(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019EEF0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019EFAC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019F060);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019F118);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019F2F4);

void func_8019F658(void) {
}

void func_8019F660(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019F668);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019F714);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019F8CC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019FD78);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019FDC8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_8019FE8C);

void func_801A0040(void) {
    D_801C5B20_Struct_Unk44 *unk44;

    unk44 = D_801C5B20->unk44;
    unk44->unk0 = 0;
    D_801C5B40 = NULL;
    D_801C5B24->unk3E = D_801C5B20->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_801A0078(void) {
    D_801C5B24->unk3E = (D_801C5B24->unk4A >> 8) << 7;
    D_801C5B40++;
}

void func_801A00A4(void) {

    D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A00C4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0128);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A01EC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0324);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A03A0);

void func_801A0448(void) {
    D_801C5B20->unk44->unk37 = 2;
    D_801C5B40++;
}

void func_801A0478(void) {
    D_801C5B20->unk44->unk37 = 3;
    D_801C5B3C->unkB6 = D_801C5B40[1];
    D_801C5B40 += 2;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A04B0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0550);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A05A4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A05F8);

void func_801A0670(void) {
    s32 value;

    value = func_801916D4(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C5B40[1] < value) {
        D_801C5B40 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C5B40[2];
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A06CC);

void func_801A0760(void) {
    D_801C5B20->unk44->unk34 = 0x7F80;
    D_801C5B40++;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0788);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0858);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A08D8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0998);

void func_801A0A2C(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0A34);

void func_801A0BEC(void) {
    D_801C5B40++;
}

void func_801A0C04(void) {

    D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + D_801C5B40[1]);
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0C24);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0C8C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0CE8);

void func_801A0D28(void) {
    D_801C5B40 += 2;
}

void func_801A0D40(void) {
    D_801C5B40 += 2;
}

void func_801A0D58(void) {
    s32 value = D_801C5B40[2];

    ((D_801C5B30_Struct *)((u8 *)D_801C5B30 + D_801C5B40[1]))->unk14 = value;
    D_801C5B40 += 3;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0D8C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0DEC);

void func_801A0E4C(void) {
    D_801C5B3C->unk12 = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A0E70(void) {
    D_801C5B3C->unk12 = D_801C5B40[1] + D_801C5B3C->unk1B;
    D_801C5B40 += 2;
}

void func_801A0E9C(void) {
    s32 value;

    value = func_801916D4(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801C5B40[1] < value) {
        D_801C5B40 += 3;
    } else {
        // The offset is in bytes.
        value = D_801C5B40[2];
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
    }
}

void func_801A0EF8(void) {
}

void func_801A0F00(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A0F08);

void func_801A0FB0(void) {
    D_801C5B40++;
}

void func_801A0FC8(void) {
    D_801C5B38->unk6 = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A0FF8(void) {
    D_801C5B3C->unk48 = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A101C(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1024);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A108C);

void func_801A10EC(void) {
}

void func_801A10F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A10FC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A123C);

void func_801A1330(void) {
    s16 *p = D_801C5B40;
    s32 value = p[1];

    p += 2;
    D_801C5B40 = p;
    value <<= 16;
    D_801C5B28->unk74 = D_801C5B28->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1360);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1460);

void func_801A15A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A15B0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A162C);

void func_801A17E0(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A17E8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1A4C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1A94);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1AFC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1B38);

void func_801A1D00(void) {
    D_801C6A08 = 0;
}

void func_801A1D0C(void) {
    // The script holds a single byte at this position.
    D_801C5B28->unkA2 = ((u8 *)D_801C5B40)[2];
    D_801C5B40 += 2;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1D3C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1DAC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1E0C);

void func_801A1E84(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801C5B40++;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1EA8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A1F68);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A2004);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A207C);

void func_801A20DC(void) {
    D_801C5B40 += 2;
}

void func_801A20F4(void) {
    D_801C5B40 += 3;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A210C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A2198);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A220C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A231C);

void func_801A2398(void) {
}

void func_801A23A0(void) {
}

void func_801A23A8(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A23B0);

static void func_801A24C0(void) {
    s32 value = D_801C5B3C->unk4A; // the match needs one local for the flags and, below, for the script offset
    s32 mask = D_801C5B40[1];

    // The match needs the gotos: with these endings written out in the cases, gcc places them elsewhere.
    switch (D_801C5B24->unk4A >> 12) {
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
        D_801C5B3C->unk4A = value;
        break;
    default:
        value |= mask;
        D_801C5B3C->unk4A = value;
        break;
    jump:
        value = D_801C5B40[2];
        D_801C5B40 = (s16 *)((u8 *)D_801C5B40 + value);
        return;
    skip:
        D_801C5B40 += 3;
        return;
    set_unk3E:
        D_801C5B24->unk3E = D_801C5B3C->unkC8;
        return;
    }
    D_801C5B40 += 2;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A25DC);

void func_801A2688(void) {
    D_801C5B40 += 2;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A26A0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A26F4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A2748);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A27D0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A283C);

void func_801A289C(void) {
}

void func_801A28A4(void) {
    D_801C5B40++;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A28BC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A2930);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A29B0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A2E04);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A2EFC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A2F7C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A301C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A306C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A317C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A328C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3348);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A33F0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3498);

void func_801A352C(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3534);

void func_801A35AC(void) {
}

void func_801A35B4(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A35BC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3604);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A36FC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A37F8);

void func_801A38DC(void) {
}

void func_801A38E4(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A38EC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3AC0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3CDC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3D24);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3E74);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A3F98);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4078);

void func_801A412C(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4134);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A42EC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4368);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4410);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A44C4);

void func_801A4520(void) {
    s32 value = D_801C5B40[1];

    D_801C5B40++;
    D_801C5B3C->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4544);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4754);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4794);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4844);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A488C);

void func_801A4A50(void) {
    s32 index = D_801C5B20->unkF0;

    D_801C5B3C->unkC[index] = 0;
    D_801C5B3C->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4A7C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4AFC);

void func_801A4C04(void) {
}

void func_801A4C0C(void) {
    func_80191818(D_801C5B40[1]);
    D_801C5B3C->unk1E = 1;
    D_801C5B40 += 2;
}

void func_801A4C60(void) {
    func_801A4C0C();
    D_801C5B3C->unk1C = 0x16;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4C8C);

void func_801A4CD4(void) {
    func_801A4C0C();
    D_801C5B3C->unk1E = D_801C5B24->unk4A >> 12;
}

void func_801A4D0C(void) {
    func_801A4C0C();
    D_801C5B3C->unk1E = 9;
}

void func_801A4D38(void) {
    func_801A4C0C();
    D_801C5B3C->unk1C = 5;
}

void func_801A4D64(void) {
    func_801A4C0C();
    D_801C5B3C->unk1C = 6;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4D90);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4DD0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4E30);

void func_801A4E74(void) {
    D_801C5B3C->unkCA |= D_801C5B3C_STRUCT_UNKCA_FLAG_8000;
    D_801C5B40++;
}

void func_801A4E9C(void) {
    D_801C5B3C->unkCA &= ~D_801C5B3C_STRUCT_UNKCA_FLAG_8000;
    D_801C5B40++;
}

void func_801A4EC4(void) {
    func_8019114C(D_801C5B24->unk42);
    D_801C5B40++;
}

void func_801A4F00(void) {
    func_8019114C(D_801C5B24->unk42);
    D_801C5B40++;
}

void func_801A4F3C(void) {
    func_801911AC(D_801C5B24->unk42);
    D_801C5B40++;
}

void func_801A4F78(void) {
    D_801C5B3C->unkCA = D_801C5B40[1];
    D_801C5B40 += 2;
}

void func_801A4F9C(void) {
}

void func_801A4FA4(void) {
}

void func_801A4FAC(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A4FB4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5060);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5140);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A51CC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A52F0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A53CC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5460);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A54A8);

void func_801A5620(void) {
}

void func_801A5628(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5630);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5718);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A57E0);

void func_801A586C(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5874);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A58E0);

static void func_801A5A2C(s32 arg0) {
    func_801A5D34(arg0);
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5A4C);

void func_801A5ABC(void) {
    D_801C5B40 += 4;
}

void func_801A5AD4(void) {
    D_801C5B40 += 3;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5AEC);

void func_801A5B04(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5B0C);

void func_801A5BB4(void) {
    D_801C5B3C->unk92 = D_801C5B40[1];
    D_801C5B3C->unk9A = D_801C5B40[2];
    D_801C5B40 += 3;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5BE4);

void func_801A5C3C(void) {
}

void func_801A5C44(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5C4C);

void func_801A5CA0(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5CA8);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5D34);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5DD4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5E58);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5F2C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A5FE4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6098);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A616C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A624C);

void func_801A62DC(void) {
    D_801C5B40 += 2;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A62F4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A63EC);

void func_801A64A8(void) {
    s32 value = D_801C5B40[1];

    D_801C5B40 += 2;
    D_801C5B3C->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A64CC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6610);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A66EC);

void func_801A67B8(void) {
}

void func_801A67C0(void) {
}

void func_801A67C8(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A67D0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6858);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6974);

void func_801A6CE4(void) {
}

void func_801A6CEC(void) {
}

void func_801A6CF4(void) {
    D_801C5B3C->unkBC = NULL;
    D_801C5B3C->unkCC &= 0x2FFFFFF;
    D_801C5B3C->unkD8 = func_8019175C(D_801C5B40[1]);
    func_801911E8(1);
    D_801C5B40 += 2;
}

void func_801A6D70(void) {
    func_801A6CF4();
    D_801C5B3C->unk1C = 2;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6D9C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6DE4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6E7C);

void func_801A6F04(void) {
    D_801C5B3C->unkBC = D_801C5B40 + 1;
    D_801C5B40 += 4;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A6F28);

void func_801A72B4(void) {
}

void func_801A72BC(void) {
}

void func_801A72C4(void) {
    D_801C5B3C_Struct *temp;

    D_801C5B3C->unkB8 = D_801C5B40[1];
    func_801911E8(2);
    temp = D_801C5B3C;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801C5B40 += 2;
}

void func_801A732C(void) {
    func_801A72C4();
    D_801C5B3C->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7358);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A73D0);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7498);

void func_801A7564(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A756C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A75AC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7614);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A767C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7694);

void func_801A78C0(void) {
    D_801C5B38->unk0 = 1;
    func_801A7694();
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A78EC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A79FC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7A60);

void func_801A7AD4(void) {
    s32 *unk8 = &D_801C5B38->unk8; // a D_801C5B38_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801C5B38->unk0 = 0;
    D_801C5B30->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7AF4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7C00);

void func_801A7DF8(void) {
    D_801C5B24->unk3E = (D_801C5B24->unk4A >> 9) << 7;
    D_801C5B40++;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7E24);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7F20);

void func_801A7F84(void) {
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7F8C);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A7FE4);

void func_801A803C(void) {
    D_801C5B40 += 2;
}

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A8054);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A80AC);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A8120);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A8170);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A81B4);

INCLUDE_ASM("asm/ovl/effect_206/nonmatchings/effect_206", func_801A83A4);
