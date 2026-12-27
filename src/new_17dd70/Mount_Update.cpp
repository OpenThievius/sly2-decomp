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
void ContinueAmb(AMB *);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void Mount_SetState(MOUNT *, int);
void PauseAmb(AMB *);
void SetAmbVolume(AMB *, float);
void SetSmaGoal__FP3SMA3OID(void *, int);
QW ComputePolarOffset(float, float, float);
void UpdateSo(MOUNT *);
void func_0012D108(void *, QW);
int func_0017F550(MOUNT *);
extern SMP D_002BE7F0;
extern float g_2be7e8;
void Mount_Update(MOUNT *mount) {
    unsigned state;
    unsigned stateNew;
    UpdateSo(mount);
    do {
        state = mount->state;
        if (state == 2 && func_0017F550(mount) != 0) {
            Mount_SetState(mount, 1);
        }
        stateNew = mount->state;
    } while (stateNew != state);
    switch (stateNew) {
    case 0:
        ClearVectorXyz((VECTOR *)&mount->vecStick);
        break;
    case 2:
        ClearVectorXyz((VECTOR *)&mount->vecStick);
        break;
    case 3:
        ClearVectorXyz((VECTOR *)&mount->vecStick);
        break;
    case 4:
        ClearVectorXyz((VECTOR *)&mount->vecStick);
        break;
    case 1: {
        JOY *pjoy = mount->pjoy;
        float uScale = g_2be7e8;
        mount->radStick = pjoy->radStick;
        mount->vecStick = ComputePolarOffset(pjoy->radStick, pjoy->uStick * uScale, 0.0f);
        float zStick = mount->pjoy->field_0x28;
        VECTORQUAD stored;
        stored.q = VectorFromFloats3(0.0f, 0.0f, zStick);
        QW vector = stored.q;
        for (int irec = 0; irec < mount->crec; irec++) {
            MOUNTREC *prec = &mount->arec[irec];
            if (prec->pact != 0) {
                func_0012D108(prec->pact, vector);
            }
            if (prec->psma != 0) {
                if (mount->pjoy->field_0x2C > 0.0f) {
                    SetSmaGoal__FP3SMA3OID(prec->psma, 0x68);
                } else {
                    SetSmaGoal__FP3SMA3OID(prec->psma, 0x66);
                }
            }
        }
        break;
    }
    }
    if (mount->pamb != 0) {
        float volGoal;
        if (mount->state == 1) {
            volGoal = mount->pjoy->uStick;
        } else {
            volGoal = 0.0f;
        }
        float volume = GSmooth__FfffP3SMPPf(mount->volAmb, volGoal, g_2dded0.dt, &D_002BE7F0, 0);
        mount->volAmb = volume;
        SetAmbVolume(mount->pamb, volume);
        AMB *pamb = mount->pamb;
        if (mount->volAmb > 0.0f) {
            if (pamb->cPause > 0) {
                ContinueAmb(pamb);
            }
        } else if (pamb->cPause <= 0) {
            PauseAmb(pamb);
        }
    }
}
}
