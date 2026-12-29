/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "ploarray.h"
#ifndef __mips__
#include <new> /* host: placement new */
#endif

extern "C" char g_vtablePloarray[];

extern "C" PLOARRAY *InitPloarray(PLOARRAY *pploarray) {
#ifdef __mips__
    pploarray->cploMax = 0;
    pploarray->field_0x0 = g_vtablePloarray;
    pploarray->cplo = 0;
    pploarray->aplo = 0;
#else
    /* host: the class sets its own vptr and empties the array */
    new (pploarray) PLOARRAY;
#endif
    return pploarray;
}
