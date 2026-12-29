// SPDX-License-Identifier: GPL-3.0-or-later
#include "amb.h"
#include "sndsystem.h"
#include "sndplay.h"
struct SW;
/* a sound of kind 2 is a looping voice that reports back through OnAmbVoiceStarted */
extern "C" {
s32 *PsndbankFromImap(SNDSYSTEM *, s32 sfxid);
s32 IsndbankFromPsndbank(SNDSYSTEM *psnd, s32 *pbank);
void *memset(void *, int, unsigned);
void func_00232320(SNDPLAY *, void (*)(int, AMB *), AMB *);
void func_002322F0(SNDPLAY *);
void SetAmbGrf(AMB *, int, int);
PO *PpoSwFocusBase(SW *psw);
void func_001FEED0(SNDSYSTEM *);
void OnAmbVoiceStarted(int, AMB *);
extern SNDSYSTEM g_sndsystem;
extern SW g_sw;
extern void *g_2f7900;
extern void *g_2dd5bc;
extern void *g_2e1e40;
}

extern "C" void StartAmb(AMB *pamb)
{
    s32 *pkind = PsndbankFromImap(&g_sndsystem, pamb->sfxid);
    if (pkind == 0 || g_sndsystem.bank == 0) {
        SetAmbGrf(pamb, AMB_GRF_ALL, 0);
        return;
    }
    if (pamb->grf & AMB_GRF_PAUSE) {
        DeactivateAmb(pamb);
        return;
    }
    SNDPLAY play;
    memset(&play, 0, sizeof(play));
    play.grf = 3;
    play.hBank = g_sndsystem.bank;
    play.isndrec = IsndbankFromPsndbank(&g_sndsystem, pkind);
    if (pamb->grf & AMB_GRF_VOLUME) {
        play.grf |= 4;
        play.vol = (int)(pamb->volAudible * AMB_VOLUME_STEPS);
    }
    if (pamb->grf & AMB_GRF_PAN) {
        play.grf |= 8;
        play.pan = pamb->pan;
    }
    if (pamb->grf & AMB_GRF_PITCH) {
        play.grf |= 0x10;
        play.pitch = (short)(int)(pamb->pitch * 1524.0f);
    }
    if (*pkind == 2) {
        pamb->fPending = 1;
        pamb->AddRef();
        func_00232320(&play, OnAmbVoiceStarted, pamb);
        SetAmbGrf(pamb, AMB_GRF_REQUESTS, 0);
    } else {
        func_002322F0(&play);
        SetAmbGrf(pamb, AMB_GRF_ALL, 0);
        void *speaker = 0;
        switch (pamb->sfxid) {
        case 0x6F: speaker = g_2e1e40; break;
        case 0x73: speaker = g_2dd5bc; break;
        case 0x15: speaker = g_2f7900; break;
        }
        if (speaker == PpoSwFocusBase(&g_sw))
            func_001FEED0(&g_sndsystem);
    }
}
