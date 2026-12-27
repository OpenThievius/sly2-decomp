#include "sly2.h"
#include "guard.h"
extern "C" {
SENSORENTRY *PentryFindSensorLo(SENSOR *psensor, LO *plo)
{
    if (plo == 0)
        return 0;
    for (int ientry = 0; ientry < psensor->centry; ientry++) {
        SENSORENTRY *pentry = &psensor->aentry[ientry];
        if (pentry->plo == plo)
            return pentry;
    }
    return 0;
}
}
