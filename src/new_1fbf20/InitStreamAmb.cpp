// SPDX-License-Identifier: GPL-3.0-or-later
#include "streamamb.h"
#include "sndsystem.h"
#include "amb.h"
struct AMBVPTR { u8 unknown_0x0[0xC]; void *vptr; };
extern "C" void SetAmbGrf(AMB *, int, int);
extern "C" void PauseAmb(AMB *);
extern "C" int IbankSndrec(SNDSYSTEM *psnd, void *record);
extern SNDSYSTEM g_sndsystem;
extern char g_vtableStreamAmb[]; /* the vtable of the stream emitter class */

extern "C" STREAMAMB *InitStreamAmb(STREAMAMB *amb, int record, int start)
{
    InitAmbBase(amb);
    amb->pstreamRecord = (void *)record;
    ((AMBVPTR *)amb)->vptr = g_vtableStreamAmb;
    amb->grfStart = start;
    for (int slot = 5; slot >= 0; --slot) {
        amb->vol[slot] = 1.0f;
    }
    SetAmbGrf(amb, 0x801, 0x801);
    SNDSYSTEM *psnd = &g_sndsystem;
    int ibank = IbankSndrec(psnd, amb->pstreamRecord);
    if (*(psnd->grid[SNDFACTOR_PAUSE] + ibank) == 0.0f) {
        PauseAmb(amb);
    }
    if (psnd->fPaused) {
        PauseAmb(amb);
    }
    return amb;
}
