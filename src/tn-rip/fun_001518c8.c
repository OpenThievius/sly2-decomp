/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cplcy.h"

struct CPLCY *InitCplcy(struct CPLCY *policy);
extern char g_vtableCpattach[];

struct CPLCY *func_001518C8(struct CPLCY *policy) {
    InitCplcy(policy);
    policy->vtable = g_vtableCpattach;
    return policy;
}
