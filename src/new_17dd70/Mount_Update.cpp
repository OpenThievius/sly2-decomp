#include "clock.h"
#include "sly2.h"
#include "ps2inline.h"
#include "mount.h"
#include "amb.h"
#include "joy.h"
#include "vectorquad.h"
struct SMP;
static inline void ClearVectorXyz(VECTOR *pv)
{
    pv->z = 0.0f;
    pv->y = 0.0f;
    pv->x = 0.0f;
}
extern "C" {
struct SMA;
void ContinueAmb(AMB *);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void Mount_SetState(MOUNT *, int);
void PauseAmb(AMB *);
void SetAmbVolume(AMB *, float);
void SetSmaGoal__FP3SMA3OID(SMA *psma, int oid);
QW ComputePolarOffset(float, float, float);
struct SO;
void UpdateSo(SO *pso);
struct LOOKATGOAL;
void SetAct1Target(LOOKATGOAL *plookat, QW pos);
struct SOHIT;
s32 SoHit_FAnimDone(SOHIT *psohit);
extern SMP g_smpMountVolume;
extern float g_2be7e8;
void Mount_Update(MOUNT *pmount) {
    unsigned state;
    unsigned stateNew;
    UpdateSo(pmount);
    do {
        state = pmount->state;
        if (state == 2 && SoHit_FAnimDone(pmount) != 0) {
            Mount_SetState(pmount, 1);
        }
        stateNew = pmount->state;
    } while (stateNew != state);
    switch (stateNew) {
    case 0:
        ClearVectorXyz((VECTOR *)&pmount->vecStick);
        break;
    case 2:
        ClearVectorXyz((VECTOR *)&pmount->vecStick);
        break;
    case 3:
        ClearVectorXyz((VECTOR *)&pmount->vecStick);
        break;
    case 4:
        ClearVectorXyz((VECTOR *)&pmount->vecStick);
        break;
    case 1: {
        JOY *pjoy = pmount->pjoy;
        float uScale = g_2be7e8;
        pmount->radStick = pjoy->radStick;
        pmount->vecStick = ComputePolarOffset(pjoy->radStick, pjoy->uStick * uScale, 0.0f);
        float zStick = pmount->pjoy->field_0x28;
        VECTORQUAD stored;
        stored.q = VectorFromFloats3(0.0f, 0.0f, zStick);
        QW vector = stored.q;
        for (int irec = 0; irec < pmount->crec; irec++) {
            MOUNTREC *prec = &pmount->arec[irec];
            if (prec->pact != 0) {
                SetAct1Target((LOOKATGOAL *)prec->pact, vector);
            }
            if (prec->psma != 0) {
                if (pmount->pjoy->field_0x2C > 0.0f) {
                    SetSmaGoal__FP3SMA3OID((SMA *)prec->psma, 0x68);
                } else {
                    SetSmaGoal__FP3SMA3OID((SMA *)prec->psma, 0x66);
                }
            }
        }
        break;
    }
    }
    if (pmount->pamb != 0) {
        float volGoal;
        if (pmount->state == 1) {
            volGoal = pmount->pjoy->uStick;
        } else {
            volGoal = 0.0f;
        }
        float volume = GSmooth__FfffP3SMPPf(pmount->volAmb, volGoal, g_2dded0.dt, &g_smpMountVolume, 0);
        pmount->volAmb = volume;
        SetAmbVolume(pmount->pamb, volume);
        AMB *pamb = pmount->pamb;
        if (pmount->volAmb > 0.0f) {
            if (pamb->cPause > 0) {
                ContinueAmb(pamb);
            }
        } else if (pamb->cPause <= 0) {
            PauseAmb(pamb);
        }
    }
}
}
