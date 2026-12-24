// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cplcy.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" {
MATRIX3Q LoadRotateMatrixPanTilt(float, float);
QW PosCplookAnchor(CPLOOK *);
extern const QW RO_002A5000;
QW PosCplookEye(CPLOOK *pcplook)
{
    QW direction = RO_002A5000;
    MATRIX3Q rotation = LoadRotateMatrixPanTilt(pcplook->radPan, pcplook->radTilt);
    QW anchor = PosCplookAnchor(pcplook);
    return VectorAdd(anchor, TransformVector(direction, rotation.row[0], rotation.row[1], rotation.row[2]));
}
}
