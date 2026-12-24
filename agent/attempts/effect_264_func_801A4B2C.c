/**
 * Matches, but only with the volatile store at the end (without it gcc addresses the byte from block) and with
 * word stores through casts over pairs of halfword fields. A plain form would need word members in unions in
 * func_800BB1B4_arg1 (include/battle/bc_object11.h), which every effect overlay and several battle files use.
 * It belongs in effect_264.c.
 */
// For src/, put these fields in D_801DBD38_Struct_UnkBC_Struct (effect_264.h) and a byte member at
// 0x01 in the unk0 union of struct EffectAttachment_unk00C (battle.h), then drop these two types.
typedef struct {
    /** 0x00 */ u32 word;
    /** 0x04 */ u8 pad4[0x4];
} func_801A4B2C_unk20;

typedef struct {
    /** 0x00 */ u16 unk0;
    /** 0x02 */ u16 unk2;
    /** 0x04 */ u8 pad4[0x8];
    /** 0x0C */ BattleEffectSlot *unkC;
    /** 0x10 */ D_801DBD38_Struct_UnkBC_Struct_Unk10 unk10;
    /** 0x1C */ u8 pad1C[0x4];
    /** 0x20 */ func_801A4B2C_unk20 unk20;
    /** 0x28 */ u8 pad28[0x8];
    /** 0x30 */ EffectMesh unk30;
    /** 0x40 */ func_800BB1B4_arg1 unk40;
    /** 0x6C */ u8 pad6C[0xC];
    /** 0x78 */ u32 unk78;
    /** 0x7C */ u8 pad7C[0x4];
} func_801A4B2C_block;

static void *func_801A1604(s32 arg0);
void func_801A4CEC(func_801A4B2C_block *arg0);

func_801A4B2C_block *func_801A4B2C(BattleEffectSlot *arg0) {
    func_801A4B2C_block *block = func_801A1604(sizeof(func_801A4B2C_block));
    func_801A4B2C_unk20 *state;
    func_800BB1B4_arg1 *entry;

    block->unkC = arg0;
    func_801A4CEC(block);
    entry = &block->unk40;
    state = &block->unk20;
    // unk14 and unk16, and unk18 and unk1A, are each set with one word store; the casts are needed for the match.
    *(s32 *)&block->unk40.unk14 = 0;
    *(s32 *)&block->unk40.unk18 = (208 << 16) | 320;
    block->unk78 = arg0->unk028.word;
    entry->unk1C.word = block->unk78;
    entry->unk20 = arg0->unk07C;
    entry->unk24 = 0;
    *(s32 *)&entry->unk28 = 0;
    entry->unk10 = -1;
    block->unk0 = 0;
    block->unk2 = 0;
    ((volatile u8 *)state)[1] = 0;
    return block;
}
