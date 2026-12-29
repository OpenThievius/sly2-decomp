#include "sly2.h"
#include "carrythrow.h"
struct ALO;
struct ASEGBL;
extern "C" void EnsureAsegBlendDynamic(ALO *paloRoot, int cbBl, int cbl, void *abl, int cmrsgc, const int *aibMrsg, const int *acmrsg, ASEGBL **ppasegbl);
extern "C" void CarryThrow_EnsureBlends(CARRYTHROW* pcarry)
{
    EnsureAsegBlendDynamic((ALO *)pcarry->pjtOwner, 0xC, 2, pcarry->ablHold, 0, 0, 0, (ASEGBL **)&pcarry->pasegblHold);
    EnsureAsegBlendDynamic((ALO *)pcarry->pjtOwner, 0xC, 4, pcarry->ablAim, 0, 0, 0, (ASEGBL **)&pcarry->pasegblAim);
    EnsureAsegBlendDynamic((ALO *)pcarry->pjtOwner, 0xC, 2, pcarry->ablThrow, 0, 0, 0, (ASEGBL **)&pcarry->pasegblThrow);
}
