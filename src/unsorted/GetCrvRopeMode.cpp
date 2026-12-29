#include "crv.h"
#include "ropesim.h"
/* the getter beside SetCrvRopeMode in the property table D_002B85E0: the rope's mode, -1 without a rope */
extern "C" int GetCrvRopeMode(CRV* arg0)
{
    int v0 = -1;
    ROPESIM* v1 = arg0->pattach;
    if (v1 != 0) {
        v0 = v1->mode;
    }
    return v0;
}
