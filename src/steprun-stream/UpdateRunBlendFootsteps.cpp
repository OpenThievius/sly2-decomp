#include "sly2.h"
#include "runblend.h"
#include "amb.h"
extern "C" float GModPositive__Fff(float, float);
struct AMB;
extern "C" AMB *NewEmitter(s32 sfxid);
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" void SetAmbPos(AMB *pamb, QW pos);
extern "C" void SetAmbRange(AMB *pamb, float lmMin, float lmMax);
extern "C" void SetAmbVolume(AMB *pamb, float volume);

extern "C" void UpdateRunBlendFootsteps(RUNBLEND *prunblend)
{
    ASEGA *pasega = (ASEGA *)prunblend->pasegbl->dlAsega.head;
    float tLocal = pasega->tLocal;
    for (int index = 0; index < 2; index++) {
        ASEGBL *pasegbl = prunblend->pasegbl;
        MRSG *pmrsg = pasegbl->pamrsgc[index].amrsg;
        int fOn = pmrsg->gLength <= GModPositive__Fff(tLocal - pmrsg->gStart, pasegbl->tLength);
        if (fOn != prunblend->afDown[index]) {
            if (fOn == 0) {
                float uBlend = prunblend->abl[1].w;
                float uVolume = uBlend * prunblend->uVolumeFast + (1.0f - uBlend) * prunblend->uVolumeSlow;
                AMB *pamb = NewEmitter(prunblend->sfx);
                SetEmitterUnpositioned((AMB *)pamb, 0);
                SetAmbPos(pamb, PosLoWorld(pasega->paloRoot));
                SetAmbRange(pamb, 500.0f, 2000.0f);
                SetAmbVolume(pamb, uVolume);
            }
            prunblend->afDown[index] = fOn;
        }
    }
}
