#include "goals.h"

/* Clears a target's curve and object. */
extern "C" void func_002562A8(GOALTARGET *ptarget)
{
    ptarget->pcrv = 0;
    ptarget->plo = 0;
}
