/* SPDX-License-Identifier: GPL-3.0-or-later */
/* VECTORQUAD, a vector in memory used both ways (name ours): whole as the quadword the VU0 helpers take and return, and by component as a
   VECTOR. A local of this type is how a function builds a vector from floats, or reads one lane of a result (LaunchMatch, SetJumperState).
   goals.h's VECTORQW is the same with the lanes by index only. C and C++. */
#ifndef SLY2_VECTORQUAD_H
#define SLY2_VECTORQUAD_H
#include "sly2.h"

union VECTORQUAD {
    QW q;
    struct VECTOR v;
};
#endif
