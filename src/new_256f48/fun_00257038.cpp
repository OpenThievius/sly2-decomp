// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
struct REFCOUNTED {
    s32 cRef; /* the references held */
};
extern "C" void func_00257038(REFCOUNTED **ppDestination, REFCOUNTED *pSource)
{
    if (pSource != 0)
    {
        pSource->cRef += 1;
    }
    *ppDestination = pSource;
}
