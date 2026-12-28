// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cfilelocation.h"
#include "sndsystem.h"
#include "sdk_api.h"

/* the start command sent to the sound driver, 0x18 bytes */
struct STREAMSTART {
    s32 hash;     /* CFileLocation::hash, where the stream is on the disc */
    s32 volume;   /* 1024 is full volume */
    s32 pan;
    s32 ibank;    /* the volume bank: func_001FD080 */
    s32 grfStart; /* the emitter's, bit 0 set */
    s32 fNoRef;   /* a bank 2 stream whose record has no f4C */
};

extern "C" {
extern SNDSYSTEM g_sndsystem;

void PauseAmb(AMB *);
void SetAmbGrf(AMB *, int, int);
int func_001FD080(SNDSYSTEM *psnd, void *record);
void OnStreamAmbStarted(int, s64);
void func_00233130(int, int, int, void *, void (*)(int, s64), s64);

void StartStreamAmb(STREAMAMB *pamb)
{
    CFileLocation location;
    location.kind = 2;
    location.Clear();
    int ibank = func_001FD080(&g_sndsystem, pamb->pstreamRecord);
    if (location.Set((const MOVIE *)pamb->pstreamRecord)) {
        if (location.kind != 2) {
            SetAmbGrf(pamb, 0x1FFF, 0);
        } else {
            STREAMSTART start;
            start.hash = location.hash;
            PauseAmb(pamb);
            start.grfStart = pamb->grfStart | 1;
            start.pan = pamb->pan;
            start.volume = (int)(pamb->volAudible * 1024.0f);
            start.ibank = ibank;
            int fNoRef = 0;
            if (g_sndsystem.field_0x10 != 0 && ibank == 2)
                fNoRef = ((SNDENT *)pamb->pstreamRecord)->f4C == 0;
            start.fNoRef = fNoRef;
            pamb->fPending = 1;
            pamb->AddRef();
            func_00233130(SNDDRV_ID, 1, sizeof(start), &start, OnStreamAmbStarted, (s64)pamb);
            SetAmbGrf(pamb, 0x3F, 0);
        }
        return;
    }
    SetAmbGrf(pamb, 0x1FFF, 0);
}
}
