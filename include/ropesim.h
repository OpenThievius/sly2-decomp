/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ROPESIM, the rope simulation of a curve (PattachCrv makes it, ConstructRopeSim fills it; CRV::pattach points at it). Only the fields
   two readers agree on are declared: each source used to declare its own view of the object (ConstructRopeSim, RemeasureRopeSim,
   ProjectCrvTransform, GetCrvRopeMode, SEndCrvAttachment). The size is not known. C++ only. */
#ifndef SLY2_ROPESIM_H
#define SLY2_ROPESIM_H
#include "types.h"
#include "crv.h"

struct LO;
struct XF;
struct ROPESIM {
    /* 0x00 */ QW accGravity;     /* UpdateRopeSimChain: the acceleration every node gets */
    /* 0x10 */ struct LO *aploEnd[2]; /* SetRopeSimEnd: the object each end hangs on, 0 for none */
    u8 unknown_0x18[0x8];
    union {
        struct {
            /* 0x20 */ QW posStart;   /* UpdateRopeSimChain: the first node, in pxfStart's space; ConstructRopeSim sets it */
            /* 0x30 */ QW posEnd;     /* the same for the last node, in pxfEnd's space */
        };
        QW aposEnd[2];                /* SetRopeSimEnd: the two by the end's index */
    };
    union {
        struct {
            /* 0x40 */ struct XF *pxfStart; /* what the first node hangs on: UpdateRopeSimChain, ConstructRopeSim */
            /* 0x44 */ struct XF *pxfEnd;   /* what the last node hangs on in mode 2 */
        };
        struct XF *apxfEnd[2];              /* SetRopeSimEnd: the two by the end's index */
    };
    /* 0x48 */ struct CRV *pcrv;  /* ConstructRopeSim stores it; RemeasureRopeSim reads its control points */
    /* 0x4C */ s32 mode;          /* ConstructRopeSim sets -1; ProjectCrvTransform, GetCrvRopeMode (SetCrvRopeMode's getter) */
    u8 unknown_0x50[0x4];
    /* 0x54 */ QW *apos;          /* ConstructRopeSim allocates it (ccv quadwords) */
    /* 0x58 */ QW *avel;          /* ConstructRopeSim allocates it */
    /* 0x5C */ f32 *as;           /* ConstructRopeSim (the cumulative lengths); SEndCrvAttachment; RemeasureRopeSim copies the curve's into it */
    /* 0x60 */ f32 rDamping;      /* UpdateRopeSimChain; ConstructRopeSim sets 3 */
    /* 0x64 */ f32 stretchSpring;  /* UpdateRopeSimFree: towards the rest distance to each neighbour */
    /* 0x68 */ f32 stretchDamping;
    /* 0x6C */ f32 bendSpring;     /* the same: towards the point between the neighbours; ConstructRopeSim sets 500 and 5 */
    /* 0x70 */ f32 bendDamping;
    /* 0x74 */ f32 shapeSpring;    /* the same: towards the hanging arc between the ends */
    /* 0x78 */ f32 shapeDamping;
    u8 unknown_0x7C[0x8];
    /* 0x84 */ s32 capacity;      /* SetRopeSimLength: the most control points the arrays hold */
    /* 0x88 */ f32 dsNode;        /* SetRopeSimLength: the length between two control points */
};

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void SetRopeSimEnd(ROPESIM *prope, int iend, LO *plo);
void SetRopeSimLength(ROPESIM *prope, float length);
}
#endif

#endif
