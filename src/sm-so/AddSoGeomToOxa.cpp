#include "sly2.h"
#include "so.h"
#include "oxa.h"
#include "geom.h"
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
void EnsureSoOxa(SO *);
struct DL;
int FFindDlEntry(DL *pdl, void *pv);
struct DL;
void MarkSoOxaDirty(SO *);
void UpdateGeomShapeWorld(struct GEOM *pgeom);
void func_001F5078(SO *);
}

extern "C" void AddSoGeomToOxa(SO *pso, GEOM *pgeom)
{
    EnsureSoOxa(pso);
    if (FFindDlEntry(&pso->poxa->dlGeom, pgeom)) {
        return;
    }
    AppendDlEntry(&pso->poxa->dlGeom, pgeom);
    pgeom->generationBound = -1;
    XF *pxf = pgeom->pxf;
    pgeom->matWorld = pxf->matWorld;
    pgeom->generationMat = pxf->generation;
    MarkSoOxaDirty(pso);
    UpdateGeomShapeWorld(pgeom);
    if (!pso->FIsLocked()) {
        func_001F5078(pso);
    }
}
