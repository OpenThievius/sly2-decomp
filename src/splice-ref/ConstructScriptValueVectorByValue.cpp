#include "sly2.h"
struct SLOTHEAP;
#include "crefboxes.h"

extern SLOTHEAP g_slotheapVectorBox;

// ConstructScriptValueVector for a vector passed by value.
extern "C" CRef *ConstructScriptValueVectorByValue(CRef *self, QW vector)
{
    self->m_tagk = TAGK_Vector;
    VECTORBOX *box = (VECTORBOX *)PvAllocSlotheapImpl(&g_slotheapVectorBox);
    box->cref = 0;
    self->m_tag.m_pvector = &box->vector;
    box->cref++;
    *(QW *)self->m_tag.m_pvector = vector;
    return self;
}
