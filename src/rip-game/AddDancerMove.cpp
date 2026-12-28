// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"

#define DANCER_MOVES_MAX 8U

/* Gives the dancer a move for a button: its three steps are the dance done right, a wrong press and a missed cue. */
extern "C" void AddDancerMove(DANCER *dancer, s32 button, s32 hitOid, s32 hitFlags, s32 wrongOid, s32 missedOid) {
    s32 moveCount = dancer->cmove;
    if ((u32)moveCount < DANCER_MOVES_MAX) {
        dancer->cmove = moveCount + 1;
        DANCERMOVE *move = &dancer->amove[moveCount];
        move->btn = button;
        move->astep[0].oid = hitOid;
        move->astep[0].grfAnim = hitFlags;
        move->astep[1].oid = wrongOid;
        move->astep[2].oid = missedOid;
        move->astep[1].grfAnim = 0;
        move->astep[2].grfAnim = 0;
    }
}
