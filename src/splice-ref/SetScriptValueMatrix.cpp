#include "sly2.h"
struct SLOTHEAP;
extern "C" void *PvAllocSlotheapImpl(SLOTHEAP *); /* before crefboxes.h, which declares it without C linkage */
#include "crefboxes.h"
struct MATRIX { QW row[4]; };

extern SLOTHEAP B_004521A0;

// Makes the value a copy of a matrix, in a counted box, and drops what it held.
CRef *SetScriptValueMatrix(CRef *self, MATRIX *matrix)
{
    self->Decref();
    self->m_tagk = TAGK_Matrix;
    MATRIXBOX *box = (MATRIXBOX *)PvAllocSlotheapImpl(&B_004521A0);
    box->cref = 0;
    self->m_tag.m_pmatrix = &box->matrix;
    box->cref = box->cref + 1;
    *(MATRIX *)self->m_tag.m_pmatrix = *matrix;
    return self;
}
