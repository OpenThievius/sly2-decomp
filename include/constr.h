/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CONSTR, a constraint of a PHYS (src/new_1f88d8/, src/so-sm/). C++ only. */
#ifndef SLY2_CONSTR_H
#define SLY2_CONSTR_H
#include "types.h"

/* a constraint: a direction and what it takes away from a vector */
struct CONSTR {
    /* 0x00 */ QW normal;
    /* 0x10 */ int ct;
};

#if defined(__mips__)
typedef char check_CONSTR_size[(sizeof(CONSTR) == 0x20) ? 1 : -1];
#endif
#endif
