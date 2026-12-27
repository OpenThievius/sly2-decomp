// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
extern "C" LO *PloNew(int cid, SO *paloParent, int oid, int isplice);
extern "C" void SetCameraZoneForcedState(TN *ptn, int value);
extern "C" void ResetJtDynamicTunnel__FP2JT(ATTACH *);
extern "C" void BuildPlainBlend(SLY *pjt, u8 *pblend, QW *pvec);
extern "C" void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(u8 *prun);
extern "C" void EnsureAsegBlendDynamic(SLY *pjt, int, int, u8 *pasegblA, int, int, int, u8 *pasegblB);
extern "C" void func_001CC5E8(u8 *pcarry, SLY *pjt, void **ppvField);

void LoadAttach(ATTACH *pattach)
{
    TN *ptn = (TN *)PloNew(0xF, 0, 0x148, -1);
    pattach->ptn = ptn;
    SetCameraZoneForcedState(ptn, 0);
    ResetJtDynamicTunnel__FP2JT(pattach);
    BuildPlainBlend(pattach->pjt, pattach->blendA, &pattach->vecBlendA);
    BuildPlainBlend(pattach->pjt, pattach->blendB, &pattach->vecBlendB);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(pattach->runA);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(pattach->runB);
    EnsureAsegBlendDynamic(pattach->pjt, 0xC, 3, pattach->asegblA, 0, 0, 0, pattach->asegblB);
    SLY *pjt = pattach->pjt;
    func_001CC5E8(pattach->carry, pjt, &pjt->field_0x1030);
}
