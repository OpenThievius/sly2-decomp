/* SPDX-License-Identifier: GPL-3.0-or-later */
/* IKLIMB, a two-bone limb solved for a target (0xE0 bytes), and ACTIK, the act that drives a limb's transforms (kind 7). LoadAloIkLimbs and
   LoadMurrayFromBrx (MURRAY::pikLimbA, pikLimbB) allocate one and fill the transforms, InitIkLimb measures it at rest and SolveIkLimb bends it
   (binoc-joy/binoc_joy_186610.cpp). An aseg's act twists it through XF::pxfSource of the limb's transform (ActivateActseg). C++ only. */
#ifndef SLY2_IKLIMB_H
#define SLY2_IKLIMB_H
#include "act.h"
#include "xf.h"
#include "matrix3q.h"
#include "animcurves.h"

struct IKLIMB {
    /* 0x00 */ XF *xf0;           /* the transform posTarget is given in */
    /* 0x04 */ XF *pxfUpper;
    /* 0x08 */ XF *pxfLower;
    /* 0x0C */ XF *pxfEnd;        /* the transform posEffector is given in: the walk up to pxfUpper's parent starts here */
    /* 0x10 */ MATRIX4 matUpper;  /* the upper bone's rest transform */
    /* 0x50 */ MATRIX3Q matLower; /* the lower bone's rest rotation */
    /* 0x80 */ QW posLower;       /* the lower bone's rest position */
    /* 0x90 */ QW axisBend;       /* the joint's axis */
    /* 0xA0 */ QW posTarget;
    /* 0xB0 */ QW posEffector;    /* the tip of the limb */
    /* 0xC0 */ f32 sUpper;
    /* 0xC4 */ f32 sLower;
    /* 0xC8 */ f32 radBendRest;   /* the joint's angle at rest */
    /* 0xCC */ f32 radTwist;      /* about the line to the target */
    /* 0xD0 */ SCALARCURVE *pcurveTwist; /* sets radTwist when there is one: SolveIkLimb; ActivateActseg sets it, DeactivateActseg clears it */
    /* 0xD4 */ f32 *ptTwist;      /* the time it is sampled at: the same three */
    u8 unknown_0xD8[0x8];
};

struct ACTIK {
    ACT act;
    /* 0x1C */ IKLIMB *plimb;
};

#if defined(__mips__)
SLY2_SIZE_CHECK(IKLIMB, 0xE0);
SLY2_OFFSET_CHECK(IKLIMB, posTarget, 0xA0);
SLY2_OFFSET_CHECK(IKLIMB, pcurveTwist, 0xD0);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void InitIkLimb(IKLIMB *plimb);
}
#endif

#endif
