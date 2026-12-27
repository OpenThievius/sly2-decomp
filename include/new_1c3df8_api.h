/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_NEW_1C3DF8_API_H
#define SLY2_NEW_1C3DF8_API_H
#include "types.h"

struct GEOM;
struct JOY;

extern "C" {
int FFilterDprizeObjects(void *psensor, GEOM *pgeom);
s32 FVjoyButtonHeld(struct JOY *pjoy, u32 grfbtn);
}

#endif
