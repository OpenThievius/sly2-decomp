// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct STEP; struct BLRUN; struct ASEG;
#include "murray.h"
struct LO;
extern const QW RO_002A2DE0;
struct JT;
extern "C" void PostJtLoad(JT *self);
struct RUNBLEND;
extern "C" void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(RUNBLEND *prun);
struct ENT;
extern "C" void BuildPlainBlend(void *palo, ENT *aent, ASEGBL **ppasegbl);
struct JUMPANIM;
extern "C" void LoadJumpAnim(JUMPANIM *, LO *);
struct CARRYTHROW;
extern "C" void CarryThrow_EnsureBlends(CARRYTHROW* pcarry);
struct JT;
extern "C" void InitJtLookRig(JT *self, int oid);
struct XF;
struct SO;
extern "C" XF *PxfFindSo(SO *pso, int oid, int dof);
struct ACT1;
extern "C" int CreateXfAct1(MURRAY *, void *, int, int, int, QW);
extern "C" void SetMurrayState(MURRAY *, int);

extern "C" void PostMurrayLoad(MURRAY *murray)
{
    PostJtLoad(murray);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)murray->runBlendA);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)murray->runBlendCarry);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)murray->runBlendD);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)murray->runBlendC);
    BuildPlainBlend(murray, (ENT *)murray->blendFocus, (ASEGBL **)&murray->pasegFocusState2);
    LoadJumpAnim((JUMPANIM *)murray->part1850, murray);
    CarryThrow_EnsureBlends((CARRYTHROW *)murray->PvCarry());
    InitJtLookRig(murray, 0x16);
    void *pxf = PxfFindSo(murray, murray->oid, 0xC);
    if (pxf != 0)
        murray->field_0x1ACC = CreateXfAct1(murray, pxf, 0, 7, 2, RO_002A2DE0);
    SetMurrayState(murray, MURRAYS_Stand);
}
