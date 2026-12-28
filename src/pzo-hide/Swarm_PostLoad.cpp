// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "alloc.h"
#include "dl.h"
#include "pzo_hide.h"
#include "swheaps.h"
#include "geom.h"
#include "swfind.h"

extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
extern SW B_003DD490;
void InitDl__FP2DLi(DL *, s32);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
struct SOHIT;
void func_0017F138(SOHIT *psohit);
struct SO;
void AddSoGeomsToOxa(SO *pso);

void Swarm_PostLoad(SWARM *self)
{
    for (s32 index = 0; index < self->cgroup; index++) {
        SWARMGROUP *group = &self->agroup[index];
        group->pcrv = (CRV *)PloFindSwObject_thunk(&B_003DD490, 4, group->oid, self);
        if (group->pcrv == 0) {
            index--;
            self->cgroup -= 1;
        } else {
            InitDl__FP2DLi(&group->dl, SWARMRIDER_DLE_OFFSET);
            for (s32 count = 0; count < group->total; count++) {
                ALLOCREQ request;
                request.cb = 0x70;
                request.cbAlign = 0x10;
                SWARMRIDER *rider = (SWARMRIDER *)AllocateZeroedFrontMemory(&request);
                rider->group = group;
                rider->state = SWARMRIDERSTATE_Nil;
                AppendDlEntry(&group->dl, rider);
            }
        }
    }
    func_0017F138(self);
    GEOM *geom = &self->ageom[self->cgeom++];
    geom->pxf = self->pxfRoot;
    geom->alo = -1;
    geom->pso = self;
    geom->grf |= 0x8000L << 33;
    geom->grf |= 0x8000L << 34;
    if ((int)(self->grfo >> 0x3C) & 1) {
        AddSoGeomsToOxa(self);
    }
}
}
