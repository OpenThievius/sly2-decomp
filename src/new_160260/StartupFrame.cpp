// SPDX-License-Identifier: GPL-3.0-or-later
#include "dl.h"
#include "sly2.h"
#include "blip.h"
#include "swheaps.h"
#include "threadids.h"
extern "C" void Vif1InterruptHandler();
extern "C" void AddIntcHandler(int, void (*)(), int);
extern "C" s32 EnableIntc(int);
extern "C" int NewSema(int, int);
extern "C" int g_2deb18;
extern "C" int g_2deb1c;
extern "C" DL g_dlBlipgRelease;
extern "C" DL g_dlBlipRelease;
extern "C" void InitDl__FP2DLi(DL *pdl, s32 ibDle);
extern "C" int func_002355E0(int, int);

#define INTC_VIF1 5

// Hooks and enables the VIF1 interrupt, makes the frame semaphores, sets up the two blip lists
// and starts the render thread.
extern "C" void StartupFrame()
{
    AddIntcHandler(INTC_VIF1, Vif1InterruptHandler, 0);
    EnableIntc(INTC_VIF1);
    g_2deb18 = NewSema(0, 2);
    g_2deb1c = NewSema(2, 2);
    InitDl__FP2DLi(&g_dlBlipgRelease, BLIPG_DLE_OFFSET);
    InitDl__FP2DLi(&g_dlBlipRelease, BLIP_DLE_OFFSET);
    func_002355E0(g_threadids.render, 0);
}
