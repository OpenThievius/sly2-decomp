#include "sly2.h"
#include "bentley.h"
#include "runblend.h"
struct JT;
extern "C" void PostJtLoad(JT *self);
struct XF;
struct SO;
extern "C" XF *PxfFindSo(SO *pso, int oid, int dof);
struct ENT;
struct ASEGBL;
extern "C" void BuildPlainBlend(void *palo, ENT *aent, ASEGBL **ppasegbl);
extern "C" void PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL(RUNBLEND *prun);
extern "C" void InitLookRig(float gUnused, float zStart, LOOKRIG *plookrig, JT *pjt, QW vecLook);
struct JT;
extern "C" void InitJtLookRig(JT *self, int oid);
extern "C" void SetBentleyState(BENTLEY *, int);
extern QW D_002BC920;
extern "C" void PostBentleyLoad(BENTLEY *pbentley)
{
    PostJtLoad(pbentley);
    pbentley->field_0x10B8 = PxfFindSo(pbentley, 0xB, 1);
    BuildPlainBlend(pbentley, (ENT *)pbentley->aentryBlendA, (ASEGBL **)&pbentley->pasegBlendA);
    BuildPlainBlend(pbentley, (ENT *)pbentley->aentryBlendB, (ASEGBL **)&pbentley->pasegBlendB);
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)pbentley->PvBlendState1());
    PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL((RUNBLEND *)pbentley->PvBlendState7());
    InitLookRig(-50.0f, 50.0f, (LOOKRIG *)pbentley->PvLookRig(), pbentley, D_002BC920);
    InitJtLookRig(pbentley, 0x16);
    SetBentleyState(pbentley, 0);
}
