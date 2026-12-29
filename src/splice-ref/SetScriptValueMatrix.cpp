#include "sly2.h"
struct SLOTHEAP;
#include "crefboxes.h"

extern SLOTHEAP g_slotheapMatrixBox;

// Makes the value a copy of a matrix, in a counted box, and drops what it held.
CRef *SetScriptValueMatrix(CRef *self, MATRIX *matrix)
{
    self->Decref();
    self->m_tagk = TAGK_Matrix;
    MATRIXBOX *box = (MATRIXBOX *)PvAllocSlotheapImpl(&g_slotheapMatrixBox);
    box->cref = 0;
    self->m_tag.m_pmatrix = &box->matrix;
    box->cref++;
    *(MATRIX *)self->m_tag.m_pmatrix = *matrix;
    return self;
}
