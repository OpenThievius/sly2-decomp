/* SPDX-License-Identifier: GPL-3.0-or-later */
/* FRAGMENTGEOM and FRAGMENTNODE (src/break/, src/new_1e7a28/). C++ only. */
#ifndef SLY2_FRAGMENTGEOM_H
#define SLY2_FRAGMENTGEOM_H
#include "types.h"
#include "vec.h"
#include "rgba.h"

struct GLOBREC;
struct FRAGMENTUV;
struct FRAGMENTVERTEX;

/* one piece of geometry that is broken into fragments or bent as a rope */
struct FRAGMENTGEOM {
    /* 0x00 */ int cvertex;
    u8 unknown_0x4[8];
    /* 0x0C */ VECTOR *avertex;
    /* 0x10 */ FRAGMENTUV *auv;
    /* 0x14 */ RGBA *argbaB;
    /* 0x18 */ RGBA *argbaA;
    union {
        /* 0x1C */ FRAGMENTVERTEX *aout; /* src/break/ */
        VECTOR *aoffset;                 /* RemeasureRopeSim_file.cpp */
    };
};

struct FRAGMENTNODE { GLOBREC *pglob; int cgeom; FRAGMENTGEOM *ageom; FRAGMENTNODE *next; };

#if defined(__mips__)
typedef char check_FRAGMENTGEOM_size[(sizeof(FRAGMENTGEOM) == 0x20) ? 1 : -1];
#endif
#endif
