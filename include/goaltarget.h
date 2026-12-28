/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GOALTARGET, a place to go to or stand at (0x20 bytes): a guard's goals (goals.h) and the targets of a PZLINK (pathzone.h).
   PosGoalTarget resolves one to a position (the curve's closest point to a given position, else the object's world position,
   else pos); PosPzlinkTarget takes the middle of its curve instead; ClearGoalTarget initializes one. C and C++. */
#ifndef SLY2_GOALTARGET_H
#define SLY2_GOALTARGET_H
#include "types.h"

struct GOALTARGET {
    /* 0x0 */ void *pcrv;   /* PosGoalTarget (the curve it searches, when set); GoalGoto_FindPath clears it */
    /* 0x4 */ void *plo;    /* PosGoalTarget (its object's world position, when no curve) */
    u8 unknown_0x8[0x8];
    /* 0x10 */ QW pos;      /* PosGoalTarget (a fixed position); SetSearchState, GoalGotoTarget_SetState fill it */
};

#ifdef __cplusplus
struct LO;
extern "C" {
QW PosGoalTarget(struct GOALTARGET *target, QW pos);
/* whether lo is within range, in the xy plane, of the target; always true for an object of class 0x40 */
int FGoalTargetInRange(struct GOALTARGET *target, struct LO *lo, float range);
}
#endif

#endif
