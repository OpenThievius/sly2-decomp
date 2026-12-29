// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "pzo_hide.h"
extern "C" void InitCrv(CRV *crv);
extern "C" void bevy_player_p6_182c70(struct MEMBER *member);

extern "C" void AttachCrv_Init(ATTACHCRV *attach)
{
    InitCrv((CRV *)attach);
    bevy_player_p6_182c70(&attach->member);
    attach->field_0x1BC = 3;
}
