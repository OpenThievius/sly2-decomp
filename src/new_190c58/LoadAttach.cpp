// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
struct CARRYPART;
struct RUNBLEND;
extern "C" LO *PloNew(int cid, SO *paloParent, int oid, int isplice);
extern "C" void SetCameraZoneForcedState(TN *ptn, int value);
extern "C" void BuildPlainBlend(SLY *pjt, u8 *pblend, QW *pvec);
extern "C" void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(RUNBLEND *prun);
extern "C" void EnsureAsegBlendDynamic(ALO *paloRoot, int cbBl, int cbl, void *abl, int cmrsgc, const int *aibMrsg, const int *acmrsg, ASEGBL **ppasegbl);
extern "C" void Carry_InitReach(CARRYPART *pcarry, JT *pjt, void *ppasega);

extern "C" void LoadAttach(ATTACH *pattach)
{
    TN *ptn = (TN *)PloNew(0xF, 0, 0x148, -1);
    pattach->ptn = ptn;
    SetCameraZoneForcedState(ptn, 0);
    ResetJtDynamicTunnel__FP2JT(pattach);
    BuildPlainBlend(pattach->pjt, pattach->blendA, &pattach->vecBlendA);
    BuildPlainBlend(pattach->pjt, pattach->blendB, &pattach->vecBlendB);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)pattach->runA);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)pattach->runB);
    EnsureAsegBlendDynamic((ALO *)pattach->pjt, 0xC, 3, pattach->asegblA, 0, 0, 0, (ASEGBL **)pattach->asegblB);
    SLY *pjt = pattach->pjt;
    Carry_InitReach((CARRYPART *)pattach->carry, pjt, &pjt->field_0x1030);
}
