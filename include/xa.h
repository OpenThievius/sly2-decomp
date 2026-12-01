/* SPDX-License-Identifier: GPL-3.0-or-later */
/* XA, the record that ties a driving volume (a water) to an object it drives: 0x10 bytes, a slot of SW::slotheapXa (Sw_Construct:
   0x10-byte slots; PxaAllocSw allocates, FreeSwXaList returns a chain). Each record sits in two lists: the object's (SO::pxaFirst,
   linked through pxaNextSo: AddSoXa, RemoveSoXa, UpdateSoDriven) and the water's (linked through pxaNext). Layout from the readers of
   src/break-mat/InitBrk_file.cpp (UpdateSwXaList, RemoveWater, HandleWaterMessage, AddWaterExternalAccelerations), which still declares
   its own copy (names there: pwater, so, nextSo, next). C and C++. */
#ifndef SLY2_XA_H
#define SLY2_XA_H
#include "types.h"

struct WATER;
struct SO;

struct XA {
    /* 0x0 */ struct WATER *pwater;  /* the volume that drives the object */
    /* 0x4 */ struct SO *pso;        /* the driven object: UpdateSwXaList reads its grfso, AddWaterExternalAccelerations calls its slot 72 */
    /* 0x8 */ struct XA *pxaNextSo;  /* the next record of the object's list (SO::pxaFirst) */
    /* 0xC */ struct XA *pxaNext;    /* the next record of the water's list: UpdateSwXaList, RemoveWater, HandleWaterMessage walk it */
};

#if defined(__mips__)
typedef char check_XA_size[(sizeof(struct XA) == 0x10) ? 1 : -1];
#endif
#endif
