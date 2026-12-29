#include "sly2.h"
#include "so.h"
extern "C" void InitLo(SO *);
extern "C" void SetAloFreezeMode(LO *plo, int freezeMode);
void InitDl(DL *, int);
extern float D_FLT_002C3B90;
extern "C" void InitSo(SO *so)
{
    InitLo(so);
    SetAloFreezeMode(so, 0);
    InitDl(&so->dlChild, LO_DLE_SIBLING_OFFSET);
    so->bGrfso[0] = -10;
    so->bGrfso[1] = -20;
    so->uFade = 1.0f;
    so->field_0x13C = D_FLT_002C3B90;
    u64 bit = so->psoParent ? (so->psoParent->grfso >> 35) & 1 : 1;
    so->field_0x140 = -1;
    so->grfso = (so->grfso & ~(1UL << 35)) | (bit << 35);
}
