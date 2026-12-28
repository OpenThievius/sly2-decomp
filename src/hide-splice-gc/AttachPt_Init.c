/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct XFM;

void InitXfm(struct XFM *pxfm);
void bevy_player_p6_182c70(struct MEMBER *);

void AttachPt_Init(struct ATTACHPT *attach) {
    InitXfm((struct XFM *)attach);
    bevy_player_p6_182c70(&attach->member);
    attach->member.field_0x10 = 1;
    attach->field_0x110 = 200.0f;
    attach->member.field_0x1C = 0;
}
