// SPDX-License-Identifier: GPL-3.0-or-later
#include "dancer.h"
void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
int FVjoyButtonPressed(JOY *, int);
LO *PaloFindDancerAnim(DANCER *dancer, s32 oid);
void PlayDancerAnim(DANCER *dancer, void *animation, unsigned flags);
}

/* Plays one step of the dancer's move for a button; button -1 takes the move whose button is pressed. An object id replaces the
   animation of the move's first step. */
extern "C" void PlayDancerMove(DANCER *dancer, int button, int oid, int stepIndex)
{
    for (int index = 0; index < dancer->cmove; index++) {
        DANCERMOVE *move = &dancer->amove[index];
        if (button == -1 && FVjoyButtonPressed(dancer->pjoy, move->btn)) {
        } else if (move->btn != button) {
            continue;
        }
        if (oid != -1) {
            void *animation = PaloFindDancerAnim(dancer, oid);
            if (animation) move->astep[0].paseg = animation;
        }
        SetXfKind(dancer, dancer->pxfLinear, 2);
        SetXfKind(dancer, dancer->pxfAngular, 2);
        PlayDancerAnim(dancer, move->astep[stepIndex].paseg, move->astep[stepIndex].grfAnim);
        return;
    }
}
