#include "sly2.h"
#include "so.h"
struct LO;
extern "C" void SetLoPosMatFromLo(LO *plo, LO *ploSource);
extern "C" void MatchSoOtherObject(SO *pso, LO *plo)
{
    SetLoPosMatFromLo(pso, plo);
    if (pso->pphys) {
        pso->Slot35(plo->GetVelocityVec());
        pso->Slot36(plo->Slot34());
    }
}
