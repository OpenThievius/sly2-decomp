// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"

extern "C" int FMurrayOnFoot(MURRAY *self)
{
    switch (self->state) {
    case MURRAYS_Stand:
    case MURRAYS_Run:
    case 9:
    case 10:
        return 1;
    }
    return 0;
}
