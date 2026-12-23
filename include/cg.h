/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CG, the path graph of a pathzone (its vertices, faces and edges, built by SetupDefaultPathzone and CPathZone_LoadFromBrx, hooked up
   by HookupCg, searched by PcgtPointInCgSafe and FindPathAStar): six words, a count and an array each. The pathzone holds one at
   0xE0. CGV is the vertex (0x20 bytes: IcgvFromPcgv shifts the pointer difference by 5), CGE the edge (0x10 bytes: PcgtPointInCgSafe
   steps through the array as its nodes). C and C++. */
#ifndef SLY2_CG_H
#define SLY2_CG_H
#include "types.h"

struct CGV;

/* a neighbour of a vertex and the xy distance to it */
struct CGVEDGE {
    struct CGV *pcgvTo;
    f32 dist;
};

struct CGV {
    /* 0x00 */ QW pos;
    /* 0x10 */ s32 cedge;
    /* 0x14 */ struct CGVEDGE *aedge;
    u8 unknown_0x18[0x8];
};

/* a face: a triangle of three vertices (SetupDefaultPathzone builds two, CposFindPath reads the one PcgtPointInCgSafe finds) */
struct CGF {
    struct CGV *apcgv[3];
};

/* a node of the graph's BSP: a line in the xy plane and the child on each side of it. A child with bit 15 set is a leaf, a face index in
   its low 14 bits; bit 14 marks a leaf inside the graph. SetupDefaultPathzone fills one, PcgtPointInCgSafe walks them */
struct CGE {
    /* 0x0 */ f32 xNormal;
    /* 0x4 */ f32 yNormal;
    /* 0x8 */ f32 gDist;
    /* 0xC */ u16 aicge[2]; /* the child behind the line, then the one in front: PcgtPointInCgSafe; ClsgClipEdgeToCg indexes the pair */
};

struct CG {
    /* 0x00 */ s32 ccgv;       /* SetupDefaultPathzone, CPathZone_LoadFromBrx: the vertex count */
    /* 0x04 */ struct CGV *acgv; /* the vertices: IcgvFromPcgv subtracts it from a vertex pointer */
    /* 0x08 */ s32 ccgf;       /* the face count */
    /* 0x0C */ struct CGF *acgf; /* the faces */
    /* 0x10 */ s32 ccge;       /* the edge count: PcgtPointInCgSafe */
    /* 0x14 */ struct CGE *acge; /* the edges: FFindClosestPointInCg passes it as the first node to PcgtPointInCgSafe */
};
#endif
