// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bomb.h"
#include "matrix3q.h"
#include "vu0inline.h"

extern "C" {
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
MATRIX3Q BuildRotateVectorsMatrix(QW, QW);
QW *PmatLoWorld(void *);
extern QW g_2a2dc0;
}

#define SELF_ROWS ((MATRIX3Q *)self->field_0x190)

extern "C" void PrepareBombDetonation(BOMB *self, QW pos, QW up)
{
    if (self->field_0x174 != 0)
        return;
    self->pos180 = pos;
    self->field_0x174 = 1;
    self->field_0x1C0 = self->GetVelocityVec();
    self->field_0x1D0 = self->Slot34();
    QW from;
    switch (self->field_0x170) {
    case 0:
        from = PmatLoWorld(self)[2];
        goto rotate;
    case 1: {
        MATRIX3Q built = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(self->field_0x1C0, g_2a2dc0);
        *SELF_ROWS = built;
        break;
    }
    case 2:
        from = PmatLoWorld(self)[0];
    rotate: {
        MATRIX3Q built = BuildRotateVectorsMatrix(from, up);
        const MATRIX3Q *pmat = (const MATRIX3Q *)PmatLoWorld(self);
        MATRIX3Q product, copy;
        copy.row[0] = product.row[0] = TransformVectorRowsFirst(pmat->row[0], built.row[0], built.row[1], built.row[2]);
        copy.row[1] = product.row[1] = TransformVectorRowsFirst(pmat->row[1], built.row[0], built.row[1], built.row[2]);
        product.row[2] = copy.row[2] = TransformVectorRowsFirst(pmat->row[2], built.row[0], built.row[1], built.row[2]);
        *SELF_ROWS = product;
        break;
    }
    case 3: {
        const MATRIX3Q *pmat = (const MATRIX3Q *)PmatLoWorld(self);
        SELF_ROWS->row[0] = pmat->row[0];
        SELF_ROWS->row[1] = pmat->row[1];
        SELF_ROWS->row[2] = pmat->row[2];
        break;
    }
    }
}
