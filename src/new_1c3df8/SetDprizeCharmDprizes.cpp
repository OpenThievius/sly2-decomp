// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "rip.h"
#include "sw.h"
#include "po.h"
#include "ripkinds.h"

extern "C" {
float GRandInRange(float, float);
RIP *CreateEffect(SW *, int, RIPG *);
struct LO;
s128 PosLoWorld(LO *plo);
ROWS3 *PmatLoWorld(DPRIZE *);
void SetDprizeDprizes(DPRIZE *, int);
void CollectDprizeCharmDirect(struct DPRIZECHARM *pcharm, int unused);
PO *PpoSwFocusBase(SW *);
extern SW g_sw;
extern void *D_002C0E10[28];
}

// SetDprizeCharmDprizes: a charm is collected only while the player is available, and heals it
extern "C" void SetDprizeCharmDprizes(DPRIZECHARM *pcharm, int dprizes)
{
    if (pcharm->dprizes == dprizes) return;
    switch (dprizes) {
    case DPRIZES_IDLE:
        pcharm->wait = GRandInRange(pcharm->waitMin, pcharm->waitMax);
        break;
    case DPRIZES_COLLECTED: {
        PO *ppo = PpoSwFocusBase(&g_sw);
        if (!ppo->FIsAvailable()) {
            dprizes = pcharm->dprizes;
            break;
        }
        RIPHUDSPOT *prip = (RIPHUDSPOT *)CreateEffect(&g_sw, RIPKIND_CAMERA_SPACE, 0);
        if (prip) {
            const RIPVTENTRY *pentry = &prip->pvtrip->slot1;
            prip->pdprizeTarget = pcharm;
            prip->pparam = D_002C0E10;
            prip->field_0xF8 = 0;
            void *ptarget = (char *)prip + pentry->delta;
            QW pos = PosLoWorld(pcharm);
            pentry->fn(ptarget, pos, 1.0f, 0);
            prip->pdprize = pcharm;
            ROWS3 *pmat = PmatLoWorld(pcharm);
            prip->rowObject[0] = pmat->row[0];
            prip->rowObject[1] = pmat->row[1];
            prip->rowObject[2] = pmat->row[2];
        } else {
            CollectDprizeCharmDirect(pcharm, 0);
        }
        ppo->Slot81(pcharm->healMin, pcharm->healMax);
        NotifyDprizeSink(pcharm->aoidploB[1].plo, pcharm);
        dprizes = DPRIZES_HIDDEN;
        pcharm->HandleSpliceEvent(5, 0, 0, 0, 0);
        break;
    }
    }
    SetDprizeDprizes(pcharm, dprizes);
}
