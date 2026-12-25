#include "sly2.h"
struct SLOTHEAP;
extern "C" void *PvAllocSlotheapImpl(SLOTHEAP *); /* before crefboxes.h, which declares it without C linkage */
#include "crefboxes.h"

// The three numbers of a smoothing block (what GSmooth takes), copied as one value.
struct SmoothingBlock {
    f32 parameters[3];
};
struct SmoothingBox {
    SmoothingBlock block;
    s32 cref;
};

extern SLOTHEAP B_004521E8;

// Makes the value a copy of a smoothing block, in a counted box, and drops what it held.
extern "C" CRef *SetScriptValueTriple(CRef *self, SmoothingBlock *block)
{
    self->Decref();
    self->m_tagk = TAGK_Smp;
    SmoothingBox *box = (SmoothingBox *)PvAllocSlotheapImpl(&B_004521E8);
    box->cref = 0;
    self->m_tag.m_psmp = (SMP *)&box->block;
    box->cref++;
    *(SmoothingBlock *)self->m_tag.m_psmp = *block;
    return self;
}
