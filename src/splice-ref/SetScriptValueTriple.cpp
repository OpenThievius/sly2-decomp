#include "sly2.h"
struct SLOTHEAP;
extern "C" void *PvAllocSlotheapImpl(SLOTHEAP *); /* before crefboxes.h, which declares it without C linkage */
#include "crefboxes.h"

extern SLOTHEAP B_004521E8;

// Makes the value a copy of a smoothing block (SMP), in a counted box, and drops what it held.
extern "C" CRef *SetScriptValueTriple(CRef *self, SMP *smoothing)
{
    self->Decref();
    self->m_tagk = TAGK_Smp;
    SMPBOX *box = (SMPBOX *)PvAllocSlotheapImpl(&B_004521E8);
    box->cref = 0;
    self->m_tag.m_psmp = &box->smp;
    box->cref++;
    *self->m_tag.m_psmp = *smoothing;
    return self;
}
