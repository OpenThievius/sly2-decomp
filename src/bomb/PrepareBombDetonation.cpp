// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bomb.h"
#include "matrix3q.h"
#include "vu0inline.h"

extern "C" {
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
MATRIX3Q BuildRotateVectorsMatrix(QW, QW);
MATRIX4 *PmatLoWorld(LO *plo);
extern QW g_2a2dc0;
}

#define DETONATE_ROWS ((MATRIX3Q *)pbomb->field_0x190)

extern "C" void PrepareBombDetonation(BOMB *pbomb, QW pos, QW up)
{
    if (pbomb->field_0x174 != 0)
        return;
    pbomb->pos180 = pos;
    pbomb->field_0x174 = 1;
    pbomb->field_0x1C0 = pbomb->GetVelocityVec();
    pbomb->field_0x1D0 = pbomb->Slot34();
    QW from;
    switch (pbomb->field_0x170) {
    case 0:
        from = PmatLoWorld(pbomb)->row[2];
        goto rotate;
    case 1: {
        MATRIX3Q built = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(pbomb->field_0x1C0, g_2a2dc0);
        *DETONATE_ROWS = built;
        break;
    }
    case 2:
        from = PmatLoWorld(pbomb)->row[0];
    rotate: {
        MATRIX3Q built = BuildRotateVectorsMatrix(from, up);
        const MATRIX3Q *pmat = (const MATRIX3Q *)PmatLoWorld(pbomb);
        MATRIX3Q product, copy;
        copy.row[0] = product.row[0] = TransformVectorRowsFirst(pmat->row[0], built.row[0], built.row[1], built.row[2]);
        copy.row[1] = product.row[1] = TransformVectorRowsFirst(pmat->row[1], built.row[0], built.row[1], built.row[2]);
        product.row[2] = copy.row[2] = TransformVectorRowsFirst(pmat->row[2], built.row[0], built.row[1], built.row[2]);
        *DETONATE_ROWS = product;
        break;
    }
    case 3: {
        const MATRIX3Q *pmat = (const MATRIX3Q *)PmatLoWorld(pbomb);
        DETONATE_ROWS->row[0] = pmat->row[0];
        DETONATE_ROWS->row[1] = pmat->row[1];
        DETONATE_ROWS->row[2] = pmat->row[2];
        break;
    }
    }
}
