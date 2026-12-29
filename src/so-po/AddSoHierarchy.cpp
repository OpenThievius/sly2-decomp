#include "dl.h"
#include "types.h"
#include "so.h"
#include "oxa.h"
#include "sly2.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
struct LO;
extern "C" void AddLoGrfEntry(LO *plo);
extern "C" void AddAloToRenderTree(SO *);
extern "C" int FFindDlEntry(DL *pdl, void *pv);
extern "C" void AppendDlEntry(DL *pdl, void *pv);
#ifdef __mips__
extern "C" DL g_sw_dlOxaWorld;
#else
#define g_sw_dlOxaWorld (g_sw.dlOxaWorld)
#endif
/* SO::Slot49 takes an int; it is called here without one (as by RemoveSoHierarchy), through a view of the object's table */
struct VTSLOT49 { u8 unknown_0x0[0x188]; short delta; void (*fn)(void *); };
struct SOVIEW { u8 unknown_0x0[0xC]; VTSLOT49 *vptr; };

extern "C" void AddSoHierarchy(SO *self)
{
    CListWalk walk(&self->dlChild);
    AddLoGrfEntry(self);
    if ((self->grfso & (1UL << 35)) != 0) {
        int grf = self->grfSw;
        int isEntry = !(grf & 1);
        if (isEntry)
            grf = self->pgrfentry->grf;
        if ((grf & 8) != 0)
            AddAloToRenderTree(self);
    }
    for (LO *plo = (LO *)self->dlChild.head; plo != self->ploChildEnd; plo = plo->ploNext)
        plo->Slot23();
    OXA *poxa = self->poxa;
    if (poxa != 0 && poxa->owner == self) {
        DL *list = &g_sw_dlOxaWorld;
        if (FFindDlEntry(list, poxa) == 0)
            AppendDlEntry(list, self->poxa);
        VTSLOT49 *vt = ((SOVIEW *)self)->vptr;
        vt->fn((char *)self + vt->delta);
    }
}
