// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "xf.h"
#include "vectorquad.h"
extern "C" QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
/* Reads the value of the transform's degree of freedom (XF::dof) out of a matrix; `result` is returned for a dof that has none. */
extern "C" QW GetXfDofValue(XF *pxf, MATRIX4 *pmat) {
    QW result; // steered: retail leaves the result register unset for a dof with no value; honest best 3
    VECTORQUAD frame;
    float y, x, z;
    switch (pxf->dof) {
    case 1: case 4: case 5: case 9: case 10:
        x = pmat->mat[3][0]; y = pmat->mat[3][1]; z = pmat->mat[3][2];
        goto build;
    case 0: case 15:
        break;
    case 6: case 7:
        result = DecomposeRotateMatrixEuler((MATRIX3 *)pmat);
        break;
    case 11:
        x = pmat->mat[1][0]; y = pmat->mat[2][0]; z = pmat->mat[2][1];
    build:
        frame.q = VectorFromFloats3(x, y, z);
        result = frame.q;
        break;
    case 12:
        y = pmat->mat[1][1]; x = pmat->mat[0][0]; z = pmat->mat[2][2];
        frame.q = VectorFromFloats3(x, y, z);
        result = frame.q;
        break;
    }
    return result;
}
