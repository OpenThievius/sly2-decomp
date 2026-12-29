#include "sly2.h"
#include "lookrig.h"
extern "C" void EnsureAsegBlendDynamic(ALO *paloRoot, int cbBl, int cbl, void *abl, int cmrsgc, const int *aibMrsg, const int *acmrsg, ASEGBL **ppasegbl);
extern "C" void InitLookRig(float gUnused, float zStart, LOOKRIG *plookrig, JT *pjt, QW vecLook)
{
    plookrig->pjt = pjt;
    plookrig->vecTarget = vecLook;
    plookrig->rMin = zStart;
    plookrig->state = -1;
    for (unsigned irec = 0; irec < 6; irec++) {
        LOOKRIGENTRY *pentry = &plookrig->aentry[irec];
        EnsureAsegBlendDynamic((ALO *)plookrig->pjt, 0xC, 2, pentry, 0, 0, 0, (ASEGBL **)&pentry->paseg);
    }
}
