// SPDX-License-Identifier: GPL-3.0-or-later
#include "shopmenu.h"
extern SHOPMENU g_shopmenu;
extern GADGETDEF g_agadgetdef[];
#include "sw.h"
extern SW g_sw;
extern "C" char *PchzStringFromId__FP2SWi(void *, int);
extern "C" char *strcpy(char *destination, const char *source);
extern "C" void GetShopRowName(char *out, int row)
{
    unsigned gadget = g_shopmenu.arow[g_shopmenu.ifirst + row].id;
    int sid = -1;
    if (gadget < CGADGETDEF)
        sid = g_agadgetdef[gadget].sidName;
    if (sid != -1)
        strcpy(out, PchzStringFromId__FP2SWi(&g_sw, sid));
    else
        out[0] = 0;
}
