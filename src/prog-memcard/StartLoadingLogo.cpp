// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
/* the loading logo's state: its first member is the real time the logo started */
struct LOGO_1C9058 { f32 tStart; };
extern "C" LOGO_1C9058 *g_2dd314;
extern "C" int B_003D3A3C;
extern "C" int SignalSema(int);
extern "C" void StartLoadingLogo(LOGO_1C9058 *logo)
{
    logo->tStart = g_2dded0.tReal;
    g_2dd314 = logo;
    SignalSema(B_003D3A3C);
}
