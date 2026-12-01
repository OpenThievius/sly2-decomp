// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct CAM { char pad0[0x14]; void *ptarget; char pad18[0xA4 - 0x18]; float pan; float tilt; };
struct M3 { QW row[3]; };
union Lanes { QW whole; float lane[4]; };
union VU_SCALE { QW q; VECTOR v; };
struct QWHOLDER { QW m_q; };
extern "C" {
QW PosLoWorld(void *);
QW bevy_classes_k30_cam_150780(CAM *);
float atan2f(float, float);
M3 *LoadRotateMatrixPanTilt(M3 *, float, float);
extern QW RO_002A5000;
}
extern "C" QW bevy_classes_k30_cam_1507f8(CAM *pcam)
{
    QW result;
    void *ptarget = pcam->ptarget;
    if (ptarget != 0) {
        QW posTarget = PosLoWorld(ptarget);
        QW posCam = bevy_classes_k30_cam_150780(pcam);
        QW delta = VectorSub(posTarget, posCam);
        QW length = SqrtX(SquaredLength(delta));
        Lanes direction;
        direction.whole = ScaleByReciprocalX(delta, length);
        pcam->pan = atan2f(direction.lane[1], direction.lane[0]);
        QW posCam2 = bevy_classes_k30_cam_150780(pcam);
        QW offsetLength = SqrtX(SquaredLength(RO_002A5000));
        VU_SCALE negated;
        negated.q = VectorFromFloat(-LaneXMoved(offsetLength));
        result = VectorAdd(posCam2, VectorScaleX(direction.whole, negated.q));
    } else {
        M3 mat;
        QWHOLDER offset;
        offset.m_q = RO_002A5000;
        LoadRotateMatrixPanTilt(&mat, pcam->pan, pcam->tilt);
        QW posCam = bevy_classes_k30_cam_150780(pcam);
        QW row0 = mat.row[0];
        QW row1 = mat.row[1];
        QW row2 = mat.row[2];
        QW rotated = TransformVector(offset.m_q, row0, row1, row2);
        result = VectorAdd(posCam, rotated);
    }
    return result;
}
