/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The two script-heap node types PsidebagNew and PvarbNew allocate from their slot heaps (g_slotheapSidebag, g_slotheapVarb): a GNODE (reference
   count, pool links, generation: include/gcnode.h) first. A sidebag holds its first varb at 0x8 (PsidebagNew clears it); a varb holds
   a CRef at 0xC (PvarbNew sets its tag to TAGK_Nil) and the next varb at 0x14 (PvarbNew clears it; VarbPtr_Assign destroys it). C and C++. */
#ifndef SLY2_SIDEBAG_H
#define SLY2_SIDEBAG_H
#include "cref.h"
#include "gcnode.h"

struct VARB;

struct SIDEBAG {
    GNODE node;
    struct VARB *pvarb;
};

struct VARB {
    GNODE node;
    /* 0x8 */ u32 symid;      /* the binding's symbol: CFrame_RefAddBinding stores it, func_0012B0E8 copies it (guess: its readers are the frame lookups) */
    CRef ref;
    struct VARB *pvarbNext;
};

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void VarbPtr_Assign(VARB **ppvarb, VARB *pvarb);
void VarbPtr_Destructor(VARB **ppvarb, int grf);
void RelinkSidebagNode(SIDEBAG *psidebag); /* moves it to the head of the list g_psidebagRoot */
}
#endif

#endif
