/* SPDX-License-Identifier: GPL-3.0-or-later */
/* MoveAb: moves cb bytes, the two ranges may overlap (memmove). Retail copies the call's arguments the way an inline's by-value parameters
   are copied (InsertTargetCandidate, PostVehicleLoad). Ruled 2026-12-24 (docs/contributing/exceptions.md): this one inline, shared; sources
   that match with a plain memmove keep it. The name follows CopyAb. C++ only. */
#ifndef SLY2_MOVEAB_H
#define SLY2_MOVEAB_H
#ifdef __cplusplus
extern "C" void *memmove(void *, const void *, unsigned int);

static inline void MoveAb(void *pvDst, const void *pvSrc, unsigned int cb)
{
    memmove(pvDst, pvSrc, cb);
}
#endif
#endif
