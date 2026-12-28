// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "cm.h"
#include "sw.h"
#include "po.h"
#include "lm.h"
#include "amb.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"

static const float PI = 3.1415927f;
static const float DEG_PER_RAD = 57.295776f;

struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" {
PO *PpoSwFocus(SW *);
float GLimitLm__FP2LMf(LM *, float);
QW ConvertAloVec(const MATRIX3Q *, const MATRIX3Q *, QW);
float atan2f(float, float);
extern SW B_003DD490;
extern LM g_2bbb60;
}

/* The volume of a sound at `pos` from its distance to the focus object (or the camera), and its pan in degrees around the camera */
extern "C" void CalculateVolPan(AMB *pamb, QW pos, LM *plm, float *pvol, int *pdeg)
{
    PO *ppo = PpoSwFocus(&B_003DD490);
    QW posListener;
    if (ppo != 0)
        posListener = PosLoWorld(ppo);
    else
        posListener = B_002DDF40.mat.row[3];
    QW delta = VectorSub(pos, posListener);
    float distance = LaneXMoved(SqrtX(DotProduct(delta, delta)));
    float vol = GLimitLm__FP2LMf(&g_2bbb60, (plm->gMax - distance) / (plm->gMax - plm->gMin));
    if (pvol != 0)
        *pvol = vol;
    if (pdeg != 0) {
        if (vol > 0.0f) {
            QW local = ConvertAloVec(0, (const MATRIX3Q *)&B_002DDF40.mat, delta);
            float rad = atan2f(-LaneYInGeneralRegister(local), LaneX(local));
            if (plm->gMax < plm->gMin)
                rad += PI;
            *pdeg = (int)(rad * DEG_PER_RAD);
        } else {
            *pdeg = 0;
        }
    }
}
