// SPDX-License-Identifier: GPL-3.0-or-later
// Copies and transforms of collision shapes (vertices and faces), and the search for the edges at a vertex.
// Retail 0X166270-0X166920: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "alloc.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "matrix3q.h"
#include "microprograms.h"
#include "stackframe.h"
#include "geom.h"
#include "bsp.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority g++ gives static constructors without one
#define DESTROY_STACK_FRAME 2       // CStackFrame_Destructor's flag for an object on the stack
#define QUADWORD_BYTES 0x10
#define MAX_PRUNED_NODES 0x1555
#define PRUNE_BSP_SPLIT 2           // PruneBsp's result when the answer is the list of nodes it filled
#define BSP_NODE_BYTES 12
#define INVERSE_OF_THREE 0xAAAAAAAB // times 3 is 1 modulo 2^32: a node count from a byte length, with a shift by 2

extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);

extern "C" void InitPlaneFromNormalPos(GEOMSURF *, QW, QW);

static inline ALLOCREQ *Aligned(ALLOCREQ *request)
{
    request->cbAlign = 0x10;
    return request;
}

// Copies a shape's vertices and faces into new memory, moved by the matrix when there is one.
extern "C" void CloneGeom(GEOMSHAPE *source, MATRIX4 *transform, GEOMSHAPE *clone)
{
    ALLOCREQ request;
    clone->cpos = source->cpos;
    request.cb = source->cpos * QUADWORD_BYTES;
    clone->apos = (QW *)PvAllocSwCopyImpl__FiPv(Aligned(&request), source->apos);
    clone->csurf = source->csurf;
    request.cb = source->csurf * sizeof(GEOMSURF);
    clone->asurf = (GEOMSURF *)PvAllocSwCopyImpl__FiPv(Aligned(&request), source->asurf);
    clone->cedge = source->cedge;
    clone->aedge = source->aedge;
    if (transform != 0) {
        MATRIX4 mat = *transform;
        for (int index = 0; index < clone->cpos; index++) {
            QW *vertex = &clone->apos[index];
            *vertex = TransformPoint(*vertex, mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
        }
        for (int index = 0; index < clone->csurf; index++) {
            GEOMSURF *face = &clone->asurf[index];
            QW *rows = mat.row;
            QW rotated = TransformVector(face->normal, rows[0], rows[1], rows[2]);
            QW unit = ScaleByReciprocalX(rotated, SqrtX(DotProduct(rotated, rotated)));
            InitPlaneFromNormalPos(face, unit, clone->apos[face->ipos]);
        }
    }
}

// Transforms an array of points, two in flight at a time: the even one ends while the odd one starts.
extern "C" void TransformPoints(const MATRIX4 *transform, int count, const QW *source, QW *destination)
{
    if (count == 0)
        return;
    LoadPointEven(*source);
    source++;
    QW *destinationEnd = destination + count;
    LoadPointMatrix(*transform);
    StartPointEven();
    LoadPointOdd(*source);
    for (;;) {
        source++;
        StartPointOdd();
        *destination++ = FinishPointEven();
        if (destination == destinationEnd)
            break;
        LoadPointEven(*source);
        source++;
        StartPointEven();
        *destination++ = FinishPointOdd();
        if (destination == destinationEnd)
            break;
        LoadPointOdd(*source);
    }
}

/* the transpose of mat, lane w zero, into out */
static inline void TransposeMatrix3(MATRIX3Q *out, const MATRIX3Q &mat)
{
    MATRIX3Q result;
    QW rowX = mat.row[0];
    QW rowY = mat.row[1];
    QW rowZ = mat.row[2];
    QW lowXy, highXy, lowZ, highZ;
    InterleaveRows3(rowX, rowY, rowZ, &lowXy, &highXy, &lowZ, &highZ);
    QW columnX, columnY, columnZ;
    JoinColumns3(lowXy, highXy, lowZ, highZ, &columnX, &columnY, &columnZ);
    result.row[0] = columnX;
    out->row[0] = result.row[0];
    result.row[1] = columnY;
    out->row[1] = result.row[1];
    result.row[2] = columnZ;
    out->row[2] = result.row[2];
}

// Moves a shape into another space: its vertices by the matrix, its face normals by the inverse transpose, with each plane's
// distance taken from a vertex of the face (microprogram 0x150).
extern "C" void TransformGeom(const MATRIX4 *transform, GEOMSHAPE *source, GEOMSHAPE *destination)
{
    if (source->apos == destination->apos)
        return;
    TransformPoints(transform, source->cpos, source->apos, destination->apos);
    MATRIX3Q normal;
    MATRIX3Q transposed;
    MATRIX3Q inverse;
    InvertMatrix3(&inverse, (const MATRIX3Q *)transform);
    TransposeMatrix3(&transposed, inverse);
    normal = transposed;
    if (source->csurf > 0) {
        register QW normalX asm("vf1"); // vcallms-abi-ok: 0x1664A0 microprogram 0x150 input, the inverse transpose
        register QW normalY asm("vf2"); // vcallms-abi-ok: 0x1664A0 microprogram 0x150 input
        register QW normalZ asm("vf3"); // vcallms-abi-ok: 0x1664A0 microprogram 0x150 input
        register QW pos asm("vf4");     // vcallms-abi-ok: 0x1664A0 microprogram 0x150 input, a transformed vertex of the surface
        register QW plane asm("vf5");   // vcallms-abi-ok: 0x1664A0 microprogram 0x150 input and result, the surface's plane
        QW nextPos, nextPlane;
        GEOMSURF *face = source->asurf;
        GEOMSURF *movedFace = destination->asurf;
        GEOMSURF *lastFace = movedFace + source->csurf - 1;

        normalX = normal.row[0];
        normalY = normal.row[1];
        normalZ = normal.row[2];
        plane = face->normal;
        pos = destination->apos[face->ipos];
        face++;
        for (;;) {
            asm volatile("vcallms 0x150" : : "j"(normalX), "j"(normalY), "j"(normalZ), "j"(pos), "j"(plane)); // vcallms-abi-ok: 0x1664A0 microprogram 0x150 call
            if (movedFace < lastFace) {
                nextPlane = face->normal;
                nextPos = destination->apos[face->ipos];
                face++;
            }
            int status;
            asm volatile("cfc2.i %0, $vi0" : "=r"(status), "=j"(plane)); // vcallms-abi-ok: 0x1664A0 microprogram 0x150 result read
            movedFace->normal = plane;
            if (movedFace == lastFace)
                break;
            movedFace++;
            pos = nextPos;
            plane = nextPlane;
        }
    }
}

extern "C" {
s32 PruneBsp__FP3BSPP6VECTORfPP3BSP(s32, s32, s128, sptr *, sptr *, f32);
sptr AllocateBackMemory(s32 *);

// Collects the edges that end at a vertex, each once and at most maxEdges of them; gives how many it found. The faces searched
// are those of the BSP nodes within 1.0 of the vertex.
s32 CedgeFindAtPos(GEOMSHAPE *vertices, GEOMBSP *tree, s32 vertex, s32 maxEdges, GEOMEDGE **edges) {
    s8 frame[0x10];
    ALLOCREQ request;
    sptr pruned[2]; // the node count allowed, then the end of the node list
    CStackFrame_Construct(frame);
    s32 treeCount = tree->field_0x4;
    s32 count;
    if (treeCount <= MAX_PRUNED_NODES - 1) count = treeCount; else count = MAX_PRUNED_NODES;
    pruned[0] = count;
    s32 bytes = count * BSP_NODE_BYTES;
    s32 *requestWords = (s32 *)&request;
    request.cb = bytes;
    requestWords[1] = 0x10;
    sptr nodes = AllocateBackMemory(requestWords);
    pruned[1] = nodes;
    if (PruneBsp__FP3BSPP6VECTORfPP3BSP((s32)tree->absp, 0x7FFFFFFF, *(s128 *)&vertices->apos[vertex], &pruned[0], &pruned[1], 1.0f) != PRUNE_BSP_SPLIT) {
        CStackFrame_Destructor(frame, DESTROY_STACK_FRAME);
        return 0;
    }
    s32 index = 0;
    s32 nodeCount = (((s32)(pruned[1] - nodes)) * (s32)INVERSE_OF_THREE) >> 2;
    s32 found = 0;
    if (nodeCount > 0) {
        for (; index < nodeCount; index++) {
            BSP *node = (BSP *)(nodes + index * BSP_NODE_BYTES);
            GEOMEDGE *edge = node->psurf->apedgeFirst[0];
            if (edge == 0) continue;
            GEOMEDGE **slot = (GEOMEDGE **)(found * 4 + (sptr)edges);
            while (edge != 0) {
                if (vertex == edge->aipos[0] || vertex == edge->aipos[1]) {
                    s32 scan;
                    for (scan = 0; scan < found; scan++) {
                        if (edge == edges[scan]) break;
                    }
                    if (scan >= found && found < maxEdges) {
                        *slot = edge;
                        slot++;
                        found++;
                    }
                }
                edge = edge->apedgeNext[0];
            }
        }
    }
    CStackFrame_Destructor(frame, DESTROY_STACK_FRAME);
    return found;
}
}

extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern s32 B_004520A8;
extern s32 B_004520D0;
extern s32 B_004520F8;
extern s32 B_00452120;
extern s32 B_00452148;
extern s32 B_00452170;

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void StaticInitSlotheaps_1667c8(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {
void func_00166900(void) {
    StaticInitSlotheaps_1667c8(1, STATIC_INIT_PRIORITY);
}
}
