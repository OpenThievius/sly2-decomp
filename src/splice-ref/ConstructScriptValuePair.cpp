#include "sly2.h"
struct SLOTHEAP;
#include "crefboxes.h"
#include "lm.h"

extern SLOTHEAP g_slotheapLmBox;

// Makes a new value that holds a copy of a range, in a counted box.
extern "C" CRef *ConstructScriptValuePair(CRef *self, LM *range)
{
    self->m_tagk = TAGK_Lm;
    LMBOX *box = (LMBOX *)PvAllocSlotheapImpl(&g_slotheapLmBox);
    box->cref = 0;
    self->m_tag.m_plm = &box->lm;
    box->cref++;
    *self->m_tag.m_plm = *range;
    return self;
}
