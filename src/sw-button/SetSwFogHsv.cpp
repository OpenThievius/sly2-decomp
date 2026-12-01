// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" void UpdateSwFog(SW *psw);
extern "C" void SetSwFogHsv(SW *psw, QW hsv)
{
    psw->hsvFog = hsv;
    UpdateSwFog(psw);
}
