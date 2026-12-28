/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "sw.h"
#include "amb.h"
#include "stepguard.h"
#include "act.h"
#include "clq.h"
static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        g = gMin;
    else if (gMax < g)
        g = gMax;
    return g;
}
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
extern CLQ D_FLT_002C3EA0;
extern LM D_FLT_002C3EB0;
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
AMB *NewEmitter(int);
void SetAmbRange(AMB *, float, float);
void SetAmbVolume(AMB *, float);
void SetAmbPitch(AMB *, float);
void func_001FB520(void *pamb, float g);
void VirtualRefPtr_Assign(AMB **, AMB *);
// Starts an ambient sound on the object; when the object is a guard, a value of its act bends the pitch.
void StartSwAmbSfx(SW *psw, int sfxid, int oid, int sStart, int sFull, LO *plo, float gPitch, float gPan, float uVolume, LO *ploContext, int iUnused,
                   AMB **ppambRef)
{
    if (sfxid == -1)
        return;
    LO *ploFound;
    if (oid == -1)
        ploFound = plo;
    else
        ploFound = (LO *)PloFindSwObject_thunk(psw, 4, oid, ploContext);
    if (ploFound != 0 && FIsBasicDerivedFrom(ploFound, CID_STEPGUARD) != 0) {
        ACT1 *pact = (ACT1 *)((STEPGUARD *)ploFound)->field_0xFC4;
        if (pact != 0) {
            float gValue = ((VECTOR *)&pact->posTarget)->x;
            float gCurve = D_FLT_002C3EA0.g0 + gValue * (D_FLT_002C3EA0.g1 + gValue * D_FLT_002C3EA0.g2);
            gPitch = gPitch + GLimitLm(&D_FLT_002C3EB0, gCurve);
        }
    }
    gPitch += psw->sTimeScale;
    AMB *pamb = NewEmitter(sfxid);
    SetEmitterUnpositioned(pamb, ploFound);
    SetAmbRange(pamb, (float)sStart, (float)sFull);
    SetAmbVolume(pamb, uVolume);
    SetAmbPitch(pamb, gPitch);
    func_001FB520(pamb, gPan);
    if (pamb->Slot8() == 2)
        VirtualRefPtr_Assign(ppambRef, pamb);
}
}
