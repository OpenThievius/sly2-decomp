#include "slotso.h"
#include "clock.h"
extern float g_2a70e0;
extern "C" {
void UpdateSo(SLOTSO *, float);
int SenseSlotSoTargetState(SLOTSO *);
int FSlotSoFacingHeading(SLOTSO *);
void FadeAloOut(SLOTSO *, float);
void SetSlotSoState(SLOTSO *, int);
void SteerSlotSoAlongCrv(SLOTSO *);
}

extern "C" void UpdateSlotSo(SLOTSO *pso, float dt)
{
    UpdateSo(pso, dt);
    int stateNext = pso->state;
    switch (pso->state) {
    case SLOTSOS_Idle:
        stateNext = SenseSlotSoTargetState(pso);
        if (stateNext != SLOTSOS_Alert && pso->tNext <= g_2dded0.t && pso->pcrvWander)
            stateNext = SLOTSOS_Wander;
        break;
    case SLOTSOS_Wander:
        stateNext = SenseSlotSoTargetState(pso);
        if (stateNext != SLOTSOS_Alert && pso->tNext <= g_2dded0.t)
            stateNext = SLOTSOS_Idle;
        break;
    case SLOTSOS_TurnBack:
        stateNext = SenseSlotSoTargetState(pso);
        if (stateNext != SLOTSOS_Alert && FSlotSoFacingHeading(pso))
            stateNext = SLOTSOS_Wander;
        break;
    case SLOTSOS_Alert:
        if (pso->pactAnim == 0 && FSlotSoFacingHeading(pso))
            stateNext = SLOTSOS_Flee;
        break;
    case SLOTSOS_Flee:
        if (pso->tFade <= g_2dded0.t) {
            FadeAloOut(pso, pso->dtFade);
            pso->tFade = g_2a70e0;
        }
        break;
    }
    SetSlotSoState(pso, stateNext);
    SteerSlotSoAlongCrv(pso);
}
