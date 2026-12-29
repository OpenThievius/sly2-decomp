// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "threadids.h"
#include "threadparam.h"
extern char g_abStackLoadingLogo[];
extern char B_002E5270[];
extern int B_003D3A3C;
extern int B_003D3A40;
extern int B_003D3A44;
extern "C" void LoadingLogoThread();
extern "C" int CreateThread(THREADPARAM *);
extern "C" int NewSema(int, int);
extern "C" int func_002355E0(int, int);
extern "C" void InitLoadingLogoThread()
{
    THREADPARAM param;
    memset(&param, 0, sizeof(param));
    param.stackSize = 0x1000;
    param.stack = g_abStackLoadingLogo;
    param.globalPointer = B_002E5270;
    param.priority = 4;
    param.entry = (void *)LoadingLogoThread;
    g_threadids.logo = CreateThread(&param);
    B_003D3A3C = NewSema(0, 1);
    B_003D3A40 = NewSema(0, 1);
    B_003D3A44 = NewSema(0, 1);
    func_002355E0(g_threadids.logo, 0);
}
