/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef SLY2_PMFARG_H
#define SLY2_PMFARG_H
#include "types.h"

/* How a callback's pointer to member function travels to QueueSwCallback, QueueSwCallbackOnce and CancelSwCallbacks. Retail passes the 8-byte
   constant in one 64-bit register (the callers load it with an ldl/ldr pair; `value` is the expression that reads it); a host's PMF is 16 bytes
   (its pointer is 8), so there the argument is the constant's address and `value` is not evaluated. */
#ifdef __mips__
typedef s64 PMFARG;
#define PMF_ARG(object, value) (value)
#else
typedef const void *PMFARG;
#define PMF_ARG(object, value) ((const void *)&(object))
#endif

#endif
