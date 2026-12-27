// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lsg.h"
#include "clip_api.h"
#include "geom_api.h"
struct GEOM;
extern "C" {

// Clips the edge against each object in turn and merges the segments; returns their count.
int ClsgClipEdgeToObjects(QW pos0, QW pos1, int cgeom, GEOM **apgeom, int clsgMax, LSG *alsg)
{
    int clsg = 0;
    for (int igeom = 0; igeom < cgeom; igeom++) {
        LSG *alsgNew = alsg + clsg;
        int clsgNew = ClsgClipEdgeToObject(apgeom[igeom], pos0, pos1, clsgMax - clsg, alsgNew);
        if (clsgNew)
            clsg = ClsgMergeAlsg(clsg, alsg, clsgNew, alsgNew, clsgMax, alsg, 0);
    }
    return clsg;
}
}
