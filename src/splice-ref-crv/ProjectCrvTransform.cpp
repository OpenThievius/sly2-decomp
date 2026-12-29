// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "ropesim.h"

extern "C" void UpdateRopeSimChain(ROPESIM *);
extern "C" void UpdateRopeSimFree(ROPESIM *);
extern "C" void func_001A5E80(LO *);
extern "C" void ProjectCrvTransform(CRV *pcrv)
{
    ROPESIM *psim = pcrv->pattach;
    if (psim != 0) {
        switch (psim->mode) {
        case 0: case 3: UpdateRopeSimFree(pcrv->pattach); break;
        case 1: case 2: UpdateRopeSimChain(psim); break;
        }
    } else {
        func_001A5E80(pcrv);
    }
}
