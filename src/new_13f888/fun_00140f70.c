/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "jtview.h"

struct JTZAP;
int bevy_player_p7_damage_1a23c0(struct JTZAP *pzap);

void func_00140F70(struct JTVIEW *pjt) {
    bevy_player_p7_damage_1a23c0((struct JTZAP *)pjt->zap);
}
