// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
extern "C" {
void RecalcSwOxfFilterForObject(void *, SO *);
extern char g_sw;
void SetSoIntersectionFlag(SO *pso, s32 flag) {
    pso->grfso = (pso->grfso & ~(1UL << 26)) | ((u64)(flag & 1) << 26);
    RecalcSwOxfFilterForObject(&g_sw, pso);
}
}
