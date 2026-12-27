// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"

#define MOVE_STEPS 3

struct LO;
extern "C" LO *PaloFindDancerAnim(DANCER *dancer, s32 oid);

/* Finds the animations of the dancer's moves by their object ids. */
void ResolveDancerMoves(DANCER *dancer)
{
    for (int moveIndex = 0; moveIndex < dancer->cmove; moveIndex++) {
        DANCERMOVE *move = &dancer->amove[moveIndex];
        for (int stepIndex = 0; stepIndex < MOVE_STEPS; stepIndex++) {
            int oid = move->astep[stepIndex].oid;
            if (oid != -1)
                move->astep[stepIndex].paseg = PaloFindDancerAnim(dancer, oid);
        }
    }
}
