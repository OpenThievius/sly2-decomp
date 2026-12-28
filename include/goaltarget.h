/* SPDX-License-Identifier: GPL-3.0-or-later */
/* GOALTARGET, a place to go to or stand at (0x20 bytes): a guard's goals (goals.h) and the targets of a PZLINK (pathzone.h).
   func_001C1EC0 resolves one to a position (the curve's closest point to a given position, else the object's world position,
   else pos); func_001C1F28 takes the middle of its curve instead; func_002562A8 initializes one. C and C++. */
#ifndef SLY2_GOALTARGET_H
#define SLY2_GOALTARGET_H
#include "types.h"

struct GOALTARGET {
    /* 0x0 */ void *pcrv;   /* func_001C1EC0 (the curve it searches, when set); func_0017D8A8 clears it */
    /* 0x4 */ void *plo;    /* func_001C1EC0 (its object's world position, when no curve) */
    u8 unknown_0x8[0x8];
    /* 0x10 */ QW pos;      /* func_001C1EC0 (a fixed position); SetSearchState, func_0017C928 fill it */
};

#ifdef __cplusplus
struct LO;
extern "C" {
QW func_001C1EC0(struct GOALTARGET *target, QW pos);
/* whether lo is within range, in the xy plane, of the target; always true for an object of class 0x40 */
int func_001C1FA0(struct GOALTARGET *target, struct LO *lo, float range);
}
#endif

#endif
