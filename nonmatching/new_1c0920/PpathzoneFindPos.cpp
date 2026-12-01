// SPDX-License-Identifier: GPL-3.0-or-later
// PpathzoneFindPos 0x1C0D70: walk the pathzone graph's plane tree to the pathzone that holds a position.
#include "sly2.h"
#include "sw.h"
#include "pathzone.h"
#include "vu0class.h"
#include "ps2inline.h"

extern SW B_003DD490;

extern "C" PATHZONE *PpathzoneFindPos(QW pos, s32 fAllowDefault)
{
    PZGRAPH *graph = B_003DD490.ppzgraph;
    if (graph == 0)
    {
        return 0;
    }
    PZENTRY *entry = graph->aent;
    PZENTRY *firstEntry = entry;
    PZENTRY *endEntry = entry + graph->cent;
    PATHZONE **zones = graph->appathzone;
    while (entry != endEntry)
    {
        QW plane = *entry->ppos;
        s32 side = LaneX(PlaneDistance(plane, pos)) > 0.0f ? 1 : 0;
        u16 *links = (u16 *)((char *)entry + 4);
        u16 next = links[side];
        if (next & 0x8000)
        {
            return zones[next & 0x7FFF];
        }
        entry = firstEntry + next;
    }
    if (fAllowDefault != 0 || graph->cpathzone == 0)
    {
        return (PATHZONE *)B_003DD490.ploPathzoneDefault;
    }
    return 0;
}
