/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The slot heaps of Splice's nodes, set up by every module's static initialiser (splicesizes.h): pairs, varbs, frames,
   procedures, sidebags and methods. */
#ifndef SLY2_SLOTHEAPS_H
#define SLY2_SLOTHEAPS_H
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif
extern struct SLOTHEAP B_004520A8, B_004520D0, B_004520F8, B_00452120, B_00452148, B_00452170;
#ifdef __cplusplus
}
#endif

/* util-alo/CreateSlotheapSwAlign_file.cpp: sets up a heap of cslot slots of cb bytes per block; takes a zeroed slot; returns a slot
   to its heap */
#ifdef __cplusplus
extern "C" {
#endif
struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *pslotheap, s32 cb, s32 cslot, s32 cbAlign);
char *PvAllocSlotheapImpl(struct SLOTHEAP *pslotheap);
void FreeSlotheapPv(struct SLOTHEAP *pslotheap, void *pv);
#ifdef __cplusplus
}
#endif

#endif
