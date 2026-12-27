// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jsg.h"
extern "C" int FSggHasAlarm(JSG *pjsg, int alarm)
{
    for (int index = 0; index < pjsg->csignal; index++) {
        if (pjsg->asignal[index] == alarm)
            return 1;
    }
    return 0;
}
