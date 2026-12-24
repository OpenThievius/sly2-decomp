#include "dl.h"
#include "types.h"
#include "so.h"
#include "oxa.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
extern "C" void func_001A6178(SO *);
extern "C" void AddAloToRenderTree(SO *);
extern "C" int FFindDlEntry(void *, void *);
extern "C" void AppendDlEntry(void *, void *);
#ifdef __mips__
extern "C" char B_003E11AC;
#else
#define B_003E11AC (*(char *)&B_003DD490.dlOxaWorld)
#endif
struct VECTOR { float x, y, z, w; } __attribute__((aligned(16)));
/* slot 49 is SO's Slot49(int), but retail calls it here without an argument (as func_001F3E00 does): kept as the vtable call,
   through a view of the object */
struct VTSLOT49 { u8 unknown_0x0[0x188]; short delta; void (*fn)(void *); };
struct SOVIEW { u8 unknown_0x0[0xC]; VTSLOT49 *vptr; };

void func_001F3EA8(SO *self)
{
    CListWalk walk(&self->dlChild);
    func_001A6178(self);
    if ((self->grfso & (1UL << 35)) != 0) {
        int holderValue = self->grfSw;
        int isUntagged = !(holderValue & 1);
        if (isUntagged)
            holderValue = self->pgrfentry->grf;
        if ((holderValue & 8) != 0)
            AddAloToRenderTree(self);
    }
    LO *node = (LO *)self->dlChild.head;
    while (node != self->ploChildEnd) {
        node->Slot23();
        node = node->ploNext;
    }
    OXA *entry = self->poxa;
    if (entry != 0 && entry->owner == self) {
        char *list = &B_003E11AC;
        if (FFindDlEntry(list, entry) == 0)
            AppendDlEntry(list, self->poxa);
        VTSLOT49 *vt = ((SOVIEW *)self)->vptr;
        vt->fn((char *)self + vt->delta);
    }
}
