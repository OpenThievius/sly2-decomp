// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern volatile int g_cdFuncCurrent;  // volatile-ok: CD busy flag, written by the interrupt callback
extern volatile int g_cdCauseLast;  // volatile-ok: last CD interrupt cause, read by the polling thread
extern volatile int g_fCdCommandPending;  // volatile-ok: CD state shared with the interrupt
extern volatile int D_002C6768;  // volatile-ok: CD state shared with the interrupt
extern volatile int D_002C6754;  // volatile-ok: CD state shared with the interrupt
extern volatile int D_002C6760;  // volatile-ok: CD state shared with the interrupt
extern volatile int D_004502C0;  // volatile-ok: CD state shared with the interrupt
extern "C" s32 iSignalSema(int);
extern "C" void _sceCd_cd_callback(int *cause)
{
    g_cdFuncCurrent = *cause;
    g_cdCauseLast = g_cdFuncCurrent;
    if (g_cdFuncCurrent == 11) {
        g_cdFuncCurrent = 0;
        g_fCdCommandPending = 0;
        return;
    }
    iSignalSema(D_002C6768);
    if (D_002C6754 && D_004502C0)
        iSignalSema(D_002C6760);
    else
        g_fCdCommandPending = 0;
    g_cdFuncCurrent = 0;
}
