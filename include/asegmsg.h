/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ASEGMSG: the payload of messages 9 and 10, an event of a playing animation (HandleDancerMessage, Chaser_HandleMessage, HandleJumperMessage). */
#ifndef SLY2_ASEGMSG_H
#define SLY2_ASEGMSG_H
#include "types.h"

struct ASEGA;

struct ASEGMSG {
    /* 0x0 */ struct ASEGA *pasega; /* the sender */
    union {
        /* 0x4 */ f32 arg;          /* the velocity events hand it to VelLoFromAsega */
        /* 0x4 */ s32 eventPrevious; /* message 10: HandleMurrayMessage */
    };
    /* 0x8 */ s32 event;
};
#endif
