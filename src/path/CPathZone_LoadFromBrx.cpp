// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "alloc.h"
#include "pathzone.h"
struct BufferedStream;
extern "C" {
void LoadXfmFromBrx(void *, BufferedStream *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
int ReadBufferedVector3(void *stream, void *destination);
float ReadBufferedFloat(BufferedStream *);
u16 ReadBufferedU16(BufferedStream *stream);
int ReadBufferedU8(BufferedStream *);
void HookupCg__FP2CG(CG *);
}
extern SW B_003DD490;
extern "C" void CPathZone_LoadFromBrx(PATHZONE *zone, BufferedStream *stream)
{
    ALLOCREQ request;
    LoadXfmFromBrx(zone, stream);
    zone->cg.ccgv = ReadBufferedU16(stream);
    request.cb = zone->cg.ccgv * sizeof(CGV);
    request.cbAlign = 0x10;
    zone->cg.acgv = (CGV *)AllocateZeroedFrontMemory(&request);
    zone->cg.ccgf = ReadBufferedU16(stream);
    request.cb = zone->cg.ccgf * sizeof(CGF);
    request.cbAlign = 0x10;
    zone->cg.acgf = (CGF *)AllocateZeroedFrontMemory(&request);
    for (int index = 0; index < zone->cg.ccgv; index++) {
        CGV *vertex = &zone->cg.acgv[index];
        ReadBufferedVector3(stream, (VECTOR *)&vertex->pos);
        vertex->cedge = ReadBufferedU8(stream);
        request.cb = vertex->cedge * sizeof(CGVEDGE) + sizeof(CGVEDGE);
        request.cbAlign = 0x10;
        vertex->aedge = (CGVEDGE *)PvAllocSwImpl__Fi(&request);
        for (int linkIndex = 0; linkIndex < vertex->cedge; linkIndex++) {
            CGVEDGE *link = &vertex->aedge[linkIndex];
            link->pcgvTo = &zone->cg.acgv[ReadBufferedU16(stream)];
        }
    }
    for (int faceIndex = 0; faceIndex < zone->cg.ccgf; faceIndex++) {
        CGV **slot = zone->cg.acgf[faceIndex].apcgv;
        for (int corner = 0; corner < 3; corner++) {
            *slot = &zone->cg.acgv[ReadBufferedU16(stream)];
            slot++;
        }
    }
    zone->cg.ccge = ReadBufferedU16(stream);
    request.cb = zone->cg.ccge * sizeof(CGE);
    request.cbAlign = 0x10;
    zone->cg.acge = (CGE *)AllocateZeroedFrontMemory(&request);
    for (int index = 0; index < zone->cg.ccge; index++) {
        CGE *pcge = &zone->cg.acge[index];
        pcge->xNormal = ReadBufferedFloat(stream);
        pcge->yNormal = ReadBufferedFloat(stream);
        pcge->gDist = ReadBufferedFloat(stream);
        pcge->aicge[0] = ReadBufferedU16(stream);
        pcge->aicge[1] = ReadBufferedU16(stream);
    }
    HookupCg__FP2CG(&zone->cg);
    if (zone->oid == 0x2CA)
        B_003DD490.ploPathzoneDefault = (LO *)zone;
    B_003DD490.stamp++;
    zone->stamp = B_003DD490.stamp;
}
