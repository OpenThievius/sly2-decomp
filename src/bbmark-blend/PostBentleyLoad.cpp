#include "sly2.h"
#include "bentley.h"
extern "C" void PostJtLoad(BENTLEY *);
extern "C" void *func_001F4C58(BENTLEY *, int, int);
extern "C" void BuildPlainBlend(BENTLEY *, void *, void *);
extern "C" void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(void *);
extern "C" void InitLookRig(void *, BENTLEY *, QW, float, float);
extern "C" void InitJtLookRig(BENTLEY *, int);
extern "C" void SetBentleyState(BENTLEY *, int);
extern QW D_002BC920;
void PostBentleyLoad(BENTLEY *pbentley)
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
