/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_SW_BUTTON_API_H
#define SLY2_SW_BUTTON_API_H

struct GEOM;
struct SO;

extern "C" {
void ExtractUniqueSosFromGeoms(int cgeom, GEOM **ageom, int *pcso, SO ***papso);
}

#endif
