/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BSP, a node of a shape's tree as GEOMBSP::absp (geom.h) keeps them, 0xC bytes, and CBSP, a node of its collision tree (BSPC::pcbsp,
   bspzone.h). ReadFaceTree reads the BSP nodes, PruneBsp copies those a sphere
   reaches, ClsgClipEdgeToBsp and CedgeFindAtPos search them; CloneBspc copies a whole tree and moves its pointers. The static nodes with the
   same words are 16 bytes apart (STATICBSPNODE, bspnode.h). The names are in
   retail's mangled PruneBsp__FP3BSP... and PcgtPointInCbspQuick__FP4CBSP..., the field names are ours. C and C++. */
#ifndef SLY2_BSP_H
#define SLY2_BSP_H
#include "types.h"

struct BSP {
    /* 0x0 */ struct BSP *pbspNeg;
    /* 0x4 */ struct BSP *pbspPos;
    /* 0x8 */ struct GEOMSURF *psurf; /* the face whose plane splits them (geom.h): CloneBspc keeps the static one and moves the others with the clone */
};
struct CBSP {
    /* 0x0 */ struct CBSP *pcbspNeg;
    /* 0x4 */ struct CBSP *pcbspPos;
    /* 0x8 */ QW *ppln;             /* the plane: PcgtPointInCbspQuick, PcgtPointInCbsp */
};

/* how near a plane a point may be and count as on it */
#define BSP_PLANE_EPSILON 0.0001f

/* where a set of points or a sphere lies against a tree: PruneBsp, bevy_physics_point_118d08 */
enum BSPSIDE {
    BSPSIDE_Back = 0,
    BSPSIDE_Front = 1,
    BSPSIDE_Split = 2
};

#if defined(__mips__)
typedef char check_BSP_size[(sizeof(struct BSP) == 0xC) ? 1 : -1];
typedef char check_CBSP_size[(sizeof(struct CBSP) == 0xC) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct CGV;

void SimplifyApcgvNeighbor(CBSP *pbsp, int *pcpcgv, CGV **apcgv);
#endif

#endif
