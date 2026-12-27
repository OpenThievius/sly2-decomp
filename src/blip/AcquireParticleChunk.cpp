// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
struct SLOTHEAP;
extern "C" char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
extern "C" void FreeSlotheapPv(SLOTHEAP *, void *);
extern "C" void AppendDlEntry(DL *, void *);

#define BLIP_MOTION_CURVE 2 /* BLIPG::mode: each particle flies to an end of its own */

/* Takes a particle chunk for a particle system, with the ends of the particles' flights when it needs them; 0 when there is no slot left. */
extern "C" BLIP *AcquireParticleChunk(SW *world, BLIPG *blipg)
{
    BLIP *blip = (BLIP *)PvAllocSlotheapImpl(&world->slotheapBlip);
    if (blip == 0)
        return 0;
    if (blipg->mode == BLIP_MOTION_CURVE) {
        void *flightEnds = PvAllocSlotheapImpl(&world->slotheapBlipSp);
        blip->psp = flightEnds;
        if (flightEnds == 0) {
            FreeSlotheapPv(&world->slotheapBlip, blip);
            return 0;
        }
    }
    blip->pblipg = blipg;
    AppendDlEntry(&blipg->dlBlips, blip);
    return blip;
}
