// SPDX-License-Identifier: GPL-3.0-or-later
#include "rumblepattern.h"
struct RUMBLE;
extern "C" RUMPAT g_arumpat[];
void TriggerRumbleRumpat__FP6RUMBLEP6RUMPATf(RUMBLE *, RUMPAT *, float);
extern "C" void TriggerRumbleRumk__FP6RUMBLE4RUMKf(RUMBLE *rumble, int rumk, float duration)
{
    TriggerRumbleRumpat__FP6RUMBLEP6RUMPATf(rumble, &g_arumpat[rumk], duration);
}
