#include "sly2.h"
#include "so.h"
#include "phys.h"
extern "C" SO *PsoFindMergeRoot(SO *pso) {
    SO *result = 0;
    for (; pso != 0; pso = result->psoParent) {
        result = pso;
        PHYS *pphys = pso->pphys;
        if (pphys != 0 && !(pphys->ctForce == 3 && pphys->ctTorque == pphys->ctForce))
            break;
        if (result->grfso & 1UL << 34)
            break;
    }
    return result;
}
