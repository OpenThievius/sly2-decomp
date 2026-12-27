/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Declarations of functions that several sources call. */
#ifndef SLY2_JP_STEPZAP_API_H
#define SLY2_JP_STEPZAP_API_H

struct GEOM;
struct LO;

extern "C" {
void RemoveSafePointsOfLo(void *sw, LO *lo, GEOM *geom);
}

#endif
