// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "act.h"
#include "xf.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
void RefreshXfActSegment(struct ALO *, struct XF *);
MATRIX3Q ConvertXfMat(int, struct XF *, MATRIX3Q *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
extern QW D_002BC380;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
}

/* sets the goal rotation of the act's transform: forward along the velocity of the first ancestor that turns freely, up leaning into the
   change of velocity that ancestor's act predicts. Each arm sets the goal itself: retail shares the tail only from the call on */
extern "C" void GetActbankRotationGoal(struct ACT4 *pact)
{
    if (pact->pxfBank == 0) {
        XF *pxfUp;
        for (pxfUp = pact->act.pxf->pxfParent; pxfUp != 0; pxfUp = pxfUp->pxfParent) {
            if (pxfUp->dof == 1)
                break;
        }
        if (pxfUp == 0) {
            XF *pxf = pact->act.pxf;
            MATRIX3Q *pgoal = (MATRIX3Q *)&pxf->posGoal;
            MATRIX3Q *pmat = (MATRIX3Q *)&pxf->mat;
            pgoal->row[0] = pmat->row[0];
            pgoal->row[1] = pmat->row[1];
            pgoal->row[2] = pmat->row[2];
            pact->act.pxf->sub = 5;
            return;
        }
        pact->pxfBank = pxfUp;
    }
    VECTOR velOut;
    XF *pxfBank = pact->pxfBank;
    if (pxfBank->pactFirst != 0)
        RefreshXfActSegment(pxfBank->pactFirst->palo, pxfBank);
    QW vel;
    switch (pact->pxfBank->kind) {
    case 1:
    case 2:
    case 7:
    case 8:
    case 9:
    case 11:
    case 17:
    case 18:
    case 20:
    case 21:
        vel = pxfBank->vel;
        break;
    case 5:
    case 6: {
        QW velKind;
        switch (pxfBank->sub) {
        case 3:
        case 4:
            velKind = pxfBank->velGoal;
            break;
        case 1: {
            float start = pxfBank->tMin;
            EvaluateBezierPos__FfffP6VECTORN63(pxfBank->tMax - start, *pxfBank->ptMin - start, *pxfBank->ptMax,
                pxfBank->posGoal, pxfBank->velGoal, pxfBank->field_0xE0, pxfBank->accelQ, 0, (QW *)&velOut, 0);
            velKind = *(QW *)&velOut;
            break;
        }
        case 0:
        case 2:
        case 5:
        default:
            velKind = g_2a2dd0;
            break;
        }
        vel = velKind;
        break;
    }
    default:
        vel = VectorZero();
        break;
    }
    XF *pxfParent = pxfBank->pxfParent;
    if (pxfParent != 0) {
        MATRIX3Q *prows = (MATRIX3Q *)&pxfParent->matWorld;
        vel = TransformVector(vel, prows->row[0], prows->row[1], prows->row[2]);
    }
    MATRIX3Q mat;
    if (LaneX(SqrtX(SquaredLength(vel))) < 100.0f) {
        mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(pact->act.pxf->matWorld.row[0], g_2a2dc0);
        XF *pxfOut = pact->act.pxf;
        MATRIX3Q *pgoalOut = (MATRIX3Q *)&pxfOut->posGoal;
        *pgoalOut = ConvertXfMat(0, pxfOut->pxfParent, &mat);
        pact->act.pxf->sub = 5;
    } else {
        QW up = D_002BC380;
        if (pact->dtPredict > 0.0f && pact->uBank > 0.0f) {
            struct ACT *pactBank = pxfBank->pactFirst;
            if (pactBank != 0) {
                GetActPositionGoalVirtual(pactBank, pact->dtPredict, 0, (QW *)&velOut);
                XF *pxfAbove = pxfBank->pxfParent;
                if (pxfAbove != 0) {
                    MATRIX3Q *prowsAbove = (MATRIX3Q *)&pxfAbove->matWorld;
                    *(QW *)&velOut = TransformVector(*(QW *)&velOut, prowsAbove->row[0], prowsAbove->row[1], prowsAbove->row[2]);
                }
                QW change = VectorSub(*(QW *)&velOut, vel);
                VectorHolder ratio = VectorHolderFromFloat(pact->uBank / pact->dtPredict);
                up = ScaleAddX(up, change, ratio.m_q);
            }
        }
        mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(vel, up);
        XF *pxfOut = pact->act.pxf;
        MATRIX3Q *pgoalOut = (MATRIX3Q *)&pxfOut->posGoal;
        *pgoalOut = ConvertXfMat(0, pxfOut->pxfParent, &mat);
        pact->act.pxf->sub = 5;
    }
}
