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
int NewEmitter(int);
void ShowCoinBlot(SW *);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
void SetDprizeDprizes(DPRIZE *, int);
void func_001C67A0(void *pdprize, s32 unused);
extern SW B_003DD490;
extern void *D_002C0DA0[28];
extern char B_002DEB30;
}

// SetDprizeCoinDprizes
extern "C" void func_001C65F8(DPRIZECOIN *pcoin, int dprizes)
{
    if (pcoin->dprizes == dprizes) return;
    switch (dprizes) {
    case DPRIZES_IDLE:
        pcoin->wait = GRandInRange(pcoin->waitMin, pcoin->waitMax);
        break;
    case DPRIZES_COLLECTED: {
        RIPHUDSPOT *prip = (RIPHUDSPOT *)CreateEffect(&B_003DD490, RIPKIND_CAMERA_SPACE, 0);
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
            func_001C67A0(pcoin, 0);
        }
        SetEmitterUnpositioned((AMB *)NewEmitter(0x29), 0);
        NotifyDprizeSink(pcoin->aoidploB[1].plo, pcoin);
        dprizes = DPRIZES_HIDDEN;
        pcoin->HandleSpliceEvent(5, 0, 0, 0, 0);
        ShowCoinBlot(&B_003DD490);
        bevy_camera_follow_activity(&B_002DEB30, 0x12, pcoin);
        break;
    }
    }
    SetDprizeDprizes(pcoin, dprizes);
}
