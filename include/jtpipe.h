/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The pipe state InitJt starts at JT+0xF50 (jt.h PvPipe): the player, its state, the PIPE it rides and the position along it.
   The pipe part's own functions (new_19e110_19e950.cpp) and PresetJtAccelPipe read it. C++ only. */
#ifndef SLY2_JTPIPE_H
#define SLY2_JTPIPE_H
#include "types.h"
#include "jt.h"
#include "pipe.h"
#include "asega.h"

/* JTPIPE::state */
enum JTPIPES {
    JTPIPES_Nil = -1,      /* off the pipe */
    JTPIPES_Mount = 0,
    JTPIPES_Idle = 1,
    JTPIPES_Slide = 2,
    JTPIPES_SlideBack = 3, /* the slide animation played backwards */
    JTPIPES_Turn = 4       /* turning around: fReverse flips */
};

/* JTPIPE::dirStick */
enum JTPIPESTICK {
    JTPIPESTICK_Nil = -1,  /* the stick is at rest */
    JTPIPESTICK_With = 0,
    JTPIPESTICK_Against = 1
};

/* two blend entries of the pipe's animations from 0x50: the weight, the aseg and its speed (UpdateJtActivePipe, PostJtLoadPipe, which also
   names the word at 0x70 that EnsureAsegBlendDynamic fills: pasegSlide) */
struct PIPEBLENDENTRY { float weight; ASEG *paseg; s32 field_0x8; float speed; };

struct JTPIPE {
    /* 0x0 */ JT *pjt;
    /* 0x4 */ s32 state;
    /* 0x8 */ f32 tState;
    /* 0xC */ PIPE *ppath;
    /* 0x10 */ f32 s;
    /* 0x14 */ f32 sv;  /* func_0019EA00 scales the path tangent by it into a velocity: the speed along the pipe */
    /* 0x18 */ s32 fReverse;
    /* 0x1C */ f32 uSpeedRecent; /* UpdateJtActivePipe: the recent speed along the pipe over the fast speed, smoothed */
    /* 0x20 */ s32 dirStick;     /* JTPIPESTICK */
    u8 unknown_0x24[0xC];
    /* 0x30 */ QW foot;  /* InitJtPipe sets its first and third floats to 45 and 40 (JtPipe limitA); SetJtPipeHandFoot stores it; SetJtPipeState reads it as a position */
    /* 0x40 */ QW hand;   /* InitJtPipe (45, 0, -20: limitB); SetJtPipeHandFoot */
    /* 0x50 */ PIPEBLENDENTRY aent[2];
    /* 0x70 */ ASEG *pasegSlide;
    /* 0x74 */ ASEG *pasegEnter;
    /* 0x78 */ ASEG *pasegExit;
    /* 0x7C */ ASEG *pasegSpin;
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(JTPIPE, foot, 0x30);
SLY2_OFFSET_CHECK(JTPIPE, aent, 0x50);
SLY2_OFFSET_CHECK(JTPIPE, pasegSpin, 0x7C);
#endif
#endif
