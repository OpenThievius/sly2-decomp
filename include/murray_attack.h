/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The choice between the two sides of a pair of Murray's attacks, for StartMurrayAttackA and StartMurrayAttackB. C++ only. */
#ifndef SLY2_MURRAY_ATTACK_H
#define SLY2_MURRAY_ATTACK_H
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "murray.h"
#include "asega.h"

struct LO;
extern "C" QW PosLoWorld(LO *plo);
extern "C" QW bevy_camera_follow_track_heading_weight(void *, void *, QW);

/* Returns attackFirst or the attack after it: the other one of the attack now playing, or else the one on the side of the focused
   guard. */
static inline int ChooseMurrayAttack(MURRAY *pmurray, int attackFirst)
{
    ASEGA *pasega = pmurray->field_0x190C;
    if (pasega != 0) {
        void *paseg = pasega->paseg;
        if (paseg == pmurray->apasegAttack[0] || paseg == pmurray->apasegAttack[2])
            return attackFirst + 1;
        return attackFirst;
    }
    void *pguard = (void *)pmurray->field_0x10DC;
    if (pguard != 0) {
        QW posGuard = PosLoWorld((LO *)pguard);
        QW posMurray = PosLoWorld((LO *)pmurray);
        QW dposGuard = VectorSub(posGuard, posMurray);
        QW dposLocal = bevy_camera_follow_track_heading_weight(0, pmurray, dposGuard);
        float yLocal = LaneYInGeneralRegister(dposLocal);
        if (yLocal > 0.0f)
            return attackFirst;
        return attackFirst + 1;
    }
    return attackFirst + 1;
}
#endif
