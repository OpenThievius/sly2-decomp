// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cplcy.h"
#include "matrix3q.h"
#include "vu0inline.h"
extern "C" {
void LoadRotateMatrixPanTilt(MATRIX3Q *, float, float);
QW PosCplookAnchor(CPLOOK *);
extern const QW RO_002A5000;
QW PosCplookEye(CPLOOK *pcplook)
{
    MATRIX3Q rotation;
    QW direction = RO_002A5000;
    LoadRotateMatrixPanTilt(&rotation, pcplook->radPan, pcplook->radTilt);
    QW anchor = PosCplookAnchor(pcplook);
    return VectorAdd(anchor, TransformVector(direction, rotation.row[0], rotation.row[1], rotation.row[2]));
}
}
