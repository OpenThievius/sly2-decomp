#include "sly2.h"
struct CRV;
#include "slotso.h"
extern "C" void SetSlotSoSmp(SLOTSO *, float);
extern "C" void SetSlotSoState(SLOTSO *, int);
extern "C" f32 UMinCrv(struct CRV *crv);
extern "C" float bevy_player_p5_target_1e77e8(CRV *);
extern "C" void EvaluateCrvFromU(CRV *pcrv, float u, QW *ppos, QW *pnormTangent);
extern "C" void func_001B0D90(SLOTSO *pso)
{
    SetSlotSoSmp(pso, 1.0f);
    if (pso->pcrvWander != 0) {
        SetSlotSoState(pso, SLOTSOS_Wander);
        pso->uWander = UMinCrv(pso->pcrvWander);
        pso->duWander = bevy_player_p5_target_1e77e8(pso->pcrvWander);
        QW pos;
        EvaluateCrvFromU(pso->pcrvWander, pso->uWander, &pos, 0);
        pso->TranslateToPos(pos);
    } else {
        SetSlotSoState(pso, SLOTSOS_Idle);
    }
}
