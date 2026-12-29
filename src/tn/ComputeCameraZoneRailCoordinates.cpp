// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "sly2.h"
extern "C" {
extern QW g_2a2dc0; // up
struct CRV;
void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
void BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(MATRIX3Q *, QW, QW);
QW ComputePolarOffset(float, float, float);
MATRIX4 *PmatLoWorld(LO *plo);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);

// A position in the tunnel's frame at the closest point: its offset there, and the direction the tunnel runs in. The frame is the
// curve's, or that of a circle around the axis point, or the object's own.
void ComputeCameraZoneRailCoordinates(TN *tunnel, QW position, QW *localPosition, QW *direction)
{
    struct { QW pathPosition; MATRIX3Q matrixOut; MATRIX3Q matrix; MATRIX3Q matrixFake; } frame;
    if (tunnel->pcrv) {
        GetPathPosFromS(tunnel->pcrv, &frame.pathPosition, direction, tunnel->sClosest);
        BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(&frame.matrix, *direction, g_2a2dc0);
        QW delta = VectorSub(position, frame.pathPosition);
        *localPosition = RowDots(frame.matrix.row[0], frame.matrix.row[1], frame.matrix.row[2], delta);
        frame.matrixOut = frame.matrix;
    } else if (tunnel->fFakeCylinder) {
        QW cylinder = ComputePolarOffset(tunnel->sClosest / tunnel->sRadFake, tunnel->sRadFake, 0.0f);
        frame.pathPosition = VectorAdd(tunnel->posFake, cylinder);
        frame.matrix.row[0] = cylinder;
        QW cross = CrossProduct(g_2a2dc0, cylinder);
        QW normal = ScaleByReciprocalX(cross, SqrtX(DotProduct(cross, cross)));
        *direction = normal;
        BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(&frame.matrixFake, normal, g_2a2dc0);
        QW delta = VectorSub(position, frame.pathPosition);
        *localPosition = RowDots(frame.matrixFake.row[0], frame.matrixFake.row[1], frame.matrixFake.row[2], delta);
        frame.matrixOut = frame.matrixFake;
    } else {
        MATRIX4 *pmat = PmatLoWorld(tunnel);
        QW axis = pmat->row[0];
        *direction = ScaleByReciprocalX(axis, SqrtX(DotProduct(axis, axis)));
        *localPosition = ConvertAloPos(0, tunnel, position);
    }
}
}
