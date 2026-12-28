// SPDX-License-Identifier: GPL-3.0-or-later
#include "guard.h"
#include "sma.h"
#include "diranim.h"

/* the ASEGA an animation reference's instance plays */
extern "C" {
ASEGA *PasegaFromAnimref(ANIMREF *pref) {
    switch (pref->kind) {
    case 0: return (ASEGA *)pref->pinst;
    case 1: return ((SMA *)pref->pinst)->pasega;
    case 2: return ((JUMPER *)pref->pinst)->pasega;
    case 3: return ((DIRANIM *)pref->pinst)->pasega;
    }
    return 0;
}
}
