/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_GEOM_API_H
#define SLY2_GEOM_API_H
#include "types.h"

struct GEOM;
struct LSG;

extern "C" {
int ClsgClipEdgeToObject(GEOM *pgeom, QW posA, QW posB, int clsgMax, LSG *alsg);
int ClsgClipEdgeToObjectPruned(GEOM *pgeom, void *pbsp, QW posA, QW posB, int clsgMax, LSG *alsg);
}

#endif
