/* SPDX-License-Identifier: GPL-3.0-or-later */
/*
 * What the game's copies call for a battle on the lower screen of the 3DS (port/config/patches.txt), as port_mem.h has it
 * for the menus.
 */
#ifndef PORT_BATTLE_H
#define PORT_BATTLE_H

/* A battle's windows on the lower screen (port_touch_battle.h, touch.c). func_800D0FB0 calls the first when a battle's
 * windows begin, which calls the second, and func_800D0B24 the third at their end. The fourth says whether they go to the
 * lower screen. */
void port_battle_begin(void);
void port_battle_open(void);
void port_battle_close(int results_follow);
int port_battle_below(void);
/* Which windows those are: 1 for the layout that fills the lower screen (port_battle_layout.h), 0 for the game's own, where
 * they are in the original. */
int port_battle_layout(void);
/* The stylus on the windows, in the lower screen's own pixels: whether it is held since it came down there. */
int port_battle_stylus(int *x, int *y);
/* Which of the buttons below the windows do something now, and a button once after a tap on it: Back as PADRup (Triangle),
 * Next as PADRright (Circle), and the arrows, which are sides, as PADLleft and PADLright. */
void port_battle_can(int back, int next, int sides, int escape);
int port_battle_button(void);
/* What can be touched, for a program that plays the game (remote.c): the kind of window, for how many vblanks it has been
 * the same, and count areas of six numbers: what, which, x, y, width and height. */
void port_battle_sight(int kind, int steady, int count, const short *areas);
/* PADL2 and PADR2, which escape, while the button Escape is held. */
int port_battle_escape(void);
/* What the windows do about it (port_touch_battle.h). func_800D5E48 calls the first two around the update of each slot,
 * func_800D60F4 the next with what a slot has drawn, func_800CF630 the ones after that where the packets of each of its two
 * hands begin (2 is their end) and around drawing its list, and func_800D0760 the last when it puts a hand somewhere. */
void port_battle_update(int slot);
void port_battle_updated(void);
void port_battle_slot(int slot, void *from, void *to);
void port_battle_hand(int hand, void *at);
void port_battle_layers(unsigned int *ot);
void port_battle_drawn(void);
void port_battle_hand_put(int hand);
/* func_800DB280 is about to have it point at a target in the scene, not at a name. */
void port_battle_hand_scene(void);
/* What the battle has brought, on the lower screen: startBattleResults, updateResults, which gets PADRdown (Cross) after
 * a tap, and the end. port_battle_over keeps the fight's picture for the upper screen, when there will be such a screen. */
void port_battle_over(int won);
void port_results_open(void);
int port_results_touch(void);
void port_results_close(void);

#endif
