#include "sly2.h"
#include "vu0inline.h"
struct LM { float lo; float hi; };
struct EMITVX;
struct EMITO;
struct EMITV { char pad0[0xC]; float rSvz; char pad1[0x38 - 0x10]; float uRandom; float dtLife; char pad2[0x48 - 0x40]; LM skip; LM birth; };
extern "C" float GRandInRange(float, float);
extern float g_2dded0;
void ChooseEmitVelocity(EMITVX *, float, float, LM *, VECTOR *, int, VECTOR *);
void ChooseEmitvVelocityAge(EMITV *pemitv, EMITVX *pemitvx, EMITO *pemitb, int iParticle, VECTOR *ppos, VECTOR *pnormal, VECTOR *pv, float *ptCreated, float *ptDestroy)
{
    ChooseEmitVelocity(pemitvx, pemitv->uRandom, pemitv->rSvz, (LM *)pemitv, pnormal, iParticle, pv);
    float tNow = g_2dded0;
    float dtBirth = GRandInRange(pemitv->birth.lo, pemitv->birth.hi);
    *ptCreated = tNow - dtBirth;
    *ptDestroy = (tNow - dtBirth) + pemitv->dtLife;
    float dtSkip = GRandInRange(pemitv->skip.lo, pemitv->skip.hi);
    union VU_SCALE { QW q; VECTOR v; } scale;
    if (dtSkip != 0.0f) {
        scale.q = VectorFromFloat(dtSkip);
        *(QW *)ppos = ScaleAddX(*(QW *)ppos, *(QW *)pv, scale.q);
    }
}
