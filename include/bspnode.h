/* SPDX-License-Identifier: GPL-3.0-or-later */
/* STATICBSPNODE, a 16-byte node of the clone tree that CloneBspc and PruneBsp walk (src/bsp/CloneBspc_file.cpp): the two subtrees and the plane
   that splits them (null in a leaf, which points at one of the static nodes at 0x2BBB10 and 0x2BBB20 instead), and BSPCLASSDATA, the
   .data object at 0x2BBA60: a class record (name, two ids, the size 64), six 16-byte function entries, then the two quadwords
   the static nodes point at: the plane {0, 0, 0, -1e8} that every point is on one side of (0x2BBAD0) and a zero quadword. C and C++. */
#ifndef SLY2_BSPNODE_H
#define SLY2_BSPNODE_H
#include "types.h"
#include "quadword.h"

struct STATICBSPNODE {
    /* 0x0 */ struct STATICBSPNODE *pbspNeg;
    /* 0x4 */ struct STATICBSPNODE *pbspPos;
    /* 0x8 */ const struct QUADWORD *ppln;
    u8 unknown_0xC[4];
};

#ifdef __cplusplus
/* a node of the world's light tree (SW::abspnode): LoadSwBspFromBrx loads it, AddLightToBspRegions walks it */
struct BSPNODE {
    /* 0x00 */ QW plane;
    /* 0x10 */ BSPNODE *pnodeFront;  /* null at a region */
    /* 0x14 */ BSPNODE *pnodeBack;
    /* 0x18 */ int iregionFront;     /* the region on a side that has no node */
    /* 0x1C */ int iregionBack;
};
#if defined(__mips__)
typedef char check_BSPNODE_size[(sizeof(BSPNODE) == 0x20) ? 1 : -1];
#endif
#endif

struct BSPCLASSDATA {
    /* 0x00 */ void *aclass[28];
    /* 0x70 */ struct QUADWORD plnFar;
    /* 0x80 */ struct QUADWORD plnZero;
};

#if defined(__mips__)
typedef char check_STATICBSPNODE_size[(sizeof(struct STATICBSPNODE) == 0x10) ? 1 : -1];
typedef char check_BSPCLASSDATA_size[(sizeof(struct BSPCLASSDATA) == 0x90) ? 1 : -1];
#endif
#endif
