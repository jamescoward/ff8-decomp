/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * A model of the battle, drawn once more for the picture between two of the game's (port/runtime/smooth.c). The build
 * includes this in its copy of src/battle/bc_object11.c (port/config/patches.txt), where the game's own function gets the
 * name port_model_draw, and the one that draws a fighter's shadow port_shadow_draw.
 *
 * Ours is drawn first. What the function leaves behind, in the scratchpad and in the GTE, is then the same as without it.
 */
#ifndef PORT_SMOOTH_H
#define PORT_SMOOTH_H

s32 port_model_draw(struct EffectMesh *mesh, func_800BB1B4_arg1 *how, u32 *ot, s32 shift, s32 packets);

s32 func_800BB1B4(struct EffectMesh *mesh, func_800BB1B4_arg1 *how, u32 *ot, s32 shift, s32 packets) {
    PortSmoothCall call;
    PortSmoothAgain again;
    const u16 left = how->unk14, width = how->unk18;
    s32 end;

    if (left == 0 && width == 320) { /* polygons that are wholly outside of these columns are left out */
        how->unk14 = -port_wide_beside;
        how->unk18 = width + 2 * port_wide_beside;
    }
    call.skeleton = mesh->skeleton;
    call.parts = mesh->parts;
    call.joints = &mesh->skeleton->joints[0].mtx;
    call.stride = sizeof(EffectJoint);
    call.count = mesh->skeleton->count;
    call.entry = ot - D_800FA5E8->unk0000;
    if (port_smooth_model(&call, &again)) {
        const s32 room = how->unk10, drawn = FUNC_800BB3F8_DRAWN; /* a count of polygons */
        how->unk10 = (s32)again.end;
        port_smooth_model_done(&call, &again, (void *)port_model_draw(mesh, how, (u32 *)again.ot, shift, (s32)again.packets));
        how->unk10 = room;
        FUNC_800BB3F8_DRAWN = drawn;
    }
    end = port_model_draw(mesh, how, ot, shift, packets);
    port_smooth_model_drawn(&again, (void *)packets, (void *)end);
    how->unk14 = left;
    how->unk18 = width;
    return end;
}

s32 port_shadow_draw(BattleEffectSlot *slot, u32 *ot, s32 mode, s32 packets);

s32 func_800BC060(BattleEffectSlot *slot, u32 *ot, s32 mode, s32 packets) {
    const s32 catches = port_smooth_shadow_begin();
    const s32 end = port_shadow_draw(slot, ot, mode, packets);
    port_smooth_shadow(slot - D_800EF2D0, slot->mtx.t, (void *)packets, (void *)end, catches);
    port_wide_fighter(slot - D_800EF2D0, slot->mtx.t);
    return end;
}

#endif
