#include "sly2.h"
#include "bentley.h"
struct JT;
extern "C" void PostJtLoad(JT *self);
struct XF;
struct SO;
extern "C" XF *func_001F4C58(SO *pso, int oid, int dof);
extern "C" void BuildPlainBlend(BENTLEY *, void *, void *);
extern "C" void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(void *);
extern "C" void InitLookRig(void *, BENTLEY *, QW, float, float);
struct JT;
extern "C" void InitJtLookRig(JT *self, int oid);
extern "C" void SetBentleyState(BENTLEY *, int);
extern QW D_002BC920;
extern "C" void PostBentleyLoad(BENTLEY *pbentley)
{
    PostJtLoad(pbentley);
    pbentley->field_0x10B8 = func_001F4C58(pbentley, 0xB, 1);
    BuildPlainBlend(pbentley, pbentley->aentryBlendA, &pbentley->pasegBlendA);
    BuildPlainBlend(pbentley, pbentley->aentryBlendB, &pbentley->pasegBlendB);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(pbentley->PvBlendState1());
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(pbentley->PvBlendState7());
    InitLookRig(pbentley->PvLookRig(), pbentley, D_002BC920, -50.0f, 50.0f);
    InitJtLookRig(pbentley, 0x16);
    SetBentleyState(pbentley, 0);
}
