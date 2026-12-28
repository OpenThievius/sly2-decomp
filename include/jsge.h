/* SPDX-License-Identifier: GPL-3.0-or-later */
/* JSGE, a record of a sequence's step list (JSG::ajsge). C++ only. */
#ifndef SLY2_JSGE_H
#define SLY2_JSGE_H
#include "types.h"
#include "quadword.h"

/* one record of a sequence's step list: the kind (JSGEK), whether the sequence goes on without waiting for it to finish, then the
   arguments, whose meaning and type go by the kind */
struct JSGE {
    s32 jsgek;
    s32 fAsync;
    u8 unknown_0x8[0x8];
    union {
        union {
            s32 n;
            f32 f;
        } arg[16];
        /* the camera and binocular kinds start with a position and three angles in radians; their other arguments follow from arg[8] */
        struct {
            QW pos;
            union {
                f32 rad[3];
                QW rot; /* the three angles as one quadword */
            };
        } posrot;
    };
};

#if defined(__mips__)
typedef char check_JSGE_size[(sizeof(JSGE) == 0x50) ? 1 : -1];
#endif
#endif
