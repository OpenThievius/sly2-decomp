// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern volatile int D_002C67A0;  // volatile-ok: CD busy flag, written by the interrupt callback
extern volatile int D_002C67A4;  // volatile-ok: last CD interrupt cause, read by the polling thread
extern volatile int D_002C6774;  // volatile-ok: CD state shared with the interrupt
extern volatile int D_002C6768;  // volatile-ok: CD state shared with the interrupt
extern volatile int D_002C6754;  // volatile-ok: CD state shared with the interrupt
extern volatile int D_002C6760;  // volatile-ok: CD state shared with the interrupt
extern volatile int D_004502C0;  // volatile-ok: CD state shared with the interrupt
extern "C" s32 iSignalSema(int);
extern "C" void _sceCd_cd_callback(int *cause)
{
    D_002C67A0 = *cause;
    D_002C67A4 = D_002C67A0;
    if (D_002C67A0 == 11) {
        D_002C67A0 = 0;
        D_002C6774 = 0;
        return;
    }
    iSignalSema(D_002C6768);
    if (D_002C6754 && D_004502C0)
        iSignalSema(D_002C6760);
    else
        D_002C6774 = 0;
    D_002C67A0 = 0;
}
