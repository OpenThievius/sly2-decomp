#include "sly2.h"
#include "so.h"
#include "geom.h"
struct SENSOR;
extern "C" int FFilterOxaBasic(void* pvSensor, GEOM* pgeom);
extern "C" int CidGetBasic(BASIC* pbasic);
extern "C" int FFilterSensorBasic(SENSOR* psensor, GEOM* pgeom);
int FFilterSensorBasic(SENSOR* psensor, GEOM* pgeom)
{
    if (!FFilterOxaBasic(psensor, pgeom))
        return 0;
    return CidGetBasic(pgeom->pso) == 0x31;
}
