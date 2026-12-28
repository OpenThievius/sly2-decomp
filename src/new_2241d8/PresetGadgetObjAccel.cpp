// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "gadgetobj.h"
#include "clq.h"
#include "matrix3q.h"
#include "vectorops.h"

extern "C" {
void AddSoGravityAcceleration(SO *);
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
void TiltMatUpright__FP7MATRIX3N20(MATRIX3Q *, MATRIX3Q *, MATRIX3Q *);
void AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(SO *, MATRIX3Q *, CLQ *, QW, CLQ *);
extern QW g_2a2da0;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern CLQ D_002C4300;
extern CLQ D_002C4310;

/* v without its part along the up axis */
static inline QW Flatten(QW v)
{
    return VectorSub(v, VectorScaleX(g_2a2dc0, DotProduct(v, g_2a2dc0)));
}

void PresetGadgetObjAccel(GADGETOBJ *pgadget)
{
    if (pgadget->state == 0 || pgadget->state == 4)
        return;
    AddSoGravityAcceleration(pgadget);
    if (pgadget->gadget == 0x1A || pgadget->gadget == 0x29) {
        MATRIX3Q mat;
        if (pgadget->ploTarget) {
            QW away = Flatten(VectorSub(VectorFromQuad(PosLoWorld(pgadget->ploTarget)), PosLoWorld(pgadget)));
            QW normal = UnitVectorOr(away, g_2a2da0);
            mat = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(normal, g_2a2dc0);
        } else {
            TiltMatUpright__FP7MATRIX3N20((MATRIX3Q *)PmatLoWorld(pgadget), 0, &mat);
        }
        AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(pgadget, &mat, &D_002C4300, g_2a2dd0, &D_002C4310);
    }
}
}
