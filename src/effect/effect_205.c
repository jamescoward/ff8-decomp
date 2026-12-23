/**
 * @file effect_205.c
 * @brief Brothers Summon (Brotherly Love)
 */
#include "common.h"
#include "psxsdk/libapi.h"
#include "psxsdk/libc.h"
#include "psxsdk/libetc.h"
#include "psxsdk/libgte.h"
#include "battle.h"
#include "battle/bc_object1.h"
#include "battle/bc_object9.h"
#include "battle/bc_object10.h"
#include "battle/bc_object11.h"
#include "battle/bc_object13.h"
#include "effect/effect_205.h"
#include "cd.h"
#include "snd_init.h"

#define D_801B55B8_VALUE_FF 0xFF
#define D_801B55B8_FLAG_80 0x80
#define FUNC_80191E8C_COUNT 12
#define FUNC_8019A044_FLAG_8000 0x8000
#define FUNC_8019A044_MASK_7FFF 0x7FFF

static void func_8019008C(EffectAnimSet *arg0);
static void func_801900DC(void);
static void func_801900F0(void);
static void func_80190120(void);
void func_80190184(void);
static void func_80190214(void);
void func_80190234(void);
static void func_80190F3C(void);
void func_80191ED4(u16 *arg0, s32 arg1, s32 arg2);
void func_80191D54(s16 arg0);
static void func_80191F60(u16 *arg0, s32 arg1);
void func_80192044(s32 arg0);
static void func_801915C0(MATRIX *arg0, MATRIX *arg1);
static s32 func_80191604(s32 arg0);
static void func_80191638(void);
static s32 func_80192128(s32 arg0);
static s32 func_80192730(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
RECT *func_80191E60(void);
static s32 func_80191E8C(RECT *arg0, u16 *arg1);
void func_80190FB4(s32 arg0);
void func_8019114C(s32 arg0);
D_801B5528_Struct *func_801911DC(s32 arg0);
s32 func_80191674(s32 arg0);
static s32 *func_801916FC(s32 arg0);
D_801B5528_Struct_UnkD0 *func_80191D04(s32 arg0);
void func_80193310(void);
void func_801933BC(void);
void func_80195D8C(s16 *arg0);
s32 func_8019E664(s32 arg0);
void func_8019CA34(void);
void func_8019CC8C(void);
void func_8019D354(void);
void func_8019F624(void);
void func_8019FF20(void);
void func_801A02F0(void);
void func_801A0750(void);
static void func_801A0730(void);
void func_801A0A80(void);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190000);

static void func_8019008C(EffectAnimSet *arg0) {
    func_80190184();
    D_801B5514->unkC0 = arg0;
    D_801B5514->unkBC = 0;
    func_801900DC();
    func_80190234();
    func_80190214();
}

static void func_801900DC(void) {
    D_801B5514->unk0 = 0x5C00;
}

static void func_801900F0(void) {
    ResetCallback();
    PadInit(0);
    ResetGraph(0);
}

static void func_80190120(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
        ResetCallback();
        PadInit(0);
        ResetGraph(0);
        InitGeom();
        srand(1);
    }
    func_80190234();
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190184);

static void func_80190214(void) {
    func_800B36B8(0x180);
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190234);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190500);

s32 func_80190600(void) {
    return 0;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190608);

s32 func_80190850(void) {
    return D_801B5514->unk61 & D_801B5514_STRUCT_UNK61_FLAG_1;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190868);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801908D8);

void func_8019098C(void) {
    if (D_801B5514->unkA3 == 0) {
        D_801B5510->unk3E = D_801B5528->unkC8;
    } else {
        D_801B552C++;
    }
}

void func_801909DC(void) {
    func_800C4A00(0x80, 1, D_801B5510->unk4A >> 9);
    D_801B552C++;
}

void func_80190A20(void) {
    s32 value = D_801B5510->unk4A;

    // The match needs the local assigned twice; otherwise gcc makes the shift unsigned.
    value >>= 9;
    sndCmd21(0, value & 0xF);
    D_801B552C++;
}

void func_80190A64(void) {
}

void func_80190A6C(void) {
}

void func_80190A74(void) {
    s32 value = D_801B552C[1];

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        sndCmdC1(0, value, 0);
    } else {
        func_8009B0F8(value);
    }
    D_801B552C += 2;
}

void func_80190AD8(void) {
    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        sndDisableReverb(2);
        sndDisableReverb(3);
    } else {
        sndEnableReverb(2);
        sndEnableReverb(3);
    }
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190B44);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190BAC);

static void func_80190E50(void) {
    func_80190214();
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190E70);

void func_80190EF4(void) {
    s32 *ptr = D_801A1268;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc load D_801B550C only once.
    for (i = 0; i < D_801A1268_COUNT; i++, ptr++) {
        if (*ptr == D_801B550C->unkF0.word) {
            *ptr = 0;
            break;
        }
    }
}

static void func_80190F3C(void) {
    s32 *ptr = D_801A1268;
    s32 i;


    for (i = 0; i < D_801A1268_COUNT; i++) {
        *ptr++ = 0;
    }
}

void func_80190F60(void) {
}

void func_80190F68(void) {
}

void func_80190F70(s32 arg0) {
    SystemError(0x6F, arg0);
    while (1) {
        D_801B550C->unk10++;
    }
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80190FB4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191030);

void func_801910EC(s32 arg0) {
    s32 i;
    s32 j;
    u8 val;
    u8 next;
    u8 *list;

    i = 0;
    list = D_801B55B8;

search:
    val = list[i];
    if (val == D_801B55B8_VALUE_FF) {
        return;
    }
    if ((val & ~D_801B55B8_FLAG_80) == arg0) {
        j = i + 1;
        goto shift;
    }
    i++;
    goto search;
shift:
    next = list[j];
    if (next == D_801B55B8_VALUE_FF) {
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
    list = D_801B55B8;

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

void func_80191188(s32 arg0) {
    s32 i;
    u8 val;
    u8 newVal;
    u8 *list;

    D_801B5528->unk1C = arg0;
    newVal = D_801B5510->unk42;
    i = 0;
    list = D_801B55B8;
    // A while (1) loop lets gcc load 0xFF once before the loop, which the original doesn't do.
loop:
    val = list[i];
    if (val == D_801B55B8_VALUE_FF) {
        list[i] = newVal;
        return;
    }
    if ((val & ~D_801B55B8_FLAG_80) == newVal) {
        return;
    }
    i++;
    goto loop;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801911DC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191324);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801913B4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191440);

static void func_801915C0(MATRIX *arg0, MATRIX *arg1) {
    // The match needs the copy done two words at a time; assigning the struct moves four at a time.
    s32 *dst = (s32 *)arg0;
    s32 *src = (s32 *)arg1;
    s32 first;
    s32 second;

    first = src[0];
    second = src[1];
    dst[0] = first;
    dst[1] = second;
    first = src[2];
    second = src[3];
    dst[2] = first;
    dst[3] = second;
    first = src[4];
    second = src[5];
    dst[4] = first;
    dst[5] = second;
    first = src[6];
    second = src[7];
    dst[6] = first;
    dst[7] = second;
}

static s32 func_80191604(s32 arg0) {
    s32 ret;

    ret = D_801B5514->unk74;
    if (arg0 & 3) {
        arg0 += 4;
        arg0 &= ~3;
    }
    D_801B5514->unk74 = ret + arg0;
    return ret;
}

static void func_80191638(void) {
    s32 value;

    value = D_801B5514->unk74 - D_801B550C->unkF0.word;
    if (value & 3) {
        value += 4;
        value &= ~3;
    }
    D_801B5514->unk74 = value;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191674);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801916CC);

static s32 *func_801916FC(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801B5514->unkAC[arg0];
    ptr = (u8 *)D_801B4FA8[*ptr];
    table = (s32 *)(ptr + ((D_801B4FA8_Struct *)ptr)->unkC);
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(s32, table, *(s32 *)ptr);
}

void func_80191748(void) {
}

void func_80191750(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191758);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801919C4);

D_801B5528_Struct_UnkD0 *func_80191D04(s32 arg0) {
    u8 *ptr; // The match needs one pointer for all three steps, which is why it is cast.
    s32 *table;

    ptr = &D_801B5514->unkAC[arg0];
    ptr = (u8 *)D_801B4FA8[*ptr];
    table = (s32 *)(ptr + ((D_801B4FA8_Struct *)ptr)->unkC);
    D_801B550C->unkFC.wordPtr = table;
    ptr = (u8 *)&table[arg0 + 1];
    return GET_OFFSET(D_801B5528_Struct_UnkD0, table, *(s32 *)ptr);
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191D54);

RECT *func_80191E60(void) {
    D_801B551C_Struct *p = D_801B551C;
    RECT *rect = D_801B6178;

    rect += p->unk40.bytes[3]++ & 0xF;
    return rect;
}

static s32 func_80191E8C(RECT *arg0, u16 *arg1) {
    if (D_801B5514->unkD2 < FUNC_80191E8C_COUNT) {
        D_801B5514->unkD2++;
        func_800BB024(arg0, arg1);
        return 0;
    }
    return 1;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191ED4);

static void func_80191F60(u16 *arg0, s32 arg1) {
    func_80191ED4(arg0, arg1, 0x100);
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80191F80);

void func_80192044(s32 arg0) {
    s32 *ptr; // The match needs the same variable for the D_801B4FA8 entry and the table entry.
    s32 *table;
    s32 value;

    value = D_801B5514->unkA8[arg0];
    ptr = (s32 *)D_801B4FA8[value];
    // The match needs the pointer added first; GET_OFFSET swaps the operands.
    table = (s32 *)((u8 *)ptr + ((D_801B4FA8_Struct *)ptr)->unk8);
    ptr = &table[arg0];
    value = *ptr;
    D_801B550C->unkFC.halfPtr = GET_OFFSET(u16, table, value);
    // The match needs the byte offset added first; indexing unk9C swaps the operands.
    D_801B550C->unkF0.structPtr =
        GET_OFFSET(D_801B5514_Struct_Unk9C, D_801B5514->unk9C, arg0 * sizeof(D_801B5514_Struct_Unk9C));
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801920B0);

static s32 func_80192128(s32 arg0) {
    return ((D_801B5514->unk9C[arg0].unk0 & 0x3F0) >> 4) |
           ((D_801B5514->unk9C[arg0].unk2 & 0x1FF) << 6);
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192160);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192200);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192360);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192480);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801925DC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192660);

void func_80192728(void) {
}

static s32 func_80192730(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;

    D_801B550C->unkFC.word = SquareRoot0(dy * dy + dx * dx);
    return ratan2(dx, dy) & 0xFFF;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192794);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192884);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192A18);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192BC4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192C84);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192DB4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192E30);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192EAC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80192F30);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193310);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801933BC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193528);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019365C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801937C8);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193894);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193968);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193A14);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193AF8);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193B90);

void func_80193D84(void) {
    D_801B5528_Struct *temp = D_801B5528;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80193DAC(void) {
    D_801B5528_Struct *temp = D_801B5528;
    s32 val5E = temp->unk5C.half.unk2;
    s32 val62 = temp->unk60.half.unk2;
    s32 val66 = temp->unk64.half.unk2;

    temp->unk94 = val5E;
    temp->unk96 = val62;
    temp->unk98 = val66;
}

void func_80193DD4(void) {
    D_801B5528_Struct *src = func_801911DC(*D_801B5528->unkA0);
    D_801B5528_Struct *dst = D_801B5528;

    dst->unk94 = src->unk94;
    dst->unk96 = src->unk96;
    dst->unk98 = src->unk98;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193E38);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193EB4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80193FFC);

void func_801940CC(void) {
}

void func_801940D4(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801940DC);

void func_801941E8(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801941F0);

void func_801942EC(void) {
    D_801B5528_Struct *temp = D_801B5528;
    s32 val52 = temp->unk52;
    s32 val56 = temp->unk56;
    s32 val5A = temp->unk5A;

    temp->unk8C = val52;
    temp->unk8E = val56;
    temp->unk90 = val5A;
}

void func_80194314(void) {
}

void func_8019431C(void) {
}

void func_80194324(void) {
}

void func_8019432C(void) {
}

void func_80194334(void) {
}

void func_8019433C(void) {
}

void func_80194344(void) {
}

void func_8019434C(void) {
}

void func_80194354(void) {
}

void func_8019435C(void) {
}

void func_80194364(void) {
}

void func_8019436C(void) {
}

void func_80194374(void) {
}

void func_8019437C(void) {
}

void func_80194384(void) {
}

void func_8019438C(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80194394);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019446C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801944FC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801945E0);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019462C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019467C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801946D4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019477C);

void func_801947B8(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801947C0);

void func_80194938(void) {
}

void func_80194940(void) {
    D_801B552C += 4;
}

void func_80194958(void) {
}

void func_80194960(void) {
}

void func_80194968(void) {
}

void func_80194970(void) {
}

void func_80194978(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80194980);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80194E20);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80195108);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801954A8);

void func_80195748(void) {
}

void func_80195750(void) {
}

void func_80195758(void) {
}

void func_80195760(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80195768);

void func_801957CC(void) {
}

void func_801957D4(void) {
}

void func_801957DC(void) {
}

void func_801957E4(void) {
}

void func_801957EC(void) {
}

void func_801957F4(void) {
}

void func_801957FC(void) {
}

void func_80195804(void) {
}

void func_8019580C(void) {
}

void func_80195814(void) {
}

void func_8019581C(void) {
}

void func_80195824(void) {
}

void func_8019582C(void) {
}

void func_80195834(void) {
}

void func_8019583C(void) {
}

void func_80195844(void) {
}

void func_8019584C(void) {
}

void func_80195854(void) {
}

void func_8019585C(void) {
}

void func_80195864(void) {
}

void func_8019586C(void) {
}

void func_80195874(void) {
}

void func_8019587C(void) {
}

void func_80195884(void) {
}

void func_8019588C(void) {
}

void func_80195894(void) {
    D_801B5528->unk18 = 0;
    D_801B5528->unk48 = 0;
    func_80191188(4);
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801958D8);

void func_80195AE0(void) {
}

void func_80195AE8(void) {
}

void func_80195AF0(void) {
}

void func_80195AF8(void) {
}

void func_80195B00(void) {
    D_801B550C->unk48 = 0;
    D_801B550C->unk44 = NULL;
    D_801B550C->unk40 = 0;
    D_801B550C->unk4C = D_801B5528->unkB8[1].ptr;
    func_80193310();
    func_80195D8C(NULL);
}

void func_80195B48(void) {
    D_801B550C->unk4C = D_801B5528->unkB8[1].ptr;
    D_801B550C->unk48 = 0;
    D_801B550C->unk44 = NULL;
    D_801B550C->unk40 = 0;
    func_801933BC();
    func_80195D8C(NULL);
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80195B90);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80195C18);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80195CFC);

void func_80195D84(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80195D8C);

void func_80196648(void) {
}

void func_80196650(void) {
}

void func_80196658(void) {
}

void func_80196660(void) {
}

void func_80196668(void) {
}

void func_80196670(void) {
}

void func_80196678(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196680);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196844);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196A18);

void func_80196C0C(void) {
}

void func_80196C14(void) {
}

void func_80196C1C(void) {
}

void func_80196C24(void) {
}

void func_80196C2C(void) {
}

void func_80196C34(void) {
}

void func_80196C3C(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196C44);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80196E24);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80197008);

void func_80197234(void) {
}

void func_8019723C(void) {
}

void func_80197244(void) {
}

void func_8019724C(void) {
}

void func_80197254(void) {
}

void func_8019725C(void) {
}

void func_80197264(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019726C);

void func_8019732C(void) {
}

void func_80197334(void) {
}

void func_8019733C(void) {
}

void func_80197344(void) {
}

void func_8019734C(void) {
}

void func_80197354(void) {
}

void func_8019735C(void) {
}

void func_80197364(void) {
}

void func_8019736C(void) {
}

void func_80197374(void) {
}

void func_8019737C(void) {
}

void func_80197384(void) {
}

void func_8019738C(void) {
}

void func_80197394(void) {
}

void func_8019739C(void) {
}

void func_801973A4(void) {
    MATRIX *matrices = D_801B6078; // indexing the array directly swaps two registers and breaks the match

    SetRotMatrix(&matrices[D_801B5528->unkDE & D_801B5528_STRUCT_UNKDE_MASK_3]);
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801973E0);

void func_80197488(void) {
}

void func_80197490(void) {
}

void func_80197498(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801974A0);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019755C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80197610);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801976C8);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801978A4);

void func_80197C08(void) {
}

void func_80197C10(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80197C18);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80197CC4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80197E7C);

void func_80198328(void) {
    D_801B550C_Struct_Unk44 *unk44;

    unk44 = D_801B550C->unk44;
    D_801B550C->unkA0.vx = (unk44->unk14 >> 8) - D_801B550C->unk38;
    D_801B550C->unkA0.vy = unk44->unk18 >> 8;
    D_801B550C->unkA0.vz = (unk44->unk1C >> 8) - D_801B550C->unk3C;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198378);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019843C);

void func_801985F0(void) {
    D_801B550C_Struct_Unk44 *unk44;

    unk44 = D_801B550C->unk44;
    unk44->unk0 = 0;
    D_801B552C = NULL;
    D_801B5510->unk3E = D_801B550C->unk24;
    unk44->unk30 = 0;
    unk44->unk8 = 0;
}

void func_80198628(void) {
    D_801B5510->unk3E = (D_801B5510->unk4A >> 8) << 7;
    D_801B552C++;
}

void func_80198654(void) {

    D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
}

void func_80198674(void) {
    s32 value = D_801B5510->unk4A >> 8;
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44;

    unk44->unk2 += func_80191674(value) << 7;
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801986D8);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019879C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801988D4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198950);

void func_801989F8(void) {
    D_801B550C->unk44->unk37 = 2;
    D_801B552C++;
}

void func_80198A28(void) {
    D_801B550C->unk44->unk37 = 3;
    D_801B5528->unkB6 = D_801B552C[1];
    D_801B552C += 2;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198A60);

void func_80198B00(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44;
    s32 value;

    unk44->unk38 = D_801B5510->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801B552C[1];
    unk44->unk39 = value;
    value >>= 8;
    unk44->unk3A = value;
    D_801B552C += 2;
}

void func_80198B54(void) {
    D_801B550C_Struct_Unk44 *unk44 = D_801B550C->unk44;
    s32 value;

    unk44->unk3C = D_801B5510->unk4A >> 8;
    // The match needs the cast and the local assigned twice; otherwise gcc makes the shift unsigned.
    value = (u16)D_801B552C[1];
    unk44->unk3D = value;
    value >>= 8;
    unk44->unk3E = value;
    D_801B552C += 2;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198BA8);

void func_80198C20(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B552C[1] < value) {
        D_801B552C += 3;
    } else {
        // The offset is in bytes.
        value = D_801B552C[2];
        D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    }
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198C7C);

void func_80198D10(void) {
    D_801B550C->unk44->unk34 = 0x7F80;
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198D38);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198E08);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198E88);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198F48);

void func_80198FDC(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80198FE4);

void func_8019919C(void) {
    D_801B552C++;
}

void func_801991B4(void) {

    D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
}

void func_801991D4(void) {
    s32 index = D_801B5528->unk44[D_801B5510->unk43]++;
    // The compiled code only matches the original with both values read before the store.
    s16 *next = D_801B552C + 2;
    s32 value = D_801B552C[1];

    D_801B5528->unk24[D_801B5510->unk43][index] = next;
    // The offset is in bytes.
    D_801B552C = (s16 *)((u8 *)D_801B552C + value);
}

void func_8019923C(void) {
    s32 index = --D_801B5528->unk44[D_801B5510->unk43];

    D_801B552C = D_801B5528->unk24[D_801B5510->unk43][index];
}

void func_80199298(void) {
    s32 value = D_801B552C[1];

    D_801B5528->unk20[D_801B5510->unk4A >> 14] = value;
    D_801B552C += 2;
}

void func_801992D8(void) {
    D_801B552C += 2;
}

void func_801992F0(void) {
    D_801B552C += 2;
}

void func_80199308(void) {
    // The compiled code only matches the original with both values read first.
    s32 index = D_801B552C[1];
    s32 value = D_801B552C[2];

    D_801B551C->unk14.bytes[index] = value;
    D_801B552C += 3;
}

void func_8019933C(void) {
    s32 value = --D_801B5528->unk20[D_801B5510->unk4A >> 14];

    if (value != 0) {
        // The offset is in bytes.
        value = D_801B552C[1];
        D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    } else {
        D_801B552C += 2;
    }
}

void func_8019939C(void) {
    s32 index = D_801B552C[1]; // the compiled code only matches the original with the index read first

    if (--D_801B551C->unk14.bytes[index] != 0) {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[2]);
    } else {
        D_801B552C += 3;
    }
}

void func_801993FC(void) {
    D_801B5528->unk12 = D_801B552C[1];
    D_801B552C += 2;
}

void func_80199420(void) {
    D_801B5528->unk12 = D_801B552C[1] + D_801B5528->unk1B;
    D_801B552C += 2;
}

void func_8019944C(void) {
    s32 value;

    value = func_80191674(256);
    if (value < 0) {
        value = ~value + 1; // written as a ones' complement plus one because -value compiles to negu, not the original's nor and addiu
    }
    if (D_801B552C[1] < value) {
        D_801B552C += 3;
    } else {
        // The offset is in bytes.
        value = D_801B552C[2];
        D_801B552C = (s16 *)((u8 *)D_801B552C + value);
    }
}

void func_801994A8(void) {
}

void func_801994B0(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801994B8);

void func_80199560(void) {
    D_801B552C++;
}

void func_80199578(void) {
    D_801B5524->unk6 = D_801B552C[1];
    D_801B552C += 2;
}

void func_801995A8(void) {
    D_801B5528->unk48 = D_801B552C[1];
    D_801B552C += 2;
}

void func_801995CC(void) {
}

void func_801995D4(void) {
    s32 count;

    func_80191188(D_801B552C[1]);
    count = D_801B552C[2]; // the compiled code only matches the original with the count read before the stores
    D_801B5528->unkB8[0].ptr = D_801B552C + 3;
    D_801B5528->unkB8[1].ptr = NULL;
    D_801B5528->unkB8[2].word = 0;
    D_801B5528->unkB8[3].word = 0;
    D_801B552C += count + 3;
}

void func_8019963C(void) {
    s32 count;

    func_80191188(D_801B552C[1]);
    count = D_801B552C[2]; // the compiled code only matches the original with the count read before the stores
    D_801B5528->unkB8[0].ptr = D_801B552C + 3;
    D_801B5528->unkB8[1].ptr = NULL;
    D_801B552C += count + 3;
}

void func_8019969C(void) {
}

void func_801996A4(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801996AC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801997EC);

void func_801998E0(void) {
    s16 *p = D_801B552C;
    s32 value = p[1];

    p += 2;
    D_801B552C = p;
    value <<= 16;
    D_801B5514->unk74 = D_801B5514->unk70 + value;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80199910);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80199A10);

void func_80199B58(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80199B60);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80199BDC);

void func_80199D90(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_80199D98);

void func_80199FFC(void) {
    // The match needs a pointer to the field, stepped separately; indexing drops the D_801B552C reload.
    s16 **dest = &D_801B5528->unkB8[0].ptr;

    dest += D_801B552C[1];
    *dest = D_801B552C + 3;
    D_801B552C += D_801B552C[2] + 3;
}

void func_8019A044(void) {
    s32 value = D_801B552C[1];

    if (value & FUNC_8019A044_FLAG_8000) {
        // The match needs the mask and the complement as separate steps on the same local.
        value &= FUNC_8019A044_MASK_7FFF;
        value = ~value;
        D_801B5524->unk8.half[0] &= value;
    } else {
        value &= FUNC_8019A044_MASK_7FFF;
        D_801B5524->unk8.half[0] |= value;
    }
    D_801B552C += 2;
}

void func_8019A0AC(void) {
    D_801B5528_Struct *temp = D_801B5528;
    s16 val96;
    s16 val98;

    D_801B552C++;
    D_800F02C0.unk0 = temp->unk94;
    // The match needs both values read before either is stored.
    val96 = temp->unk96;
    val98 = temp->unk98;
    D_800F02C0.unk2 = val96;
    D_800F02C0.unk4 = val98;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A0E8);

void func_8019A2B0(void) {
    D_801B63F4 = 0;
}

void func_8019A2BC(void) {
    // The script holds a single byte at this position.
    D_801B5514->unkA2 = ((u8 *)D_801B552C)[2];
    D_801B552C += 2;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A2EC);

void func_8019A35C(void) {
    if (D_801B63F4 == 0 && D_801B63F5 != 0) {
        D_801B552C++;
    } else {
        D_801B5510->unk3E = D_801B5528->unkC8;
    }
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A3BC);

void func_8019A434(void) {
    D_800EF724 |= D_800EF724_FLAG_8000;
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A458);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A518);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A5B4);

void func_8019A62C(void) {
    // The script holds a byte offset into the struct, and the value there is a byte or a halfword.
    u8 *dest = (u8 *)D_801B5528;
    s32 value;

    dest += D_801B552C[1];
    // The match needs the value in a local and the D_801B552C update in both branches.
    if (D_801B5510->unk4A >> 9 == 1) {
        value = D_801B552C[2];
        *(s16 *)dest = value;
        D_801B552C += 3;
    } else {
        value = D_801B552C[2];
        *dest = value;
        D_801B552C += 3;
    }
}

void func_8019A68C(void) {
    D_801B552C += 2;
}

void func_8019A6A4(void) {
    D_801B552C += 3;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A6BC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A748);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A7BC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A8CC);

void func_8019A948(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A950);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A988);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019A9C0);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019AAD0);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019ABEC);

void func_8019AC98(void) {
    D_801B552C += 2;
}

void func_8019ACB0(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801B552C[1];
    intrptr_t limit = (intrptr_t)&D_801B5528->unk8C;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801B552C[2];
    if (limit >= value) {
        D_801B5510->unk3E = D_801B5528->unkC8;
    } else {
        D_801B552C += 3;
    }
}

void func_8019AD04(void) {
    // The match needs both variables reused for an address and then a number, so both are integers.
    intrptr_t value = D_801B552C[1];
    intrptr_t limit = (intrptr_t)&D_801B5528->unk8C;

    value += limit; // the script holds a byte offset from unk8C
    value = *(s16 *)value;
    limit = D_801B552C[2];
    if (value >= limit) {
        D_801B5510->unk3E = D_801B5528->unkC8;
    } else {
        D_801B552C += 3;
    }
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019AD58);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019ADE0);

void func_8019AE4C(void) {
    s32 mask = D_801B552C[1];

    if (D_801B5510->unk4A & D_801B5510_STRUCT_UNK4A_FLAG_8000) {
        mask = ~mask;
        D_801B5528->unk4C &= mask;
    }
    D_801B552C += 2;
    D_801B5528->unk4C |= mask;
}

void func_8019AEAC(void) {
}

void func_8019AEB4(void) {
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019AECC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B004);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B078);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B0F8);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B54C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B644);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B6C4);

void func_8019B764(void) {
    s32 *ptr = D_801B5528->unk68;
    s32 i;

    // The match needs the pointer walk; indexing the array makes gcc clear it backwards.
    for (i = 0; i < D_801B5528_STRUCT_UNK68_COUNT; i++) {
        *ptr++ = 0;
    }
    func_8019CA34();
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B7B4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B8C4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019B9D4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019BA90);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019BB38);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019BBE0);

void func_8019BC74(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019BC7C);

void func_8019BCF4(void) {
}

void func_8019BCFC(void) {
}

void func_8019BD04(void) {
    D_801B5528_Struct *temp = D_801B5528;

    temp->unk18 = 0;
    temp->unk5C.word = temp->unk94 << 16;
    temp->unk60.word = temp->unk96 << 16;
    temp->unk64.word = temp->unk98 << 16;
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019BD4C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019BE44);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019BF40);

void func_8019C024(void) {
}

void func_8019C02C(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019C034);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019C208);

void func_8019C424(void) {
    s32 value = D_801B552C[1];

    D_801B5528->unk18 = value >> 8;
    D_801B5528->unkA0 = D_801B552C + 2;
    D_801B552C += (value & 0xF) + 2;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019C46C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019C5BC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019C6E0);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019C7C0);

void func_8019C874(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019C87C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019CA34);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019CAB0);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019CB58);

void func_8019CC0C(void) {
    s32 index = D_801B5510->unk4A >> 14;

    if (index == 0) {
        D_801B5528->unk0[2] = 0;
        D_801B5528->unk0[1] = 0;
    } else {
        D_801B5528->unk0[index] = 0;
    }
    D_801B552C++;
}

void func_8019CC68(void) {
    s32 value = D_801B552C[1];

    D_801B552C++;
    D_801B5528->unk12 = value;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019CC8C);

void func_8019CE9C(void) {
    func_8019CC8C();
    D_801B550C->unkFC.structPtr->unk12 = *D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019CEDC);

void func_8019CF8C(void) {
    D_801B5528_Struct *current;
    D_801B5528_Struct *previous;

    func_8019CC8C();
    current = D_801B550C->unkFC.structPtr;
    previous = current - 1;
    current->unk14 = previous->unk12;
    current->unk16 = previous->unk14;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019CFD4);

void func_8019D198(void) {
    s32 index = D_801B550C->unkF0.word;

    D_801B5528->unkC[index] = 0;
    D_801B5528->unk44[index] = 0;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019D1C4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019D244);

void func_8019D34C(void) {
}

void func_8019D354(void) {
    func_80191D54(D_801B552C[1]);
    D_801B5528->unk1E = 1;
    D_801B552C += 2;
}

void func_8019D3A8(void) {
    func_8019D354();
    D_801B5528->unk1C = 0x16;
}

void func_8019D3D4(void) {
    func_8019D354();
    D_801B5528->unk1E = 2;
    D_801B5528->unkB8[0].word = *D_801B552C++;
}

void func_8019D41C(void) {
    func_8019D354();
    D_801B5528->unk1E = D_801B5510->unk4A >> 12;
}

void func_8019D454(void) {
    func_8019D354();
    D_801B5528->unk1E = 9;
}

void func_8019D480(void) {
    func_8019D354();
    D_801B5528->unk1C = 5;
}

void func_8019D4AC(void) {
    func_8019D354();
    D_801B5528->unk1C = 6;
}

void func_8019D4D8(void) {
    s32 mask = D_801B5510->unk4A >> 9;
    s32 value = D_801B5528->unkDE;

    // The match needs the result in a local; &= on the field gives other registers.
    value &= ~mask;
    D_801B5528->unkDE = value;
    D_801B552C++;
}

void func_8019D518(void) {
    s32 value = D_801B5510->unk4A >> 9;

    if (value & D_801B5528_STRUCT_UNKDE_MASK_3) {
        D_801B5528->unkDE = value;
    } else {
        D_801B5528->unkDE |= value;
    }
    D_801B552C++;
}

void func_8019D578(void) {
    s32 mask = D_801B5510->unk4A >> 9;
    s32 value = D_801B5528->unkDE;
    s16 *dest;

    // The match needs the result in a local, as in func_8019D4D8.
    value |= mask;
    D_801B5528->unkDE = value;
    // The match needs a pointer to the field; a direct store is moved after the D_801B552C update.
    dest = &D_801B5528->unkB8[2].half[0];
    *dest = D_801B552C[1];
    D_801B552C += 2;
}

void func_8019D5BC(void) {
    D_801B5528->unkCA |= D_801B5528_STRUCT_UNKCA_FLAG_8000;
    D_801B552C++;
}

void func_8019D5E4(void) {
    D_801B5528->unkCA &= ~D_801B5528_STRUCT_UNKCA_FLAG_8000;
    D_801B552C++;
}

void func_8019D60C(void) {
    func_801910EC(D_801B5510->unk42);
    D_801B552C++;
}

void func_8019D648(void) {
    func_801910EC(D_801B5510->unk42);
    D_801B552C++;
}

void func_8019D684(void) {
    func_8019114C(D_801B5510->unk42);
    D_801B552C++;
}

void func_8019D6C0(void) {
    D_801B5528->unkCA = D_801B552C[1];
    D_801B552C += 2;
}

void func_8019D6E4(void) {
}

void func_8019D6EC(void) {
}

void func_8019D6F4(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019D6FC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019D7A8);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019D888);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019D914);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019DA38);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019DB14);

void func_8019DBA8(void) {
    s32 value = D_801B552C[1];
    s32 high;

    D_801B552C += 2;
    // The match needs both parts split into locals; a single expression makes gcc load the value too late.
    high = (value & 0x1F0) << 2;
    value &= 0xF;
    D_801B5528->unk9A = D_801B551C->unk1C + value + high;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019DBF0);

void func_8019DD68(void) {
}

void func_8019DD70(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019DD78);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019DE60);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019DF28);

void func_8019DFB4(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019DFBC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E028);

static void func_8019E174(s32 arg0) {
    func_8019E664(arg0);
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E194);

void func_8019E204(void) {
    D_801B552C += 4;
}

void func_8019E21C(void) {
    D_801B552C += 3;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E234);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E340);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E4D8);

void func_8019E580(void) {
    D_801B5528->unk92 = D_801B552C[1];
    D_801B5528->unk9A = D_801B552C[2];
    D_801B552C += 3;
}

void func_8019E5B0(void) {
}

void func_8019E5B8(void) {
}

void func_8019E5C0(void) {
}

void func_8019E5C8(void) {
}

void func_8019E5D0(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E5D8);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E664);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E704);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E788);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E85C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E914);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019E9C8);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019EA9C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019EB7C);

void func_8019EC0C(void) {
    D_801B552C += 2;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019EC24);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019ED1C);

void func_8019EDD8(void) {
    s32 value = D_801B552C[1];

    D_801B552C += 2;
    D_801B5528->unk9C = value;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019EDFC);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019EF40);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019F01C);

void func_8019F0E8(void) {
}

void func_8019F0F0(void) {
}

void func_8019F0F8(void) {
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019F100);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019F188);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019F2A4);

void func_8019F614(void) {
}

void func_8019F61C(void) {
}

void func_8019F624(void) {
    D_801B5528->unkB8[1].ptr = NULL;
    D_801B5528->unkCC &= 0x2FFFFFF;
    D_801B5528->unkD8 = func_801916FC(D_801B552C[1]);
    func_80191188(1);
    D_801B552C += 2;
}

void func_8019F6A0(void) {
    func_8019F624();
    D_801B5528->unk1C = 2;
}

void func_8019F6CC(void) {
    s16 *dest;

    func_8019F624();
    D_801B5528->unk1C = 9;
    // The match needs a pointer to the field; a direct store is moved after the D_801B552C update.
    dest = &D_801B5528->unkB8[2].half[1];
    *dest = *D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019F714);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019F7AC);

void func_8019F834(void) {
    D_801B5528->unkB8[1].ptr = D_801B552C + 1;
    D_801B552C += 4;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019F858);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019FBE4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019FCD4);

void func_8019FF20(void) {
    D_801B5528_Struct *temp;

    D_801B5528->unkB8[0].word = D_801B552C[1];
    func_80191188(2);
    temp = D_801B5528;
    temp->unk1C = 2;
    temp->unkCC = 0x40000000;
    D_801B552C += 2;
}

void func_8019FF88(void) {
    func_8019FF20();
    D_801B5528->unk1C = 3;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_8019FFB4);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A002C);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A00F4);

void func_801A01C0(void) {
}

void func_801A01C8(void) {
    s32 value = D_801B552C[1];

    if (value == -1) {
        value = 0;
    }
    D_801B5528->unkE1 = value;
    D_801B552C += 2;
}

void func_801A0208(void) {
    SetFarColor(D_801B5528->unk8C, D_801B5528->unk8E, D_801B5528->unk90);
    SetFogNear(D_801B5528->unk94, D_801B5528->unk96);
    D_801B552C++;
}

void func_801A0270(void) {
    SetFarColor(D_801B5528->unk8C, D_801B5528->unk8E, D_801B5528->unk90);
    SetFogFar(D_801B5528->unk94, D_801B5528->unk96);
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A02D8);

void func_801A02F0(void) {
    s32 i;
    // The match needs value, word and dst to be reused for the unrelated steps below.
    s32 value;
    s32 *word;
    s32 *dst;
    s32 (*unkD8)[2];
    s32 (*unk120)[2];
    BattleEffectSlot *slot;

    word = &D_801B5524->unk8.word;
    *word = 0x80000000;
    D_801B5514->unk74 = D_801B5514->unk70;
    word = (s32 *)D_801B4FA8[1];
    value = word[7];
    D_801B5528 = D_801B5514->unk90 = (D_801B5528_Struct *)((u8 *)word + value);
    dst = (s32 *)D_801B55B8;
    word = (s32 *)D_801B5538;
    value = -1;
    // Both byte lists are filled a word at a time. The match needs i to count bytes.
    for (i = 0; i < D_801B55B8_COUNT; i += sizeof(s32)) {
        *(s32 *)((u8 *)word + i) = *(s32 *)((u8 *)dst + i) = value;
    }
    D_801B5538[0] = 0;
    D_801B551C->unk18 = 1;
    // unk40 and unk14 are cleared through word because a direct store doesn't match.
    word = &D_801B551C->unk40.word;
    *word = 0;
    D_801B551C->unk0 = -0x8000;
    D_801B551C->unk2 = 0;
    D_801B551C->unk1A = 0;
    D_801B5524->unkC = 0x04000080;
    D_801B551C->unk38 = 8;
    word = &D_801B551C->unk14.word;
    *word = 0;
    D_801B551C->unk3A = 0;
    D_801B63F4 = 0;
    D_801B63F5 = 0xFF;
    D_801B5510->unk45 = 0;
    D_801B5514->unkA2 = 0;
    D_801B551C->unk168[2] = 0;
    D_801B551C->unk168[1] = 0;
    D_801B551C->unk168[0] = 0;
    // Indexing word here makes the compiler clear the array backwards.
    word = (s32 *)D_801B5EB8;
    for (i = 0; i < D_801B5EB8_COUNT / 2; i++) {
        *word++ = 0;
    }
    // Indexing D_801B5528 or walking it with a struct pointer doesn't match.
    word = D_801B5528->unk0;
    for (i = 0; i < D_801B551C->unk38; i++) {
        *word = 0;
        word += sizeof(D_801B5528_Struct) / sizeof(s32);
    }
    func_80190FB4(0);
    D_801B5528->unk12 = 0;
    func_801A0750();
    // The match needs word for unk84 here, so its rows are indexed by hand.
    word = D_801B551C->unk84[0];
    unkD8 = D_801B551C->unkD8;
    unk120 = D_801B551C->unk120;
    for (i = 0; i < D_800EF2D0_COUNT; i++) {
        slot = &D_800EF2D0[i];
        D_801B551C->unk60[i] = slot;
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
    D_801B5528->unk0[0] = D_801B5514->unk94;
}

void func_801A051C(void) {
    D_801B5524->unk0 = 1;
    func_801A02F0();
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A0548);

void func_801A0658(void) {
    s32 count = D_801B551C->unk1A;

    if (count > 0) {
        D_801B551C->unk1A = count - 1;
        return;
    }
    func_801A0730();
    if (D_801B5514->unk70 != 0) {
        D_801B5514->unk74 = 0;
        D_801B5514->unk70 = 0;
    }
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A06BC);

static void func_801A0730(void) {
    s32 *unk8 = &D_801B5524->unk8.word; // a D_801B5524_Struct pointer local here doesn't match, only a pointer to this field does

    *unk8 = 0;
    D_801B5524->unk0 = 0;
    D_801B551C->unk1A = 0;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A0750);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A085C);

void func_801A0A54(void) {
    D_801B5510->unk3E = (D_801B5510->unk4A >> 9) << 7;
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A0A80);

void func_801A0B7C(void) {
    if (func_801911DC(D_801B552C[1]) == D_801B5514->unk90) {
        func_801A0A80();
    } else {
        D_801B5510->unk3E = 0x80;
    }
}

void func_801A0BE0(void) {
}

void func_801A0BE8(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
        D_801B552C += 2;
    } else {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
    }
}

void func_801A0C40(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_8000) {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
    } else {
        D_801B552C += 2;
    }
}

void func_801A0C98(void) {
    D_801B552C += 2;
}

void func_801A0CB0(void) {
    if (D_801B5514->unk0 & D_801B5514_STRUCT_UNK0_FLAG_2000) {
        D_801B552C += 2;
    } else {
        // The offset is in bytes.
        D_801B552C = (s16 *)((u8 *)D_801B552C + D_801B552C[1]);
    }
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A0D08);

void func_801A0D7C(void) {
    s32 value = D_801B552C[1];

    value *= D_801B551C->unkCC[D_801B5528->unk1B];
    D_801B552C += 2;
    D_801B5510->unk3E = value << 7;
}

void func_801A0DCC(void) {
    D_801B550C->unkF0.word = D_801B5528->unkB8[3].word;
    func_80191638();
    D_801B552C++;
}

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A0E10);

INCLUDE_ASM("asm/ovl/effect_205/nonmatchings/effect_205", func_801A1000);
