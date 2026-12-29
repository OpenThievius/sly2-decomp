// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "pathzone.h"
#include "lsg.h"
extern "C" {
void *PcgtPointInCgQuick(void *, QW, int);
QW PosClosestOnCgt(CGF *pcgf, QW pos);
int CobstacleFindPathzoneBox(PATHZONE *pathzone, PATHQUERY *pquery, QW posA, QW posB, int cobstacleMax, OBSTACLE **apobstacle);
int FObstacleContainsPos(OBSTACLE *, QW);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
s32 ClsgClipEdgeToPathzone(struct PATHZONE *pzone, QW posStart, QW posEnd, s32 mode, void *plsg, s32 clsgMax);
void FindClosestPointOnSegment(QW pos, QW lineStart, QW lineEnd, QW *closestOut, float *parameterOut, float *distanceOut);
s32 FFindPathzoneClosestPoint(struct PATHZONE *pzone, QW pos, QW *pposOut, s32 arg3);
}
extern "C" float D_002A76DC;
/* Gives a position of the pathzone near pos: the closest point of its collision geometry, or, when an obstacle covers pos, one by that
   obstacle's outline. Returns 0 when no triangle of the geometry is found for pos. */
int FSnapPosToPathzone(PATHZONE *ppathzone, QW pos, QW *pposOut)
{
    OBSTACLE *apobstacle[128];
    VECTOR posPrev;
    VECTOR posNext;
    VECTOR posBest;
    LSG alsg[1];
    VECTOR posSeg;
    float distance;
    void *pcgt = PcgtPointInCgQuick(&ppathzone->cg, pos, 1);
    if (pcgt == 0)
        return 0;
    QW posClosest = PosClosestOnCgt((CGF *)pcgt, pos);
    int cobstacle = CobstacleFindPathzoneBox(ppathzone, 0, posClosest, posClosest, 0x80, apobstacle);
    OBSTACLE *pobstacle = 0;
    for (int iobstacle = 0; iobstacle < cobstacle; iobstacle++) {
        if (FObstacleContainsPos(apobstacle[iobstacle], pos)) {
            pobstacle = apobstacle[iobstacle];
            break;
        }
    }
    if (pobstacle == 0) {
        *pposOut = posClosest;
        return 1;
    }
    posBest.z = 0.0f;
    posBest.y = 0.0f;
    posBest.x = 0.0f;
    float distanceBest = D_002A76DC;
    *(QW *)&posPrev = ConvertAloPos(pobstacle, 0, pobstacle->apos[0]);
    posPrev.z = FloatFromWord(LaneWordZ(posClosest));
    for (int ipos = 1; ipos < pobstacle->ccv; ipos++) {
        *(QW *)&posNext = ConvertAloPos(pobstacle, 0, pobstacle->apos[ipos]);
        posNext.z = FloatFromWord(LaneWordZ(posClosest));
        int clsg = ClsgClipEdgeToPathzone(ppathzone, *(QW *)&posPrev, *(QW *)&posNext, 1, alsg, 2);
        for (int ilsg = 0; ilsg < clsg; ilsg++) {
            FindClosestPointOnSegment(posClosest, (&alsg[ilsg])->apos[0], alsg[ilsg].apos[1], (QW *)&posSeg, 0, &distance);
            if (distance < distanceBest) {
                distanceBest = distance;
                posBest = posSeg;
            }
        }
        posPrev = posNext;
    }
    FFindPathzoneClosestPoint(ppathzone, *(QW *)&posBest, pposOut, 0);
    return 1;
}
