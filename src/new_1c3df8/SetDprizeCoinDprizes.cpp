// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"
#include "rip.h"
#include "sw.h"
#include "ripkinds.h"

struct AMB;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
float GRandInRange(float, float);
RIP *CreateEffect(SW *, int, RIPG *);
struct LO;
s128 PosLoWorld(LO *plo);
ROWS3 *PmatLoWorld(DPRIZE *);
AMB *NewEmitter(s32 sfxid);
void ShowCoinBlot(SW *);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
void SetDprizeDprizes(DPRIZE *, int);
void CollectDprizeCoinDirect(void *pdprize, s32 unused);
extern SW g_sw;
extern void *D_002C0DA0[28];
extern char g_jobmgr;
}

// SetDprizeCoinDprizes
extern "C" void SetDprizeCoinDprizes(DPRIZECOIN *pcoin, int dprizes)
{
    if (pcoin->dprizes == dprizes) return;
    switch (dprizes) {
    case DPRIZES_IDLE:
        pcoin->wait = GRandInRange(pcoin->waitMin, pcoin->waitMax);
        break;
    case DPRIZES_COLLECTED: {
        RIPHUDSPOT *prip = (RIPHUDSPOT *)CreateEffect(&g_sw, RIPKIND_CAMERA_SPACE, 0);
        if (prip) {
            const RIPVTENTRY *pentry = &prip->pvtrip->slot1;
            prip->pdprizeTarget = pcoin;
            prip->pparam = D_002C0DA0;
            prip->field_0xF8 = 0;
            void *ptarget = (char *)prip + pentry->delta;
            QW pos = PosLoWorld(pcoin);
            pentry->fn(ptarget, pos, 1.0f, 0);
            prip->pdprize = pcoin;
            ROWS3 *pmat = PmatLoWorld(pcoin);
            prip->rowObject[0] = pmat->row[0];
            prip->rowObject[1] = pmat->row[1];
            prip->rowObject[2] = pmat->row[2];
        } else {
            CollectDprizeCoinDirect(pcoin, 0);
        }
        SetEmitterUnpositioned((AMB *)NewEmitter(0x29), 0);
        NotifyDprizeSink(pcoin->aoidploB[1].plo, pcoin);
        dprizes = DPRIZES_HIDDEN;
        pcoin->HandleSpliceEvent(5, 0, 0, 0, 0);
        ShowCoinBlot(&g_sw);
        bevy_camera_follow_activity(&g_jobmgr, 0x12, pcoin);
        break;
    }
    }
    SetDprizeDprizes(pcoin, dprizes);
}
