/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "crefboxes.h"

extern struct SLOTHEAP g_slotheapMatrixBox;

// Makes a new value that holds a copy of a matrix, in a counted box.
CRef *ConstructScriptValueMatrix(CRef *self, struct MATRIX4 *matrix) {
    struct MATRIXBOX *box;

    self->m_tagk = TAGK_Matrix;
    box = PvAllocSlotheapImpl(&g_slotheapMatrixBox);
    box->cref = 0;
    self->m_tag.m_pmatrix = &box->matrix;
    box->cref += 1;
    *self->m_tag.m_pmatrix = *matrix;
    return self;
}
