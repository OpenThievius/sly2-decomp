#include "sly2.h"
#include "so.h"
extern "C" void SetLoPosMatFromLo(SO *, LO *);
void MatchSoOtherObject(SO *pso, LO *plo)
{
    SetLoPosMatFromLo(pso, plo);
    if (pso->pphys) {
        pso->Slot35(plo->GetVelocityVec());
        pso->Slot36(plo->Slot34());
    }
}
