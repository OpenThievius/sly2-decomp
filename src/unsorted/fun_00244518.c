// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ee.h"
extern int *g_pmcType, *g_pmcFree, *g_pmcFormat;
extern int g_idSemaMcCallback;
extern void iSignalSema(int);
void func_00244518(unsigned *source) {
    int *uncached = (int *)EE_UNCACHED(source);
    if (g_pmcType != 0) *g_pmcType = uncached[0];
    if (g_pmcFree != 0) *g_pmcFree = uncached[1];
    if (g_pmcFormat != 0) *g_pmcFormat = uncached[0x90 / 4];
    iSignalSema(g_idSemaMcCallback);
}
