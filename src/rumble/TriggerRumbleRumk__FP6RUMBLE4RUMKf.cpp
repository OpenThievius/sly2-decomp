// SPDX-License-Identifier: GPL-3.0-or-later
#include "rumblepattern.h"
struct RUMBLE;
extern "C" RUMPAT D_002C2260[];
void TriggerRumbleRumpat__FP6RUMBLEP6RUMPATf(RUMBLE *, RUMPAT *, float);
extern "C" void TriggerRumbleRumk__FP6RUMBLE4RUMKf(RUMBLE *rumble, int rumk, float duration)
{
    TriggerRumbleRumpat__FP6RUMBLEP6RUMPATf(rumble, &D_002C2260[rumk], duration);
}
