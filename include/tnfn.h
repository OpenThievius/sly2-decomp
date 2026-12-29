/* SPDX-License-Identifier: GPL-3.0-or-later */
/* TNFN, a camera step of a tunnel, 0x90 bytes (TN::pstep is an array of them, tn.h; ActivateFollowCameraController picks the one of the class
   that fits the focus, and g_tnfnDefault serves without a tunnel): how the camera's place follows the focus's offset in the tunnel. The name is in
   retail's mangled GetTnfnNose__FP4TNFNP6CPDEFIP6VECTORP2TN, the field names are ours.
   Its curves are CLQs in the 16-byte form CalculateTnPos steps through and g_clqCameraPanAuto (a curve, its range at 0x10) has; clq.h declares the 12
   bytes that are read, so a source includes one or the other. C and C++. */
#ifndef SLY2_TNFN_H
#define SLY2_TNFN_H
#include "types.h"
#include "lm.h"

struct CLQ {
    f32 g0, g1, g2;
    u8 unknown_0xC[0x4];
};

struct TNFN {
    /* 0x00 */ s32 cid;            /* ActivateFollowCameraController: the class of focus the step is for */
    /* 0x04 */ f32 dsOffset;       /* UpdateCptn: the camera's distance along the tunnel, ahead of the focus or behind it */
    u8 unknown_0x8[0x8];
    /* 0x10 */ struct CLQ aclq[3]; /* CalculateTnPos: the camera's offset on each axis from the focus's */
    /* 0x40 */ struct LM alm[3];   /* the same: its limits */
    /* 0x58 */ f32 tiltLook;       /* UpdateCptn */
    /* 0x5C */ f32 panLook;        /* UpdateCptn; ActivateFollowCameraController starts CPTN's 0x24 with it */
    /* 0x60 */ f32 uAdjust;        /* GetTnfnNose: how far the nose moves from the focus to its adjusted position */
    /* 0x64 */ f32 gSmooth;        /* UpdateCptn: the goal of CPTN's smoothed factor */
    /* 0x68 */ f32 gFollow;        /* UpdateCptn: scales how fast a free camera takes the tunnel's view */
    u8 unknown_0x6C[0x4];
    /* 0x70 */ f32 offsetScale[3]; /* GetTnfnNose: how much of its offset in the tunnel's frame the nose keeps, per axis; SetTnOffsetScale */
    u8 unknown_0x7C[0x4];
    /* 0x80 */ f32 gSpring;        /* UpdateCptn: the spring of the radius */
    /* 0x84 */ f32 gDamp;          /* UpdateCptn: its damping */
    /* 0x88 */ struct LM lmTilt;   /* UpdateCptn: the tilt's range; UpdateStepXfWorld sets both ends when they are -FLT_MAX and FLT_MAX */
} __attribute__((aligned(16)));

#if defined(__mips__)
typedef char check_TNFN_size[(sizeof(struct TNFN) == 0x90) ? 1 : -1];
typedef char check_TNFN_offsetScale[((unsigned int)&((struct TNFN *)0)->offsetScale == 0x70) ? 1 : -1];
#endif
#endif
