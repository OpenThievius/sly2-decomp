// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "lo.h"
#include "frm.h"
// The slot heaps of FRMBLIPs and of their extra parts.
extern char g_sw_slotheapBlip, g_sw_slotheapBlipSp;
extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" {
void ClearDl__FP2DL(DL *);
int FIsDlEmpty__FP2DL(DL *);
}

// Lets go of what the frame's two lists hold and empties them.
extern "C" void ClearPendingFrame__FP3FRM(FRM *frame)
{
    if (!FIsDlEmpty__FP2DL(&frame->dlBlipg)) {
        DLI iterator;
        PushDli(&iterator, &frame->dlBlipg);
        for (BASIC *entry = (BASIC *)PvStep(&iterator); entry; entry = (BASIC *)PvStep(&iterator)) {
            RemoveDlEntry(&frame->dlBlipg, entry);
            entry->Slot2();
        }
        ClearDl__FP2DL(&frame->dlBlipg);
        PopDli(&iterator);
    }
    if (!FIsDlEmpty__FP2DL(&frame->dlBlip)) {
        DLI iterator;
        PushDli(&iterator, &frame->dlBlip);
        for (FRMBLIP *entry = (FRMBLIP *)PvStep(&iterator); entry; entry = (FRMBLIP *)PvStep(&iterator)) {
            if (entry->extra)
                FreeSlotheapPv((SLOTHEAP *)&g_sw_slotheapBlipSp, entry->extra);
            RemoveDlEntry(&frame->dlBlip, entry);
            FreeSlotheapPv((SLOTHEAP *)&g_sw_slotheapBlip, entry);
        }
        ClearDl__FP2DL(&frame->dlBlip);
        PopDli(&iterator);
    }
}
