#include "guard.h"
extern "C" SENSORENTRY *PentryFindSensorLo(SENSOR *, LO *);

// The state the sensor keeps for the object, -1 when it does not watch it.
extern "C" int NGetSensorLoState(SENSOR *sensor, LO *object)
{
    SENSORENTRY *entry = PentryFindSensorLo(sensor, object);
    if (entry)
        return entry->state;
    return -1;
}
