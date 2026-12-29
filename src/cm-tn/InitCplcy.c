/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"

extern void *g_vtableCplcy[18];

struct CPLCY *InitCplcy(struct CPLCY *policy) {
    policy->vtable = g_vtableCplcy;
    return policy;
}
