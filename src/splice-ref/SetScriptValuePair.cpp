#include "sly2.h"
struct SLOTHEAP;
#include "crefboxes.h"
#include "lm.h"

extern SLOTHEAP g_slotheapLmBox;

// Makes the value a copy of a range, in a counted box, and drops what it held.
extern "C" CRef *SetScriptValuePair(CRef *self, LM *range)
{
    self->Decref();
    self->m_tagk = TAGK_Lm;
    LMBOX *box = (LMBOX *)PvAllocSlotheapImpl(&g_slotheapLmBox);
    box->cref = 0;
    self->m_tag.m_plm = &box->lm;
    box->cref++;
    *self->m_tag.m_plm = *range;
    return self;
}
