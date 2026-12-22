// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "cplcy.h"
#include "matrix3q.h"
union VU_SCALE { QW q; VECTOR v; };
extern "C" {
QW PosLoWorld(LO *);
QW bevy_classes_k30_cam_150780(K30CAM *);
float atan2f(float, float);
MATRIX3Q *LoadRotateMatrixPanTilt(MATRIX3Q *, float, float);
extern QW RO_002A5000;
}
extern "C" QW bevy_classes_k30_cam_1507f8(K30CAM *pcam)
{
    QW result;
    LO *ptarget = (LO *)pcam->field_0x14;
    if (ptarget != 0) {
        QW posTarget = PosLoWorld(ptarget);
        QW posCam = bevy_classes_k30_cam_150780(pcam);
        QW delta = VectorSub(posTarget, posCam);
        QW length = SqrtX(DotProduct(delta, delta));
        VU_SCALE direction;
        direction.q = ScaleByReciprocalX(delta, length);
        pcam->radPan = atan2f(direction.v.y, direction.v.x);
        QW posCam2 = bevy_classes_k30_cam_150780(pcam);
        QW offsetLength = SqrtX(SquaredLength(RO_002A5000));
        VU_SCALE negated;
        negated.q = VectorFromFloat(-LaneXMoved(offsetLength));
        result = VectorAdd(posCam2, VectorScaleX(direction.q, negated.q));
    } else {
        MATRIX3Q mat;
        VectorHolder offset;
        offset.m_q = RO_002A5000;
        LoadRotateMatrixPanTilt(&mat, pcam->radPan, pcam->radTilt);
        QW posCam = bevy_classes_k30_cam_150780(pcam);
        QW rotated = TransformVector(offset.m_q, mat.row[0], mat.row[1], mat.row[2]);
        result = VectorAdd(posCam, rotated);
    }
    return result;
}
