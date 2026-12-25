// SPDX-License-Identifier: GPL-3.0-or-later
struct Bis;
#include "alloc.h"
#include "phys.h"
#include "so.h"
#include "sw.h"
struct GEOMDATA { int word[6]; };
struct SOREC {
    void *shape; void *owner; float field8; int fieldC;
    int field10; short field14; u64 flagA : 1; u64 flagB : 1; u64 flagC : 1;
    int field18; int field1C; u8 unknown_0x20[0x48]; int field68[4]; GEOMDATA geomSource; GEOMDATA geomCopy; u8 unknown_0xA8[8];
};
extern "C" {
int ReadBufferedU32(Bis *);
int ReadBufferedS8(Bis *);
int ReadBufferedS16(Bis *);
int ReadBufferedS32(Bis *);
float ReadBufferedFloat(Bis *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void LoadAloFromBrx(SO *, Bis *);
void LoadGlobsetFromBrx(void *, SO *, Bis *);
void ReadMeshFromStream(Bis *, GEOMDATA *);
void ReadFaceTree(Bis *, GEOMDATA *, void *);
void ReadBufferedRotation3(Bis *, void *);
void CloneGeom(GEOMDATA *, int, GEOMDATA *);
void AddSoGeomsToOxa(SO *);
void AdjustSoMomint__FP2SOf(SO *, float);
void LoadOptionsFromBrx__FPvP14BufferedStream(SO *, Bis *);
void func_001F2500(SO *);
void LoadSwObjectsFromBrx(SO *, Bis *, int);
int SetLoGrfzon(SO *, int);
extern char D_002C44F0[];
}
extern "C" void CSo_LoadFromBrx(SO *pso, Bis *pbis)
{
    int index = 0;
    SOREC *rec;
    ALLOCREQ req;
    LoadAloFromBrx(pso, pbis);
    int grfzon = ReadBufferedU32(pbis);
    LoadGlobsetFromBrx(&pso->globset, pso, pbis);
    int extra = pso->Slot63();
    int count = ReadBufferedS16(pbis);
    req.cb = (count + extra) * 0xB0;
    req.cbAlign = 0x10;
    pso->cgeom = count;
    pso->ageom = (GEOM *)AllocateZeroedFrontMemory(&req);
    if (pso->cgeom > 0) {
        do {
            rec = &((SOREC *)pso->ageom)[index];
            rec->owner = pso;
            int shapeId = ReadBufferedS16(pbis);
            rec->shape = pso->PxfFromRef(shapeId);
            rec->fieldC = ReadBufferedS32(pbis);
            rec->flagA = ReadBufferedS8(pbis);
            rec->flagB = ReadBufferedS8(pbis);
            rec->field8 = ReadBufferedFloat(pbis);
            ReadMeshFromStream(pbis, &rec->geomSource);
            GEOMDATA *geomUsed;
            if (rec->shape == 0) {
                rec->shape = D_002C44F0;
                rec->geomCopy = rec->geomSource;
                geomUsed = &rec->geomCopy;
            } else {
                CloneGeom(&rec->geomSource, 0, &rec->geomCopy);
                geomUsed = &rec->geomCopy;
            }
            ReadFaceTree(pbis, geomUsed, rec->field68);
            index++;
            rec->field18 = ReadBufferedU32(pbis);
            rec->field14 = ReadBufferedS16(pbis);
            rec->field1C = ReadBufferedS16(pbis);
            rec->flagC = ReadBufferedS8(pbis);
        } while (index < pso->cgeom);
    }
    index = pso->cgeom;
    if (index < index + extra) {
        int offset = index * 0xB0;
        do {
            index++;
            rec = (SOREC *)((uptr)pso->ageom + offset);
            rec->field14 = -10;
            offset += 0xB0;
        } while (index < pso->cgeom + extra);
    }
    AddSoGeomsToOxa(pso);
    if (pso->cgeom > 0) {
        req.cb = 0xE0;
        req.cbAlign = 0x10;
        PHYS *momint = (PHYS *)AllocateZeroedFrontMemory(&req);
        pso->pphys = momint;
        momint->field_0xD0 = ReadBufferedFloat(pbis);
        ReadBufferedRotation3(pbis, momint);
        AdjustSoMomint__FP2SOf(pso, 1.0f);
        pso->Slot64();
    }
    LoadOptionsFromBrx__FPvP14BufferedStream(pso, pbis);
    if (pso->globset.cglob != 0) {
        u32 grf = pso->grfSw;
        if ((grf ^ 1) & 1) {
            pso->pgrfentry->grf |= 8;
        } else {
            pso->grfSw = grf | 8;
        }
    }
    func_001F2500(pso);
    LoadSwObjectsFromBrx(pso, pbis, 0);
    SetLoGrfzon(pso, grfzon);
}
