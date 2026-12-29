// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "so.h"
#include "oxa.h"
#include "sly2.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
/* SO::Slot49 takes an int; it is called here without one, through a view of the object's table */
struct VTSLOT49 { u8 unknown_0x0[0x188]; short delta; void (*fn)(void *); };
struct SOVIEW { u8 unknown_0x0[0xC]; VTSLOT49 *vptr; };
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
struct LO;
void RemoveAloHierarchy(LO *plo);
void RemoveAloFromRenderTree(SO *pso);
#ifdef __mips__
extern char g_sw_dlOxaWorld[];
#else
#define g_sw_dlOxaWorld ((char *)&g_sw.dlOxaWorld)
#endif
}
extern "C" void RemoveSoHierarchy(SO *palo)
{
    CListWalk walk(&palo->dlChild);
    RemoveAloHierarchy(palo);
    RemoveAloFromRenderTree(palo);
    for (LO *plo = (LO *)palo->dlChild.head; plo != palo->ploChildEnd; plo = plo->ploNext)
        plo->RemoveAloHierarchy();
    if (palo->poxa != 0) {
        if (palo->poxa->owner == palo) {
            VTSLOT49 *vt = ((SOVIEW *)palo)->vptr;
            vt->fn((char *)palo + vt->delta);
            RemoveDlEntry((DL *)g_sw_dlOxaWorld, palo->poxa);
        }
    }
}
