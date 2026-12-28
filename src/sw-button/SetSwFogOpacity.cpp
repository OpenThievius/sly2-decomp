// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" void UpdateSwFog(SW *psw);
extern "C" void SetSwFogOpacity(SW *psw, f32 alpha)
{
    psw->alphaFog = alpha;
    UpdateSwFog(psw);
}
