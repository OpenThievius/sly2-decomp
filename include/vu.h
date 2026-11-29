/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The VU0 value classes: a quadword object passed by value in one 128-bit register (mangled `G8VU_FLOAT`, `G9VU_VECTOR`). Their
   constructors are out of line: VU_VECTOR() at 0x2564B8 only returns this, so a temporary of either class is a stack object whose
   address goes to that call (FtndCptnSquishConstraint, FObstacleContainsPos). Names source:sly1 symbols. C++ only. */
#ifndef SLY2_VU_H
#define SLY2_VU_H
#include "types.h"

struct VECTOR;

struct VU_FLOAT
{
    QW m_q;
    VU_FLOAT(float g);
};

struct VU_VECTOR
{
    QW m_q;
    VU_VECTOR() __asm__("func_002564B8");
    VU_VECTOR(const VECTOR &vector);
};

#endif
