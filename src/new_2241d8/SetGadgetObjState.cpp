// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "gadgetobj.h"
#include "xf.h"
#include "clock.h"
#include "matrix3q.h"
#include "sma.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "stepguard.h"

extern "C" {
void func_0012E460(ACTVAL **);
ACTVAL *func_0012DC18(SO *, XF *, int, int, int, QW);
void RecalcSwOxfFilterForObject(SW *, SO *);
void SetSoCnstrForce(SO *, int);
void SetSoCnstrTorque(SO *, int);
QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
s32 FGadgetObjIsKindB(struct GADGETOBJ *pgadget);
QW ConvertXfVec(XF *, XF *, QW);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
void func_001A58D0(LO *plo, LO *ploParent, int grf);
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
struct LO;
s128 PosLoWorld(LO *plo);
void FadeAloOut(LO *, float);
void SetSmaGoalIfReachable(SMA *, int);
extern SW B_003DD490;
extern LO *g_2e1e40;     /* the player */
extern int D_002C4398[]; /* the animation goal of each state */
extern QW g_2a2dc0;      /* up */
}

static inline QW Normalize(QW v)
{
    return ScaleByReciprocalX(v, SqrtX(DotProduct(v, v)));
}

static inline void ClearVelocity(XF *pxf)
{
    VECTOR *pvel = (VECTOR *)&pxf->vel;
    pvel->z = 0.0f;
    pvel->y = 0.0f;
    pvel->x = 0.0f;
}

extern "C" void SetGadgetObjState(GADGETOBJ *pgadget, int state)
{
    int statePrev = pgadget->state;
    if (state == statePrev)
        return;
    pgadget->state = state;
    pgadget->field_0x154 = g_2dded0.t;
    pgadget->field_0x158 = -1;
    func_0012E460(&pgadget->pactLinear);
    func_0012E460(&pgadget->pactAngular);
    if (statePrev == 0 || statePrev == 4)
        RecalcSwOxfFilterForObject(&B_003DD490, pgadget);
    switch (pgadget->state) {
    case 0: {
        SetSoCnstrForce(pgadget, 0);
        SetSoCnstrTorque(pgadget, 0);
        ClearVelocity(pgadget->pxfLinear);
        ClearVelocity(pgadget->pxfAngular);
        QW pos = pgadget->pxfLinear->mat.row[3];
        QW euler = DecomposeRotateMatrixEuler((MATRIX3 *)&pgadget->pxfAngular->mat);
        pgadget->pactLinear = func_0012DC18(pgadget, pgadget->pxfLinear, 0, 7, 2, pos);
        pgadget->pactAngular = func_0012DC18(pgadget, pgadget->pxfAngular, 0, 7, 2, euler);
        RecalcSwOxfFilterForObject(&B_003DD490, pgadget);
        break;
    }
    case 2:
        SetSoCnstrForce(pgadget, 1);
        SetSoCnstrTorque(pgadget, 1);
        ClearVelocity(pgadget->pxfLinear);
        ClearVelocity(pgadget->pxfAngular);
        if (FGadgetObjIsKindB(pgadget) && pgadget->pxfAngular != 0) {
            QW normal = Normalize(ConvertXfVec(0, pgadget->pxfAngular->pxfParent, pgadget->normal));
            QW up = Normalize(ConvertXfVec(0, pgadget->pxfAngular->pxfParent, g_2a2dc0));
            MATRIX3Q mat;
            mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(normal, up);
            pgadget->pactAngular = func_0012DC18(pgadget, pgadget->pxfAngular, 0, 7, 2, DecomposeRotateMatrixEuler((MATRIX3 *)&mat));
        }
        break;
    case 1:
        func_001A58D0(pgadget, 0, 0xF);
        SetSoCnstrForce(pgadget, 0);
        if (pgadget->gadget != 0x29) {
            SetSoCnstrTorque(pgadget, 0);
        } else {
            SetSoCnstrTorque(pgadget, 1);
            LO *aplo[32];
            int cplo = CploFindSwObjectsByClass(&B_003DD490, 0x105, CID_STEPGUARD, 0, 32, aplo);
            LO *ploBest = g_2e1e40;
            float sBest = 3.4028235e38f;
            for (int iplo = 0; iplo < cplo; iplo++) {
                LO *plo = aplo[iplo];
                VECTOR delta;
                *(QW *)&delta = VectorSub(PosLoWorld(plo), PosLoWorld(pgadget));
                delta.z *= 2.0f;
                float s = LaneX(SqrtX(SquaredLength(*(QW *)&delta)));
                if (s < sBest) {
                    sBest = s;
                    ploBest = plo;
                }
            }
            pgadget->ploTarget = ploBest;
        }
        break;
    case 4:
        RecalcSwOxfFilterForObject(&B_003DD490, pgadget);
        FadeAloOut(pgadget, 0.25f);
        break;
    }
    if (pgadget->psma != 0 && pgadget->state >= 0)
        SetSmaGoalIfReachable(pgadget->psma, D_002C4398[pgadget->state]);
}
