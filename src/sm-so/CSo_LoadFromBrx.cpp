// SPDX-License-Identifier: GPL-3.0-or-later
struct Bis;
struct BufferedStream;
#include "alloc.h"
#include "phys.h"
#include "so.h"
#include "sw.h"
#include "geom.h"
extern "C" {
u32 ReadBufferedU32(BufferedStream *stream);
int ReadBufferedS8(BufferedStream *stream);
int ReadBufferedS16(BufferedStream *stream);
int ReadBufferedS32(BufferedStream *stream);
float ReadBufferedFloat(BufferedStream *stream);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void LoadAloFromBrx(ALO *palo, BufferedStream *pbis);
struct BIS_167320;
void LoadGlobsetFromBrx(GLOBSET *pglobset, ALO *palo, BIS_167320 *pbis);
void ReadMeshFromStream(BufferedStream *stream, GEOMSHAPE *mesh);
void ReadFaceTree(Bis *, GEOMSHAPE *, void *);
void ReadBufferedRotation3(Bis *, void *);
struct MATRIX4;
void CloneGeom(GEOMSHAPE *source, MATRIX4 *transform, GEOMSHAPE *clone);
void AddSoGeomsToOxa(SO *);
void AdjustSoMomint__FP2SOf(SO *, float);
void LoadOptionsFromBrx__FPvP14BufferedStream(BASIC *pvObject, BufferedStream *pbis);
void UpdateSoRo(SO *);
struct CPloSink;
void LoadSwObjectsFromBrx(LO *ploParent, BufferedStream *pbis, CPloSink *psinkParent);
struct LO;
void SetLoGrfzon(LO *plo, int grf);
extern char g_xfIdentity[];
}
extern "C" void CSo_LoadFromBrx(SO *pso, BufferedStream *pbis)
{
    int index = 0;
    GEOM *pgeom;
    ALLOCREQ req;
    LoadAloFromBrx((ALO *)pso, pbis);
    int grfzon = ReadBufferedU32(pbis);
    LoadGlobsetFromBrx(&pso->globset, (ALO *)pso, (BIS_167320 *)pbis);
    int cgeomExtra = pso->Slot63();
    int cgeom = ReadBufferedS16(pbis);
    req.cb = (cgeom + cgeomExtra) * sizeof(GEOM);
    req.cbAlign = 0x10;
    pso->cgeom = cgeom;
    pso->ageom = (GEOM *)AllocateZeroedFrontMemory(&req);
    if (pso->cgeom > 0) {
        do {
            pgeom = &pso->ageom[index];
            pgeom->pso = pso;
            int shapeId = ReadBufferedS16(pbis);
            pgeom->pxf = (XF *)pso->PxfFromRef(shapeId);
            pgeom->alo = ReadBufferedS32(pbis);
            pgeom->loadBits.fBit48 = ReadBufferedS8(pbis);
            pgeom->loadBits.fSphere = ReadBufferedS8(pbis);
            pgeom->radius = ReadBufferedFloat(pbis);
            ReadMeshFromStream(pbis, &pgeom->shapeLocal);
            GEOMSHAPE *pshapeUsed;
            if (pgeom->pxf == 0) {
                pgeom->pxf = (XF *)g_xfIdentity;
                pgeom->shapeWorld = pgeom->shapeLocal;
                pshapeUsed = &pgeom->shapeWorld;
            } else {
                CloneGeom(&pgeom->shapeLocal, 0, &pgeom->shapeWorld);
                pshapeUsed = &pgeom->shapeWorld;
            }
            ReadFaceTree((Bis *)pbis, pshapeUsed, &pgeom->bsp);
            index++;
            pgeom->grftak = ReadBufferedU32(pbis);
            pgeom->loadBits.damage = ReadBufferedS16(pbis);
            pgeom->cfixed = ReadBufferedS16(pbis);
            pgeom->loadBits.fHidden = ReadBufferedS8(pbis);
        } while (index < pso->cgeom);
    }
    for (index = pso->cgeom; index < pso->cgeom + cgeomExtra; index++) {
        pgeom = &pso->ageom[index];
        pgeom->loadBits.damage = -10;
    }
    AddSoGeomsToOxa(pso);
    if (pso->cgeom > 0) {
        req.cb = sizeof(PHYS);
        req.cbAlign = 0x10;
        PHYS *pphys = (PHYS *)AllocateZeroedFrontMemory(&req);
        pso->pphys = pphys;
        pphys->field_0xD0 = ReadBufferedFloat(pbis);
        ReadBufferedRotation3((Bis *)pbis, pphys);
        AdjustSoMomint__FP2SOf(pso, 1.0f);
        pso->Slot64();
    }
    LoadOptionsFromBrx__FPvP14BufferedStream(pso, pbis);
    if (pso->globset.cglob != 0) {
        if (!(pso->grfSw & 1)) {
            pso->pgrfentry->grf |= 8;
        } else {
            pso->grfSw |= 8;
        }
    }
    UpdateSoRo(pso);
    LoadSwObjectsFromBrx((LO *)pso, pbis, 0);
    SetLoGrfzon(pso, grfzon);
}
