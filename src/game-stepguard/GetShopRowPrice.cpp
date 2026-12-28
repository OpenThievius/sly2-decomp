// SPDX-License-Identifier: GPL-3.0-or-later
#include "shopmenu.h"
extern SHOPMENU g_shopmenu;
extern GADGETDEF g_agadgetdef[];
extern const char RO_002A79A0[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" void GetShopRowPrice(char *out, int row)
{
    unsigned gadget = g_shopmenu.arow[g_shopmenu.ifirst + row].id;
    int price = 0;
    if (gadget < CGADGETDEF)
        price = g_agadgetdef[gadget].price;
    if (price != 0)
        sprintf(out, RO_002A79A0, price);
    else
        *out = 0;
}
