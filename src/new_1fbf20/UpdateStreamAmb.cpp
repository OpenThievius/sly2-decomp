// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "sndsystem.h"
#include "sdk_api.h"
extern SNDSYSTEM g_sndsystem;
extern "C" {
void func_002330D0(int, int, int, int, int, int, int, void *, s64);
void OnStreamAmbQueried(int result, s64 handle);
void OnAmbVoicePolled(s32 finished, s64 arg);
}
extern "C" void SetAmbGrf(AMB *, int, int);
extern "C" void UpdateStreamAmb(AMB *pamb)
{
    if (pamb->grf & 0x1000) {
        pamb->AddRef();
        func_002330D0(SNDDRV_ID, 7, pamb->voice, 0, 0, 0, 0, (void *)OnStreamAmbQueried, (s64)pamb);
        SetAmbGrf(pamb, 0x1000, 0);
    }
    if (!pamb->fPending) {
        if (pamb->grf & 0x400) {
            pamb->AddRef();
            func_002330D0(SNDDRV_ID, 8, pamb->voice, 0, 0, 0, 0, (void *)OnAmbVoicePolled, (s64)pamb);
            SetAmbGrf(pamb, 0x400, 0);
        }
        if ((pamb->grf & 0x800) && pamb->cPause < 1)
            pamb->played += g_sndsystem.now - g_sndsystem.prev;
    }
}
