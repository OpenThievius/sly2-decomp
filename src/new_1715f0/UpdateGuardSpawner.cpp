// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "ps2inline.h"
#include "stepguard.h"
#include "guardspawner.h"
#include "vu0inline.h"
#include "clock.h"
#include "matrix3q.h"
#include "so_sm_api.h"

extern SW g_sw;
extern "C" {
struct LO;
void UpdateLo(LO *plo);
s128 PosSpawnerFocus(struct GUARDSPAWNER *pspawner);
void UpdateSpawnSlots(GUARDSPAWNER *, QW);
struct PO;
PO *PpoSwFocusBase(SW *psw);
GUARDSPAWNSLOT *PslotChooseSpawn(GUARDSPAWNER *, void *);
GUARDSPAWNPOINT *PpointChooseSpawn(GUARDSPAWNER *, QW, QW *, MATRIX3Q *, int *);
void ReleaseGuardSpawnSlot(GUARDSPAWNER *pspawner, GUARDSPAWNSLOT *pslot, int kind, unsigned fKeepPoint);
STEPGUARD *PactorSpawnAt(GUARDSPAWNER *pspawner, GUARDSPAWNPOINT *ppoint, QW *ppos, void *rot, int goal);
struct SO;
void SetAloAlpha(SO *alo, float alpha);
struct SO;
void FadeAloIn(SO *palo, float dt);
void SetSensorLoState(SENSOR *, LO *, int);
extern float D_002BE5CC;
extern float g_dtGuardSpawnCheck;
extern float D_002BE5D4;
extern float g_dtGuardSpawnNext;

void UpdateGuardSpawner(GUARDSPAWNER *spawner)
{
    QW position[1];
    MATRIX3Q rotation;
    int fFlip;
    UpdateLo(spawner);
    QW focus = PosSpawnerFocus(spawner);
    UpdateSpawnSlots(spawner, focus);
    if (g_2dded0.t < spawner->tNext)
        return;
    spawner->tNext = g_2dded0.t + g_dtGuardSpawnCheck;
    if (spawner->cSlot == spawner->cSlotMax) {
        float distance = LaneX(SqrtX(SquaredLengthXy(VectorSub(focus, spawner->posLast))));
        int fNear = distance < D_002BE5D4;
        if (fNear)
            return;
    }
    ALERT *alert = 0;
    void *pfocus = PpoSwFocusBase(&g_sw);
    if (pfocus) {
        alert = PalertFind(pfocus);
        if (alert) {
            if (alert->cguard == 0) {
                alert = 0;
            } else {
                switch (spawner->mode) {
                case 0:
                    return;
                case 1:
                    if (D_002BE5CC < g_2dded0.t - alert->tStart)
                        return;
                    break;
                case 2:
                case 3:
                    break;
                }
            }
        }
    }
    void *palertGuard = 0;
    if (alert && alert->cguard == 1)
        palertGuard = alert->apguard[0];
    GUARDSPAWNSLOT *slot = PslotChooseSpawn(spawner, palertGuard);
    if (!slot)
        return;
    GUARDSPAWNPOINT *point = PpointChooseSpawn(spawner, focus, position, &rotation, &fFlip);
    if (!point)
        return;
    spawner->posLast = focus;
    if (slot->pactor)
        ReleaseGuardSpawnSlot(spawner, slot, 0, 1);
    STEPGUARD *actor = PactorSpawnAt(spawner, point, position, &rotation, fFlip);
    if (!actor)
        return;
    SetAloAlpha(actor, 0.01f);
    FadeAloIn(actor, 0.5f);
    if (alert)
        SetSensorLoState(actor->psensor, alert->palo, 2);
    slot->pactor = actor;
    slot->tSpawn = g_2dded0.t;
    slot->ppoint = point;
    spawner->cSlot++;
    point->fBusy = 1;
    void *parg;
    parg = &actor;
    spawner->tNext = g_2dded0.t + g_dtGuardSpawnNext;
    spawner->HandleSpliceEvent(0x19, 0, 1, (sptr)&parg, 0);
}
}
