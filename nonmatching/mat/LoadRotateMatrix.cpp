#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" const MATRIX3 RO_002A2D00;
extern "C" MATRIX3 *LoadRotateMatrixRad(MATRIX3 *, QW, float);

extern "C" MATRIX3 *LoadRotateMatrix(MATRIX3 *pmat, QW vec)
{
    float rad = LaneX(SqrtX(SquaredLength(vec)));
    if (rad < 0.0001f) {
        memcpy(pmat, &RO_002A2D00, 0x30);
    } else {
        MATRIX3 matRotate;
        QW axis = ScaleByReciprocalX(vec, VectorHolderFromFloat(rad).m_q);
        LoadRotateMatrixRad(&matRotate, axis, rad);
        memcpy(pmat, &matRotate, 0x30);
    }
    return pmat;
}
