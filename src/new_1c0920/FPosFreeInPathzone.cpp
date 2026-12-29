// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pathzone.h"

extern "C" void *PcgtPointInCgQuick(void *, QW);
extern "C" int CobstacleFindPathzoneBox(PATHZONE *pathzone, PATHQUERY *pquery, QW posA, QW posB, int cobstacleMax, OBSTACLE **apobstacle);
extern "C" int FObstacleContainsPos(OBSTACLE *, QW);

extern "C" int FPosFreeInPathzone(PATHZONE *zone, QW pos, int unused)
{
    OBSTACLE *obstacles[128];
    if (!PcgtPointInCgQuick(&zone->cg, pos))
        return 0;
    int count = CobstacleFindPathzoneBox(zone, 0, pos, pos, 0x80, obstacles);
    for (int index = 0; index < count; index++) {
        if (FObstacleContainsPos(obstacles[index], pos))
            return 0;
    }
    return 1;
}
