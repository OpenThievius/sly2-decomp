// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"

#define MOVE_STEPS 3

extern "C" void *PaloFindDancerAnim(DANCER *, int);

/* Finds the animations of the dancer's moves by their object ids. */
void ResolveDancerMoves(DANCER *dancer)
{
    for (int moveIndex = 0; moveIndex < dancer->cmove; moveIndex++) {
        // retail walks a bare pointer to each step's paseg; its oid is the word before
        void **animation = &dancer->amove[moveIndex].astep[0].paseg;
        for (int stepIndex = 0; stepIndex < MOVE_STEPS; stepIndex++) {
            int oid = ((int *)animation)[-1];
            if (oid != -1)
                *animation = PaloFindDancerAnim(dancer, oid);
            animation += sizeof(DANCERSTEP) / sizeof(void *);
        }
    }
}
