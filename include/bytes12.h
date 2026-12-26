/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BYTES12, twelve bytes copied as one block (a BYTES8 and a word) whose type is not known: the payload SetEmitterRipt and func_00259608
   give an emitter's rip block of kind 8 (light.h's BYTES12 is the same three words, a position). C and C++. */
#ifndef SLY2_BYTES12_H
#define SLY2_BYTES12_H
#include "bytes8.h"

struct BYTES12 {
    struct BYTES8 first;
    s32 second;
};
#endif
