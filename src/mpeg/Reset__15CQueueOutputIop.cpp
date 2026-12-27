// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"
void CQueueOutputIop::Reset()
{
    cbFree = cbBuffer;
    cbQueued = 0;
    ibRead = 0;
    ibWrite = 0;
    cbTotal = 0;
}
