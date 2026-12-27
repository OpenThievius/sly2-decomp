// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "step.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "stackframe.h"
#include "vectorquad.h"
#include "lsg.h"
#include "safept.h"

struct SAFEPOINTLIST { STEP *pjt; };
struct ALO;
extern "C" {
void IntersectSwBoundingSphere(SW *, QW, int (*)(void *, ALO *), void *, int *, float, ALO ***);
void *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, ALO **, LSG *);
QW func_0019F3F8(void *, SAFEPT *, float);
int FFilterOxa(void *, ALO *);
extern SW B_003DD490;
extern float g_2bf944;
extern QW D_002BF950[8];
extern float g_2bf9d0[3];
extern float g_2bf9e0[2];
}

#ifdef __mips__
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMax(float a, float b) { return a > b ? a : b; } /* host: clang has no >? */
#endif

static inline float GClamp(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

/* The higher the score, the worse the point: its ground, headroom and room around it, and how close the other objects are */
extern "C" float ScoreSafePoint(SAFEPOINTLIST *plist, SAFEPT *ppoint, int cplo, STEP **aplo)
{
    CSTACKFRAME frame;
    VECTORQUAD start;
    VECTORQUAD end;
    LSG lsg;
    int calo;
    ALO **apalo;
    float score = 0.0f;
    QW pos = func_0019F3F8(plist->pjt, ppoint, score);
    if (ppoint->pgeom != 0) {
        CStackFrame_Construct(&frame);
        IntersectSwBoundingSphere(&B_003DD490, pos, FFilterOxa, plist->pjt->poxa, &calo, g_2bf944, &apalo);
        start.v = *(VECTOR *)&pos;
        end.v = *(VECTOR *)&pos;
        start.v.z += 125.0f;
        end.v.z -= 175.0f;
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, start.q, end.q, calo, apalo, &lsg) == 0 || lsg.as[0] == 0.0f ||
            ((VECTOR *)&lsg.anormal[0])->z < 0.7f) {
            score = GMax(2000.0f, score);
        } else {
            pos = lsg.apos[0];
        }
        end.v = *(VECTOR *)&pos;
        start.v = *(VECTOR *)&pos;
        start.v.z += 180.0f;
        end.v.z += 5.0f;
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, start.q, end.q, calo, apalo, &lsg) != 0) {
            score = GMax(2000.0f, score);
        }
        for (unsigned int idir = 0; idir < 8; idir++) {
            start.q = end.q = VectorAdd(pos, D_002BF950[idir]);
            start.v.z += 50.0f;
            end.v.z -= 30.0f;
            if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, start.q, end.q, calo, apalo, &lsg) == 0) {
                score = GMax(1500.0f, score);
                break;
            }
        }
        CStackFrame_Destructor(&frame, 2);
    }
    for (int iplo = 0; iplo < cplo; iplo++) {
        if (aplo[iplo] != plist->pjt) {
            float distance = LaneX(GeneralFromVector(SqrtX(SquaredLength(VectorSub(*aplo[iplo]->ppos, pos)))));
            float value = g_2bf9d0[0] + distance * (g_2bf9d0[1] + distance * g_2bf9d0[2]);
            value = GClamp(value, g_2bf9e0[0], g_2bf9e0[1]);
            score = GMax(value, score);
        }
    }
    return score;
}
