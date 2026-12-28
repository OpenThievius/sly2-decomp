/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SO_PO_API_H
#define SLY2_SO_PO_API_H

struct GEOM;

extern "C" {
void UpdateGeomShapeWorld(struct GEOM *pgeom);
}

#endif
