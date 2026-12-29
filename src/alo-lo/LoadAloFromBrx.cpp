// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "alo.h"
#include "alloc.h"
#include "sw.h"
#include "sly2.h"
struct Bis;
extern "C" {
int ReadBufferedU8(BufferedStream *stream);
int ReadBufferedS8(BufferedStream *stream);
int ReadBufferedS16(BufferedStream *stream);
int ReadBufferedS32(BufferedStream *stream);
float ReadBufferedFloat(BufferedStream *stream);
int ReadBufferedVector3(void *stream, void *destination);
void ReadBufferedMatrix4(BufferedStream *stream, MATRIX4 *matrix);
int ReadBufferedQuadratic(void *stream, void *destination);
int ReadBufferedRange(void *stream, void *destination);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void *PvAllocAct(int);
QW GetXfDofValue(XF *pxf, MATRIX4 *pmat);
void InsertXfAct(ALO *, XF *, ACT *);
void LoadAloIkLimbs(ALO *, Bis *);
struct SO;
extern "C" void LoadXfMirrors(SO *palo, BufferedStream *pbis);
void LoadSegChainsFromBrx(SO *pso, BufferedStream *pbis);
struct XF;
void ResetXfTimeRange(void *palo, XF *pxf);
void UpdateAloXfWorld(SO *pso);
extern char D_002CA6A0[], g_vtableActbank[], g_vtableActla[], D_002CA820[];
}
static inline XF *ReadXf(ALO *palo, BufferedStream *pbis)
{
    int id = ReadBufferedS16(pbis);
    return (XF *)palo->PxfFromRef(id);
}
extern "C" void LoadAloFromBrx(ALO *palo, BufferedStream *pbis)
{
    int ixf = 0;
    ALLOCREQ req;
    int cxf = ReadBufferedS16(pbis);
    req.cb = cxf * sizeof(XF);
    req.cbAlign = 0x10;
    palo->cxf = cxf;
    palo->axf = (XF *)AllocateZeroedFrontMemory(&req);
    {
        ACT2 *pactLookat;
        ACT4 *pactBank;
        ACT1 *pactPos;
        ACT9 *pactVec;
        int fActPos;
        int fActLookat;
        int fActBank;
        for (; ixf < palo->cxf; ixf++) {
            XF *pxf = &palo->axf[ixf];
            pxf->pxfParent = ReadXf(palo, pbis);
            pxf->dof = ReadBufferedS16(pbis);
            pxf->id = ReadBufferedS32(pbis);
            unsigned flags = ReadBufferedU8(pbis);
            if (flags & 1) {
                float gLimit = ReadBufferedFloat(pbis);
                pxf->limitHi = 1000;
                pxf->limitLo = (int)(gLimit * 1000.0f);
            } else if (flags & 2) {
                pxf->limitLo = (int)(ReadBufferedFloat(pbis) * 1000.0f);
                pxf->limitHi = (int)(ReadBufferedFloat(pbis) * 1000.0f);
            } else {
                pxf->limitLo = 1000;
                pxf->limitHi = 1000;
            }
            fActPos = flags & 4;
            if (fActPos) {
                ACT1 *pactNew = (ACT1 *)PvAllocAct(sizeof(ACT1));
                pactNew->act.vtable = D_002CA820;
                pactNew->act.kind = 1;
                pactNew->field_0x1C = 2;
                pactPos = pactNew;
                pactPos->act.xfk = ReadBufferedS8(pbis);
            }
            fActLookat = flags & 8;
            if (fActLookat) {
                ACT2 *pactNew = (ACT2 *)PvAllocAct(sizeof(ACT2));
                pactNew->act.kind = 2;
                pactNew->act.vtable = g_vtableActla;
                pactLookat = pactNew;
                pactLookat->act.xfk = ReadBufferedS8(pbis);
                pactLookat->sLookat = ReadBufferedFloat(pbis);
                ReadBufferedQuadratic(pbis, &pactLookat->clqPan);
                ReadBufferedRange(pbis, &pactLookat->lmPan);
                ReadBufferedQuadratic(pbis, &pactLookat->clqTilt);
                ReadBufferedRange(pbis, &pactLookat->lmTilt);
                pactLookat->priorityLookat = ReadBufferedS8(pbis);
                pactLookat->priorityRest = ReadBufferedS8(pbis);
                pactLookat->oidTarget = ReadBufferedS32(pbis);
            }
            fActBank = flags & 0x10;
            if (fActBank) {
                ACT4 *pactNew = (ACT4 *)PvAllocAct(sizeof(ACT4));
                pactNew->act.kind = 4;
                pactNew->act.vtable = g_vtableActbank;
                pactBank = pactNew;
                pactBank->act.xfk = ReadBufferedS8(pbis);
                pactBank->uBank = ReadBufferedFloat(pbis);
                pactBank->dtPredict = ReadBufferedFloat(pbis);
            }
            int fActVec = flags & 0x20;
            if (fActVec) {
                ACT9 *pactNew = (ACT9 *)PvAllocAct(sizeof(ACT9));
                pactNew->act.vtable = D_002CA6A0;
                pactNew->act.kind = 9;
                pactNew->act.xfk = 0x14;
                pactVec = pactNew;
                ReadBufferedVector3(pbis, &pactVec->vec20);
            }
            switch (pxf->dof) {
            case 0:
            case 13:
            case 15:
                ReadBufferedMatrix4(pbis, &pxf->mat);
                break;
            case 8:
            case 14:
                memset(&pxf->mat, 0, sizeof(MATRIX4));
                pxf->mat.mat[3][3] = 1.0f;
                pxf->mat.mat[2][2] = 1.0f;
                pxf->mat.mat[1][1] = 1.0f;
                pxf->mat.mat[0][0] = 1.0f;
                pxf->pxfSource = ReadXf(palo, pbis);
                pxf->mat.mat[3][0] = -pxf->pxfSource->mat.mat[3][0];
                pxf->mat.mat[3][1] = -pxf->pxfSource->mat.mat[3][1];
                pxf->mat.mat[3][2] = -pxf->pxfSource->mat.mat[3][2];
                break;
            default:
                ReadBufferedMatrix4(pbis, &pxf->mat);
                QW value = GetXfDofValue(pxf, &pxf->mat);
                pxf->field_0xE0 = value;
                pxf->posGoal = value;
                break;
            }
            ResetXfTimeRange(palo, pxf);
            if (fActPos) {
                pactPos->act.palo = palo;
                pactPos->act.pxf = pxf;
                pactPos->act.priority = -1;
                pactPos->posTarget = GetXfDofValue(pxf, &pxf->mat);
                InsertXfAct(palo, pxf, &pactPos->act);
            }
            if (fActLookat) {
                pactLookat->act.palo = palo;
                pactLookat->act.pxf = pxf;
                pactLookat->act.priority = pactLookat->priorityRest;
                pactLookat->posTarget = GetXfDofValue(pxf, &pxf->mat);
                InsertXfAct(palo, pxf, &pactLookat->act);
            }
            if (fActBank) {
                pactBank->act.palo = palo;
                pactBank->act.pxf = pxf;
                pactBank->act.priority = -1;
                InsertXfAct(palo, pxf, &pactBank->act);
            }
            if (fActVec) {
                pactVec->act.palo = palo;
                pactVec->act.pxf = pxf;
                pactVec->act.priority = -1;
                InsertXfAct(palo, pxf, &pactVec->act);
            }
        }
    }
    UpdateAloXfWorld(palo);
    LoadAloIkLimbs(palo, (Bis *)pbis);
    LoadXfMirrors(palo, pbis);
    LoadSegChainsFromBrx(palo, pbis);
    palo->pxfLinear = ReadXf(palo, pbis);
    palo->pxfAngular = ReadXf(palo, pbis);
    palo->pxfRoot = ReadXf(palo, pbis);
    if (palo->cxf > 0) {
        if (!(palo->grfSw & 1)) {
            s32 grfEntry = palo->pgrfentry->grf;
            palo->pgrfentry->grf = grfEntry & ~0x20;
            return;
        }
        s32 grfSw = palo->grfSw;
        palo->grfSw = grfSw & ~0x20;
    }
}
