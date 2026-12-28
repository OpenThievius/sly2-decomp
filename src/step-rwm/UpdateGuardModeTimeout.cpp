// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "stepguard.h"
extern "C" const float D_002C3D40;
extern "C" const float D_002C3D44;
extern "C" const float D_002C3D48;
extern "C" void SetGuardMode(STEPGUARD *, int);

extern "C" void UpdateGuardModeTimeout(STEPGUARD *guard)
{
    switch (guard->mode) {
    case 8:
    case 13:
        if (g_2dded0.t - guard->tMode > D_002C3D40) {
            SetGuardMode(guard, -1);
        }
        break;
    case 34:
    case 37:
        if (g_2dded0.t - guard->tMode > D_002C3D44) {
            SetGuardMode(guard, -1);
        }
        break;
    case 21:
        if (g_2dded0.t - guard->tMode > D_002C3D48) {
            SetGuardMode(guard, -1);
        }
        break;
    }
}
