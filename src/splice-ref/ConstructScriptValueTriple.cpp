#include "sly2.h"
struct SLOTHEAP;
#include "crefboxes.h"

extern SLOTHEAP g_slotheapSmpBox;

// Makes a new value that holds a copy of a smoothing block (SMP), in a counted box.
extern "C" CRef *ConstructScriptValueTriple(CRef *self, SMP *smoothing)
{
    self->m_tagk = TAGK_Smp;
    SMPBOX *box = (SMPBOX *)PvAllocSlotheapImpl(&g_slotheapSmpBox);
    box->cref = 0;
    self->m_tag.m_psmp = &box->smp;
    box->cref++;
    *self->m_tag.m_psmp = *smoothing;
    return self;
}
