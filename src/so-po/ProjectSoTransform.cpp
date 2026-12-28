#include "sly2.h"
#include "xf.h"
#include "geom.h"
#include "phys.h"
#include "so.h"
#include "clock.h"
#include "alo_lo_api.h"
extern "C" {
void IntegrateCloth(GEOM *, float);
void UpdateGeomShapeWorld(struct GEOM *pgeom);
void bevy_physics_driven_22de88(ALO *palo);
void ProjectSoTransform(SO *pso)
{
    CacheSoGeomWorlds(pso);
    for (int index = 0; index < pso->cgeom; index++) {
        GEOM *pgeom = &pso->ageom[index];
        if ((u32)pgeom->grf != 0) IntegrateCloth(pgeom, g_2dded0.dt);
    }
    PHYS *pphys = pso->pphys;
    if (pphys != 0) {
        if (pso->pxfLinear != 0) pphys->linear = pso->pxfLinear->vel;
        if (pso->pxfAngular != 0) pso->pphys->angular = pso->pxfAngular->vel;
        if (pso->pxfLinear->kind == 1 || pso->pxfLinear->kind == 2 || pso->pxfAngular->kind == 1 || pso->pxfAngular->kind == 2) {
            if (FXfKindDynamic(pso->pxfLinear->kind)) {
                XF *pxf = pso->pxfLinear;
                int *accel = pxf->accel;
                accel[2] = 0;
                accel[1] = 0;
                pxf->accel[0] = 0;
            }
            if (FXfKindDynamic(pso->pxfAngular->kind)) {
                XF *pxf = pso->pxfAngular;
                int *accel = pxf->accel;
                accel[2] = 0;
                accel[1] = 0;
                pxf->accel[0] = 0;
            }
            pso->Slot70();
        }
    }
    bevy_physics_driven_22de88((ALO *)pso);
    for (int index = 0; index < pso->cgeom; index++) {
        GEOM *pgeom = &pso->ageom[index];
        if ((pgeom->grf & GEOM_HIDDEN) == 0) UpdateGeomShapeWorld(pgeom);
    }
}
}
