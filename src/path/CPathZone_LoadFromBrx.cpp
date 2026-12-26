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
void ReadBufferedVector3(BufferedStream *, VECTOR *);
float ReadBufferedFloat(BufferedStream *);
int ReadBufferedU16(BufferedStream *);
int ReadBufferedU8(BufferedStream *);
void HookupCg__FP2CG(void *);
}
extern SW B_003DD490;
// Both loops are plain `for` loops with their own counters: gcc splits the first iteration of the vertex loop itself (a hand-split `k = i +
// 1` / do-while is not needed), and the edge loop's 3-slot countdown has its own counter, since reusing the vertex loop's inner counter
// swapped $s1 and $s2.
extern "C" void CPathZone_LoadFromBrx(PATHZONE *zone, BufferedStream *stream)
{
    ALLOCREQ request;
    int index;
    int linkIndex;
    int edgeIndex;
    LoadXfmFromBrx(zone, stream);
    zone->cg.ccgv = ReadBufferedU16(stream);
    request.cb = zone->cg.ccgv * sizeof(CGV);
    request.cbAlign = 0x10;
    zone->cg.acgv = (CGV *)AllocateZeroedFrontMemory(&request);
    zone->cg.ccgf = ReadBufferedU16(stream);
    request.cb = zone->cg.ccgf * sizeof(CGF);
    request.cbAlign = 0x10;
    zone->cg.acgf = (CGF *)AllocateZeroedFrontMemory(&request);
    for (index = 0; index < zone->cg.ccgv; index++) {
        CGV *vertex = &zone->cg.acgv[index];
        ReadBufferedVector3(stream, (VECTOR *)&vertex->pos);
        vertex->cedge = ReadBufferedU8(stream);
        request.cb = vertex->cedge * sizeof(CGVEDGE) + sizeof(CGVEDGE);
        request.cbAlign = 0x10;
        vertex->aedge = (CGVEDGE *)PvAllocSwImpl__Fi(&request);
        for (linkIndex = 0; linkIndex < vertex->cedge; linkIndex++) {
            CGVEDGE *link = &vertex->aedge[linkIndex];
            link->pcgvTo = &zone->cg.acgv[ReadBufferedU16(stream)];
        }
    }
    for (edgeIndex = 0; edgeIndex < zone->cg.ccgf; edgeIndex++) {
        CGV **slot = zone->cg.acgf[edgeIndex].apcgv;
        int remaining = 2;
        do {
            remaining--;
            *slot = &zone->cg.acgv[ReadBufferedU16(stream)];
            slot++;
        } while (remaining >= 0);
    }
    zone->cg.ccge = ReadBufferedU16(stream);
    request.cb = zone->cg.ccge * sizeof(CGE);
    request.cbAlign = 0x10;
    zone->cg.acge = (CGE *)AllocateZeroedFrontMemory(&request);
    for (index = 0; index < zone->cg.ccge; index++) {
        CGE *point = &zone->cg.acge[index];
        point->xNormal = ReadBufferedFloat(stream);
        point->yNormal = ReadBufferedFloat(stream);
        point->gDist = ReadBufferedFloat(stream);
        point->aicge[0] = ReadBufferedU16(stream);
        point->aicge[1] = ReadBufferedU16(stream);
    }
    HookupCg__FP2CG(&zone->cg.ccgv);
    if (zone->oid == 0x2CA)
        B_003DD490.ploPathzoneDefault = (LO *)zone;
    B_003DD490.stamp++;
    zone->stamp = B_003DD490.stamp;
}
