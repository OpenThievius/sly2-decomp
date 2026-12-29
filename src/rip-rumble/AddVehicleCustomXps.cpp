// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vehicle.h"
#include "geom.h"
#include "oxa.h"
#include "bsp.h"
extern "C" void func_001F5990(struct SO *pso, GEOM *geom, int cbsp, void *absp, BSP *pbspLast, void *ptarget);
extern "C" void AddVehicleWheelBspXps(VEHICLE *pvehicle, VEHICLEWHEEL *pwheel, GEOM *pgeomOther, int cbsp, void *absp, BSP *pbspRoot, XP **ppxpFirst);

extern "C" void AddVehicleCustomXps(VEHICLE *vehicle, GEOM *geom, int cbsp, void *absp, BSP *pbspLast, void **ppxpFirst)
{
    func_001F5990(vehicle, geom, cbsp, absp, pbspLast, ppxpFirst);
    SO *psoOther = geom->pso->poxa->owner;
    if (psoOther->FIsLocked() != 0) {
        for (int index = 0; index < vehicle->cwheel; index++) {
            VEHICLEWHEEL *wheel = vehicle->awheel + index;
            AddVehicleWheelBspXps(vehicle, wheel, geom, cbsp, absp, pbspLast, (XP **)&wheel->pxps);
        }
    }
}
