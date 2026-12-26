#include "sly2.h"
#include "guard.h"
extern "C" {
SENSORENTRY *PentryFindSensorLo(SENSOR *lo, int key)
{
    if (key == 0)
        return 0;
    for (int index = 0; index < lo->centry; index++) {
        SENSORENTRY *entry = &lo->aentry[index];
        if (entry->plo == (LO *)key)
            return entry;
    }
    return 0;
}
}
