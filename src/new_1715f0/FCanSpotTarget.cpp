#include "vu0inline.h"
#include "clock.h"
#include "stepguard.h"
#include "sly.h"
#include "clq.h"
#include "goals.h"
#include "lsg.h"
#include "stackframe.h"
#include "util_splice_bif_api.h"
#include "po.h"
#include "jt.h"
/* the line hit test's result, only as far as this function reads it */
struct HITOBJ { u8 unknown_0x0[0x14]; JT **pptarget; };
struct HIT { u8 unknown_0x0[4]; HITOBJ *pobj; };
extern "C" {
void ConvertOffsetToSpherical(QW, float *, float *, float *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
MATRIX4 *PmatLoWorld(LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
HIT *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, LSG *);
float RadYawSo(struct SO *pso);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, int *);
extern char g_sw;
extern char FFilterOxaBasic;
}
int FCheckLm(LM *, float);
float RadNormalize(float);
extern "C" int FCanSpotTarget(GOALNOTICE *pnotice)
{
    STEPGUARD *pguard = (STEPGUARD *)pnotice->pstep;
    if (!(pguard->grf & 8) || pguard->paimstate || pnotice->prange)
        return 0;
    if (!pnotice->ptarget)
        return 0;
    if (((pnotice->ptarget->grfo >> 60) & 1) == 0)
        return 0;
    if (FIsBasicDerivedFrom(pnotice->ptarget, CID_PO)) {
        if (((JT *)pnotice->ptarget)->NAlertLevel() == 2)
            return 0;
    }
    int fForce = 0;
    if (FIsBasicDerivedFrom(pnotice->ptarget, CID_JT)) {
        JT *pjt = (JT *)pnotice->ptarget;
        if (pjt->field_0x4CC != -1) {
            if (pjt->attachKind < 5)
                fForce = pjt->attachKind >= 3;
        }
        if (pjt->jmpState != -1) {
            if (pjt->jmpState == 0x11)
                fForce = 1;
        }
        if (pjt->field_0xF54 != -1)
            fForce = 1;
        if (FIsBasicDerivedFrom(pjt, CID_SLY)) {
            switch (((SLY *)pjt)->jts) {
            case 3:
            case 0x15:
            case 0x16:
                fForce = 1;
                break;
            }
        }
    }
    char frame[0x10];
    LSG lsg;
    float yaw, pitch, dist, pan;
    int count, list;
    QW posGuard = PosLoWorld((STEPGUARD *)pnotice->pstep);
    QW posTarget = PosLoWorld(pnotice->ptarget);
    QW delta = VectorSub(posTarget, posGuard);
    float yawGuard = RadYawSo((STEPGUARD *)pnotice->pstep);
    ConvertOffsetToSpherical(delta, &yaw, &pitch, &dist);
    if (!FCheckLm(&((STEPGUARD *)pnotice->pstep)->lmDistance, dist))
        return 0;
    float yawDiff = RadNormalize(yaw - yawGuard);
    if (!FCheckLm(&((STEPGUARD *)pnotice->pstep)->lmYaw, yawDiff))
        return 0;
    GetVectorAngles(*(QW *)PmatLoWorld((STEPGUARD *)pnotice->pstep), 0, &pan);
    float pitchDiff = RadNormalize(pitch - pan);
    if (!FCheckLm(&((STEPGUARD *)pnotice->pstep)->lmPitch, pitchDiff))
        return 0;
    if (!fForce) {
        if (pnotice->state == 0) {
            if (g_2dded0.t - pnotice->tState < 3.0f)
                return 0;
        } else if (pnotice->state != 2) {
            return 0;
        }
    }
    CStackFrame_Construct(frame);
    bevy_camera_follow_push_out(&g_sw, posGuard, posTarget, &FFilterOxaBasic, ((STEPGUARD *)pnotice->pstep)->poxa, &count, &list);
    HIT *phit = PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posGuard, posTarget, count, list, &lsg);
    if (phit && *phit->pobj->pptarget != (JT *)pnotice->ptarget) {
        CStackFrame_Destructor(frame, 2);
        return 0;
    }
    CStackFrame_Destructor(frame, 2);
    return 1;
}
