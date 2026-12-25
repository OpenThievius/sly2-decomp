/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A minimum and maximum, shared by transform, emitter and input ranges. */
#ifndef SLY2_LM_H
#define SLY2_LM_H
#include "types.h"

struct LM {
    union {
        f32 ag[2];
        struct { f32 gMin, gMax; };
    };
};
#endif
