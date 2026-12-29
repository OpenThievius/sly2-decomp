#include "goals.h"

/* Clears a target's curve and object. */
extern "C" void ClearGoalTarget(GOALTARGET *ptarget)
{
    ptarget->pcrv = 0;
    ptarget->plo = 0;
}
