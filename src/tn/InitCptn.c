/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"

struct CPLCY *InitCplcy(struct CPLCY *policy);
extern void *g_vtableCptn[18]; /* the policy's vtable */

struct CPTN *InitCptn(struct CPTN *cptn) {
    InitCplcy((struct CPLCY *)cptn);
    cptn->vtable = g_vtableCptn;
    return cptn;
}
