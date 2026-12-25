#include "sly2.h"
struct SLOTHEAP;
extern "C" void *PvAllocSlotheapImpl(SLOTHEAP *); /* before crefboxes.h, which declares it without C linkage */
#include "crefboxes.h"

extern SLOTHEAP B_00452188;

// ConstructScriptValueVector for a vector passed by value.
extern "C" CRef *ConstructScriptValueVectorByValue(CRef *self, QW vector)
{
    self->m_tagk = TAGK_Vector;
    VECTORBOX *box = (VECTORBOX *)PvAllocSlotheapImpl(&B_00452188);
    box->cref = 0;
    self->m_tag.m_pvector = &box->vector;
    box->cref++;
    *(QW *)self->m_tag.m_pvector = vector;
    return self;
}
