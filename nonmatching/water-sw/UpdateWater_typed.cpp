/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "so.h"
#include "phys.h"
#include "step.h"
#include "xf.h"
#include "geom.h"
#include "oxa.h"
#include "xa.h"
#include "sw.h"
#include "alloc.h"
#include "lsg.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct WATERSPLASH {
    int msg;
    u8 unknown_0x4[4];
    float volume;
    u8 unknown_0xC[4];
    QW up, pos;
    u8 unknown_0x30[0x10];
};
struct MSGWATER { WATER *pwater; SO *pso; };
struct WATERFX : LO {
    virtual void Slot49();
    virtual void Slot50();
    virtual void Splash(WATERSPLASH *);
};
struct WATER : SO {
    XA *pxaFirst;
    u8 unknown_0x154[0x1C];
    WATERFX *pfx;
};
union WATERPOINT { QW q; VECTOR v; };
static inline float MinWaterSpeed(float speed, float limit)
{
    return speed < limit ? speed : limit;
}

extern "C" {
void UpdateSo(SO *);
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
int CpartCollectAlo(SO *, int (*)(void *, GEOM *), void *, GEOM **);
int func_00229D60(void *, GEOM *);
int GetSoNoXpsAll(SO *);
int FXfKindDynamic(short);
float UGetWaterSubmerged(WATER *, SO *, int, int);
XA *PxaAllocSw(SW *);
void UpdateSwXaList__FP2SWPP2XA(SW *, XA **);
int FIsBasicDerivedFrom(void *, int);
int ClsgClipEdgeToObjects(QW, QW, int, GEOM **, int, LSG *);
AMB *NewEmitter(int);
void SetEmitterUnpositioned(AMB *, void *);
void SetAmbRange(AMB *, float, float);
void SetAmbVolume(AMB *, float);
extern SW B_003DD490;
extern QW g_2a2dc0, g_2a2dd0;
}

extern "C" void UpdateWater(WATER *water)
{
    int frame;
    ALLOCREQ req;
    WATERPOINT velocity, a, b;
    LSG segments[16];
    WATERSPLASH msg;
    UpdateSo(water);
    if (water->cgeom == 0) return;
    for (XA *xa = water->pxaFirst; xa; xa = xa->pxaNext)
        xa->pso->grfso |= 1UL << 31;

    CStackFrame_Construct(&frame);
    req.cb = water->cgeom * 4;
    req.cbAlign = 0x10;
    GEOM **parts = (GEOM **)PvAllocStackImpl__Fi(&req);
    int cparts = CpartCollectAlo(water, func_00229D60, 0, parts);
    for (OX *ox = water->poxa->first; ox; ox = ox->next) {
        SO *so = ox->pso;
        if (!so->pphys || so->pphys->field_0xD4 < 0.0001f || GetSoNoXpsAll(so) ||
            !FXfKindDynamic(so->pxfLinear->kind) || UGetWaterSubmerged(water, so, 0, 0) == 0.0f)
            continue;
        so->grfso |= 1UL << 32;
        if (so->grfso & (1UL << 31)) continue;
        XA *xa = PxaAllocSw(&B_003DD490);
        xa->pwater = water;
        xa->pso = so;
        xa->pxaNext = water->pxaFirst;
        water->pxaFirst = xa;
        if (!water->pfx) continue;
        velocity.q = so->GetVelocityVec();
        if (!(velocity.v.z < -100.0f)) continue;
        for (int i = 0; i < so->cgeom; i++) {
            GEOM *geom = so->ageom + i;
            if (geom->grf & (0xA000UL << 35)) continue;
            a.q = VectorSub(geom->matWorld.row[3], g_2a2dd0);
            b.q = VectorSub(geom->pxf->matWorld.row[3], g_2a2dd0);
            float dz;
            if (FIsBasicDerivedFrom(so, 0x33))
                dz = ((STEP *)so)->vecLocal.z;
            else
                dz = so->poxa->aMin[2] - geom->pxf->matWorld.mat[3][2];
            a.v.z += dz;
            b.v.z += dz;
            if (ClsgClipEdgeToObjects(a.q, b.q, cparts, parts, 16, segments) <= 0) continue;
            float speed = MinWaterSpeed(-velocity.v.z, 600.0f) * 0.0016666667f;
            OXA *oxa = so->poxa;
            float width = ((oxa->aMax[0] - oxa->aMin[0]) + (oxa->aMax[1] - oxa->aMin[1])) * 0.5f;
            AMB *emitter = NewEmitter(0x13);
            SetEmitterUnpositioned(emitter, so);
            SetAmbRange(emitter, 100.0f, 1000.0f);
            SetAmbVolume(emitter, speed);
            memset(&msg, 0, sizeof(msg));
            msg.msg = 0xE;
            msg.volume = width * speed;
            msg.up = g_2a2dc0;
            msg.pos = VectorAdd(segments[0].apos[0], g_2a2dc0);
            water->pfx->Splash(&msg);
        }
    }
    for (XA *xa = water->pxaFirst; xa; xa = xa->pxaNext) {
        SO *so = xa->pso;
        s64 flags = so->grfso;
        if (((flags >> 31) & 1) != ((flags >> 32) & 1)) {
            MSGWATER msg;
            msg.pwater = water;
            msg.pso = so;
            so->PostMessage((flags & (1UL << 31)) ? 5 : 4, &msg);
        }
    }
    UpdateSwXaList__FP2SWPP2XA((SW *)water, &water->pxaFirst);
    CStackFrame_Destructor(&frame, 2);
}
