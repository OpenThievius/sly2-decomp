#include "sly2.h"
struct BENTLEY;
extern "C" void PostJtLoad(BENTLEY *);
extern "C" void *func_001F4C58(BENTLEY *, int, int);
extern "C" void BuildPlainBlend(BENTLEY *, void *, void *);
extern "C" void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(void *);
extern "C" void InitLookRig(void *, BENTLEY *, QW, float, float);
extern "C" void InitJtLookRig(BENTLEY *, int);
extern "C" void SetBentleyState(BENTLEY *, int);
extern QW D_002BC920;
#include "bentley.h"
void PostBentleyLoad(BENTLEY *b)
{
    PostJtLoad(b);
    b->field_0x10B8 = func_001F4C58(b, 0xB, 1);
    BuildPlainBlend(b, b->aentryBlendA, &b->pasegBlendA);
    BuildPlainBlend(b, b->aentryBlendB, &b->pasegBlendB);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(b->PvBlendState1());
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(b->PvBlendState7());
    InitLookRig(b->PvLookRig(), b, D_002BC920, -50.0f, 50.0f);
    InitJtLookRig(b, 0x16);
    SetBentleyState(b, 0);
}
