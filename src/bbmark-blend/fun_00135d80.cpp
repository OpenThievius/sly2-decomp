// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
#include "sly2.h"
struct JTZAP;
struct JMP;
struct ATTACH;
extern "C" void *PasegAttachBase(ATTACH *attach, int *secondary);
extern "C" void *bevy_player_p7_damage_1a23f8(JTZAP *pzap, int *out);
extern "C" void *PasegJmpBase(JMP *pjmp, int *pgrf);
extern "C" void SetStepHullPart(STEP *pstep, GEOM *pgeomSource, int fRecompute);
void SetBentleyAnimBase(BENTLEY *pbentley)
{
    int fRecompute = 0;
    void *pasegBase;
    int state = pbentley->state;
    switch (state) {
    case 3: pasegBase = PasegAttachBase((ATTACH *)pbentley->PvAttach(), &fRecompute); break;
    case 4: pasegBase = bevy_player_p7_damage_1a23f8((JTZAP *)pbentley->PvZap(), &fRecompute); break;
    case 2: pasegBase = PasegJmpBase((JMP *)pbentley->PvJmp(), &fRecompute); break;
    default: pasegBase = 0;
    }
    if (!pasegBase) pasegBase = pbentley->pasegDefault;
    SetStepHullPart(pbentley, (GEOM *)pasegBase, fRecompute);
}
