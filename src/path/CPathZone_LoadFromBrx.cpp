// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
struct BufferedStream;
struct AllocRequest { int size; int alignment; };
struct PathVertex;
struct PathLink { PathVertex *vertex; int field4; };
struct PathVertex { VECTOR position; int linkCount; PathLink *links; int field18; int field1C; };
struct PathEdge { PathVertex *vertices[3]; };
struct PathPoint { float x; float y; float z; short field0C; short field0E; };
struct CPathZone {
    char field00[0x18];
    int kind;
    char field1C[0xE0 - 0x1C];
    int vertexCount;
    PathVertex *vertices;
    int edgeCount;
    PathEdge *edges;
    int pointCount;
    PathPoint *points;
    char fieldF8[0x114 - 0xF8];
    int serial;
};
extern "C" {
void LoadXfmFromBrx(void *, BufferedStream *);
void *AllocateZeroedFrontMemory(AllocRequest *);
void *PvAllocSwImpl__Fi(AllocRequest *);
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
extern "C" void CPathZone_LoadFromBrx(CPathZone *zone, BufferedStream *stream)
{
    AllocRequest request;
    int index;
    int linkIndex;
    int edgeIndex;
    LoadXfmFromBrx(zone, stream);
    zone->vertexCount = ReadBufferedU16(stream);
    request.size = zone->vertexCount * sizeof(PathVertex);
    request.alignment = 0x10;
    zone->vertices = (PathVertex *)AllocateZeroedFrontMemory(&request);
    zone->edgeCount = ReadBufferedU16(stream);
    request.size = zone->edgeCount * sizeof(PathEdge);
    request.alignment = 0x10;
    zone->edges = (PathEdge *)AllocateZeroedFrontMemory(&request);
    for (index = 0; index < zone->vertexCount; index++) {
        PathVertex *vertex = &zone->vertices[index];
        ReadBufferedVector3(stream, &vertex->position);
        vertex->linkCount = ReadBufferedU8(stream);
        request.size = vertex->linkCount * sizeof(PathLink) + sizeof(PathLink);
        request.alignment = 0x10;
        vertex->links = (PathLink *)PvAllocSwImpl__Fi(&request);
        for (linkIndex = 0; linkIndex < vertex->linkCount; linkIndex++) {
            PathLink *link = &vertex->links[linkIndex];
            link->vertex = &zone->vertices[ReadBufferedU16(stream)];
        }
    }
    for (edgeIndex = 0; edgeIndex < zone->edgeCount; edgeIndex++) {
        PathVertex **slot = zone->edges[edgeIndex].vertices;
        int remaining = 2;
        do {
            remaining--;
            *slot = &zone->vertices[ReadBufferedU16(stream)];
            slot++;
        } while (remaining >= 0);
    }
    zone->pointCount = ReadBufferedU16(stream);
    request.size = zone->pointCount * sizeof(PathPoint);
    request.alignment = 0x10;
    zone->points = (PathPoint *)AllocateZeroedFrontMemory(&request);
    for (index = 0; index < zone->pointCount; index++) {
        PathPoint *point = &zone->points[index];
        point->x = ReadBufferedFloat(stream);
        point->y = ReadBufferedFloat(stream);
        point->z = ReadBufferedFloat(stream);
        point->field0C = ReadBufferedU16(stream);
        point->field0E = ReadBufferedU16(stream);
    }
    HookupCg__FP2CG(&zone->vertexCount);
    if (zone->kind == 0x2CA)
        B_003DD490.ploPathzoneDefault = (LO *)zone;
    B_003DD490.stamp++;
    zone->serial = B_003DD490.stamp;
}
