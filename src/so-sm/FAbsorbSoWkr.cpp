// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "wkr.h"
extern "C" int FAbsorbSoWkr(SO *, WKR *wkr)
{
    return wkr->flags != 0;
}
