/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct SW;
struct SO;
struct SW;
struct SO;
void *PoxaAllocSw(struct SW *psw, struct SO *pso);
extern struct SW g_sw;

void *PoxaAllocSo(struct SO *pso) {
    return PoxaAllocSw(&g_sw, pso);
}
