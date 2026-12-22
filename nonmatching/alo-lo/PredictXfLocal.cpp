// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "xf.h"
#include "act.h"
#include "matrix3q.h"
#include "vu0inline.h"

extern "C" int FXfKindHasVelocity(int);
extern "C" QW GetXfDofValue(XF *, XF *);
extern "C" void BuildXfLocalMatrix(MATRIX4 *, XF *, QW);
extern "C" MATRIX4 BuildXfAngularRateMatrix(XF *, MATRIX4 *, QW, QW);
extern "C" MATRIX4 BuildXfLinearRateMatrix(XF *, QW);
extern "C" MATRIX4 BuildXfSpinRateMatrix(XF *, MATRIX4 *, QW);
extern "C" void LoadRotateMatrix(MATRIX3Q *, QW);

extern "C" void PredictXfLocal(XF *xf, MATRIX4 *local, MATRIX4 *rate, float dt)
{
    QW pos, vel;
    if (xf->pactFirst) {
        GetActPositionGoalVirtual(xf->pactFirst, dt, &pos, &vel);
        BuildXfLocalMatrix(local, xf, pos);
        if (xf->dof >= 6 && xf->dof < 8) {
            MATRIX4 delta = BuildXfAngularRateMatrix(xf, local, pos, vel);
            *rate = delta;
        } else {
            MATRIX4 delta = BuildXfLinearRateMatrix(xf, vel);
            *rate = delta;
        }
    } else if (!FXfKindHasVelocity(xf->kind)) {
        *local = xf->mat;
        memset(rate, 0, sizeof(*rate));
    } else if (xf->dof >= 6 && xf->dof < 8) {
        {
            MATRIX3Q rotation;
            LoadRotateMatrix(&rotation, VectorScaleX(xf->vel, VectorFromFloat(dt)));
            const MATRIX3Q *basis = (const MATRIX3Q *)&xf->mat;
            MATRIX3Q turned;
            turned.row[0] = TransformVector(basis->row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
            turned.row[1] = TransformVector(basis->row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
            turned.row[2] = TransformVector(basis->row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
            ((MATRIX3Q *)local)->row[0] = turned.row[0];
            ((MATRIX3Q *)local)->row[1] = turned.row[1];
            ((MATRIX3Q *)local)->row[2] = turned.row[2];
        }
        local->row[3] = xf->mat.row[3];
        MATRIX4 delta = BuildXfSpinRateMatrix(xf, local, xf->vel);
        *rate = delta;
    } else {
        pos = GetXfDofValue(xf, xf);
        pos = ScaleAddX(pos, xf->vel, VectorFromFloat(dt));
        BuildXfLocalMatrix(local, xf, pos);
        MATRIX4 delta = BuildXfLinearRateMatrix(xf, xf->vel);
        *rate = delta;
    }
}
