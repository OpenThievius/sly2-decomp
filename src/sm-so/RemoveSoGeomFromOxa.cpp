#include "sly2.h"
#include "so.h"
#include "oxa.h"
#include "geom.h"
#include "sw.h"
struct DL;
extern "C" int FFindDlEntry(DL *pdl, void *pv);
struct DL;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" int FIsDlEmpty__FP2DL(DL *);
struct LO;
extern "C" void RemoveSafePointsOfLo(void *sw, LO *lo, GEOM *geom);
extern "C" void DiscardSoXps(SO *);
extern "C" void func_001F5078(SO *);
extern "C" SW B_003DD490;

/* Takes a shape out of the object's collision list; an object that shares another's list drops it once none of its shapes are in it. */
void RemoveSoGeomFromOxa(SO *pso, GEOM *pgeom)
{
    if (pso->poxa == 0 || FFindDlEntry(&pso->poxa->dlGeom, pgeom) == 0)
        return;
    RemoveDlEntry(&pso->poxa->dlGeom, pgeom);
    if (pgeom->grf & (0x8000UL << 36))
        RemoveSafePointsOfLo(&B_003DD490, 0, pgeom);
    DiscardSoXps(pso);
    if (FIsDlEmpty__FP2DL(&pso->poxa->dlGeom) != 0) {
        OXA *poxa = pso->poxa;
        poxa->owner->poxa = 0;
        pso->poxa = 0;
        FreeSwPoxa(&B_003DD490, poxa);
    } else if (pso->poxa->owner != pso) {
        int igeom = pso->cgeom;
        for (;;) {
            igeom--;
            if (igeom >= 0) {
                if (FFindDlEntry(&pso->poxa->dlGeom, (GEOM *)(igeom * sizeof(GEOM) + (uptr)pso->ageom)) == 0)
                    continue;
                break;
            } else {
                pso->poxa = 0;
                break;
            }
        }
    }
    if (pso->FIsLocked() == 0)
        func_001F5078(pso);
}
