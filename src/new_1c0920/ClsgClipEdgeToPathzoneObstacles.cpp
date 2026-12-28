/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "pathzone.h"
#include "lsg.h"
extern "C" s32 ClsgClipEdgeToPathzone(struct PATHZONE *pzone, QW posStart, QW posEnd, s32 mode, void *plsg, s32 clsgMax);
extern "C" int CobstacleFindPathzoneBox(PATHZONE *pathzone, PATHQUERY *pquery, QW posA, QW posB, int cobstacleMax, OBSTACLE **apobstacle);
extern "C" int ClsgMergeAlsg(int, LSG *, int, LSG *, int, LSG *, int);
extern "C" int ClsgClipEdgeToPathzoneObstacles(PATHZONE *ppathzone, QW pos1, QW pos2, int clsgMax, LSG *alsg)
{
    OBSTACLE *apobstacle[128];
    LSG alsgObstacle[2];
    int clsg = ClsgClipEdgeToPathzone(ppathzone, pos1, pos2, clsgMax, alsg, 2);
    if (clsg == 0)
        return 0;
    int cobstacle = CobstacleFindPathzoneBox(ppathzone, 0, pos1, pos2, 0x80, apobstacle);
    for (int iobstacle = 0; iobstacle < cobstacle; iobstacle++) {
        int clsgBlocked = ClsgClipEdgeToObstacle(apobstacle[iobstacle], pos1, pos2, 2, alsgObstacle);
        clsg = ClsgMergeAlsg(clsg, alsg, clsgBlocked, alsgObstacle, clsgMax, alsg, 1);
        if (clsg == 0)
            goto done;
    }
done:
    return clsg;
}
