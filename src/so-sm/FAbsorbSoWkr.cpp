// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
#include "wkr.h"
int FAbsorbSoWkr(SO *, WKR *wkr)
{
    return wkr->flags != 0;
}
