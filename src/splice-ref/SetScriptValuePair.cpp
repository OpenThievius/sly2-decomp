#include "sly2.h"
struct SLOTHEAP;
extern "C" void *PvAllocSlotheapImpl(SLOTHEAP *); /* before crefboxes.h, which declares it without C linkage */
#include "crefboxes.h"
#include "lm.h"

struct LMBOX {
    LM range;
    s32 cref;
};

extern SLOTHEAP B_004521D0;

// Makes the value a copy of a range, in a counted box, and drops what it held.
extern "C" CRef *SetScriptValuePair(CRef *self, LM *range)
{
    self->Decref();
    self->m_tagk = TAGK_Lm;
    LMBOX *box = (LMBOX *)PvAllocSlotheapImpl(&B_004521D0);
    box->cref = 0;
    self->m_tag.m_plm = &box->range;
    box->cref++;
    *self->m_tag.m_plm = *range;
    return self;
}
