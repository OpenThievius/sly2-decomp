#include "sly2.h"
#include "lookrig.h"
#include "new_204250_api.h"
struct TARGET;
extern "C" {
void ApplyAsegToHandle(void *, void *, int, void *, float, float);
void ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(JT *jt, int grf, QW *poffset, float radHeading, float dt, TARGET **pptarget, QW *pvecDir, float radMax);
QW ConvertAloPos(LO *from, LO *to, QW position);
void FixStepAngularVelocity__FP4STEP(void *);
void ReblendAsegbl(ASEGBL *pasegbl);
void SetAsegaArriveTime(ASEGA *asega, f32 tArrive);
void DemoteAsegaXfAct(void *, void *, void *);
extern QW g_2a2dd0;
extern float g_2dded0; /* the clock's time, read as a float */
}
static inline float GClamp(float g, float lo, float hi)
{
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}
extern "C" void SetLookRigState(LOOKRIG *prig, int state)
{
    struct { QW dir; QW vecPos; TARGET *ptarget; } aim;
    void *paseg;
    if (state == prig->state)
        return;
    if (prig->state == -1) {
        prig->field_0xC = 0;
        prig->tBlend = g_2dded0;
        prig->fSnap = 0;
        prig->fReleased = 0;
        float radMax = state == 0 ? 3.15f : 1.5f;
        ChooseJtAttackTarget__FP2JTiP6VECTORffPP6TARGETT2(prig->pjt, 2, &prig->vecTarget, prig->pjt->radHeading, 0.15f, &aim.ptarget, &aim.dir, radMax);
        if (aim.ptarget != 0) {
            float rLo = prig->rMin;
            prig->gTarget = GClamp((((float *)&aim.dir)[2] - rLo) / (prig->rMax - rLo), 0.0f, 1.0f);
        } else {
            prig->gTarget = 0.5f;
        }
        aim.vecPos = ConvertAloPos((LO *)prig->palo, prig->pjt, g_2a2dd0);
        prig->iHigh = ((float *)&aim.vecPos)[1] > 0.0f ? 1 : 0;
        if (state == 0 && aim.ptarget != 0) {
            SetStepRadTargetDir(prig->pjt, aim.dir);
            FixStepAngularVelocity__FP4STEP(prig->pjt);
        }
    }
    prig->state = state;
    float rBlend = 0.0f;
    if (state == -1) {
        paseg = 0;
    } else {
        if (state >= -1) if (state < 3) {
            LOOKRIGENTRY *pentry = &prig->aentry[state * 2 + prig->iHigh];
            rBlend = 0.06666667f;
            pentry->wOld = 1.0f - prig->gTarget;
            paseg = pentry->paseg;
            pentry->wNew = prig->gTarget;
            ReblendAsegbl((ASEGBL *)paseg);
        }
    }
    ApplyAsegToHandle(paseg, prig->pjt, 1, &prig->phandle, g_2dded0 - prig->tBlend, 1.0f);
    if (prig->phandle != 0) {
        if (prig->fSnap != 0)
            DemoteAsegaXfAct(prig->phandle, prig->pjt, prig->pjt->field_0x10B8);
        if (prig->phandle != 0 && rBlend != 0.0f)
            SetAsegaArriveTime((ASEGA *)prig->phandle, g_2dded0 + rBlend);
    }
}
