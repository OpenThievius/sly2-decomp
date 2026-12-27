/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "step.h"
#include "phys.h"
#include "sly2.h"
#include "sw.h"
#include "pathzone.h"
#include "link.h"
extern SW B_003DD490;
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
QW func_001C1EC0(void *, QW);
PATHZONE *PpathzoneFindPos(QW, int);
int CpzlinkFindPath(void *, void *, QW, int, int, PZLINK **);
int FFindPathzoneClosestPoint(PATHZONE *, QW, QW *, int);
}
void func_0017D8A8(GOALGOTO *goal)
{
    goal->cpzlink = 0;
    goal->targetResolved = goal->target;
    if (goal->fStraight)
        return;
    QW posGuard = PosLoWorld(goal->pstep);
    QW posTarget = func_001C1EC0(&goal->target, posGuard);
    PHYS *pphys = goal->pstep->pphys;
    LINK *plink = pphys ? pphys->plink : 0;
    PATHZONE *zoneGuard = plink ? plink->zone : 0;
    PATHZONE *zoneTarget = PpathzoneFindPos(posTarget, 0);
    int fStay = 0;
    if (zoneTarget == 0) {
        fStay = 1;
    } else if (zoneTarget != zoneGuard) {
        int count;
        if ((goal->cpzlink = CpzlinkFindPath(B_003DD490.ppzgraph, goal->pstep, posTarget, 1, 1, goal->apzlink)) <= 0) {
            if (goal->fLink == 0) {
                fStay = 1;
            } else {
                count = CpzlinkFindPath(B_003DD490.ppzgraph, goal->pstep, posTarget, 0, 1, goal->apzlink);
                goal->cpzlink = count;
                if (count == 0) {
                    fStay = 1;
                } else {
                    PATHZONE *zoneNear;
                    if (goal->apzlink[0] == 0) {
                        goal->cpzlink = 0;
                        zoneNear = zoneGuard;
                    } else {
                        zoneNear = goal->apzlink[count - 1]->ppathzoneB;
                    }
                    goal->targetResolved.pcrv = 0;
                    goal->targetResolved.plo = 0;
                    FFindPathzoneClosestPoint(zoneNear, posTarget, &goal->targetResolved.pos, 1);
                }
            }
        }
    }
    if (fStay) {
        goal->targetResolved.pos = posGuard;
        goal->targetResolved.plo = 0;
        goal->targetResolved.pcrv = 0;
    }
}
