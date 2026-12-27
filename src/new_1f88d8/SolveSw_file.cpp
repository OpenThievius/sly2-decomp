// SPDX-License-Identifier: GPL-3.0-or-later
// The world's physics solve: it gathers the groups of touching objects and their contacts, solves each group, and turns the pending
// changes and impulses on an object into velocity.
#include "splicesizes.h"
#include "sly2.h"
#include "sw.h"
#include "oxa.h"
#include "xp.h"
#include "so.h"
#include "xf.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "types.h"
#include "phys.h"
#include "matrix3q.h"
#include "step.h"
#include "geom.h"
#include "clock.h"
#include "dzg.h"
#include "vu.h"
#include "stackframe.h"
#include "vectorquad.h"
#include "cstackframe.h"
#include "alo_lo_api.h"

extern "C" void RecalcSwXpAll(SW *);

extern "C" void func_001F8F80(SW *, int);

/* bits of SO::grfso that mark an object while the groups are gathered */
#define SO_IN_GROUP 0x8000000UL
#define SO_CONTACTS_COLLECTED 0x10000000UL

/* CONSTR::ct: what a constraint takes away from a vector */
enum {
    CT_ALONG_NORMAL = 1, /* the part along the normal */
    CT_OFF_NORMAL = 2,   /* all but that part */
    CT_LOCKED = 3        /* all of it */
};

#define TWO_PI 6.2831855f
#define UNBOUNDED 3.402823466e+38f /* the largest float */

void SolveSw(SW *psw)
{
    int index;
    RecalcSwXpAll(psw);
    psw->pigrfentryRunning = &index;
    for (index = 0; index < psw->cgrfentry; index++) {
        GRFENTRY *pgrfentry = &psw->agrfentry[index];
        if ((pgrfentry->grf & 0x24) == 4)
            pgrfentry->plo->ProjectTransform();
    }
    psw->pigrfentryRunning = 0;
    func_001F8F80(psw, 1);
    RecalcSwXpAll(psw);
    func_001F8F80(psw, 6);
}

extern "C" void func_001F8E90(SW *psw, SO *pso, int *pcso, SO **apso)
{
    pso->grfso |= SO_IN_GROUP;
    apso[*pcso] = pso;
    *pcso = *pcso + 1;
    for (OX *pnode = pso->poxa->first; pnode != 0; pnode = pnode->next) {
        if (pnode->pxp == 0)
            continue;
        SO *psoOther = pnode->pso;
        if ((psoOther->grfso & SO_IN_GROUP) != 0)
            continue;
        PHYS *pphys = psoOther->pphys;
        if (pphys == 0)
            continue;
        if (pphys->ctForce == CT_LOCKED && pphys->ctTorque == CT_LOCKED)
            continue;
        func_001F8E90(psw, psoOther, pcso, apso);
    }
}

int FXfKindStatic(int);

void func_001F8E90(SW *, SO *, int *, SO **);

void func_001F9240(SW *, unsigned, int, SO **);

void func_001F8F80(SW *psw, unsigned grf)
{
    struct { SO *apso[769]; int cso; } group;
    OXA *poxa;
    SO *pso;
    for (poxa = (OXA *)psw->dlOxaWorld.head; poxa != 0; poxa = (OXA *)poxa->dleWorld.next) {
        pso = poxa->owner;
        PHYS *pphys = pso->pphys;
        if (pphys == 0) continue;
        if ((pso->grfso & SO_IN_GROUP) != 0) continue;
        if (pphys->ctForce == CT_LOCKED && pphys->ctTorque == CT_LOCKED) continue;
        if ((grf & 1) != 0) {
            if (FXfKindStatic(pso->pxfLinear->kind) != 0 && FXfKindStatic(pso->pxfAngular->kind) != 0) continue;
        }
        group.cso = 0;
        func_001F8E90(psw, pso, &group.cso, group.apso);
        func_001F9240(psw, grf, group.cso, group.apso);
    }
    for (poxa = (OXA *)psw->dlOxaWorld.head; poxa != 0; poxa = (OXA *)poxa->dleWorld.next) {
        pso = poxa->owner;
        pso->grfso &= ~SO_IN_GROUP;
        pso->grfso &= ~SO_CONTACTS_COLLECTED;
    }
}

/* a kind-0xE (custom) contact's root object (XPD::psoRoot) is a STEP */

int func_001F90D0(void *psw, int grf, int cso, SO **apso, int cxpMax, XP **axp)
{
    int cxp = 0;
    for (int iso = 0; iso < cso; iso++) {
        SO *pso = apso[iso];
        pso->grfso |= SO_CONTACTS_COLLECTED;
        OX *node = pso->poxa->first;
        for (;;) {
            XP *pxp;
        findNode:
            if (node != 0) {
                if ((node->pso->grfso & SO_CONTACTS_COLLECTED) != 0) {
                    node = node->next;
                    goto findNode;
                }
                pxp = node->pxp;
            } else {
                pxp = pso->poxa->own;
            }
            for (; pxp != 0; pxp = pxp->pxpNext) {
                if (pxp->kind == 0xd)
                    continue;
                if (pxp->kind == 0xe) {
                    if ((((STEP *)pxp->axpd[0].psoRoot)->Slot85() & 4) == 0)
                        continue;
                }
                if (cxp >= cxpMax)
                    return cxp;
                pxp->ixp = cxp;
                axp[cxp++] = pxp;
            }
            if (node == 0)
                break;
            node = node->next;
        }
    }
    return cxp;
}

extern "C" void SolveSwGroup(SW *psw, int grf, int cso, SO **apso, int cxp, XP **axp);

extern "C" void func_001F9240(SW *psw, int grf, int cso, SO **apso)
{
    XP *axp[64];
    int index;
    int cxp = func_001F90D0(psw, grf, cso, apso, 0x40, axp);
    if (grf & 1) {
        if (cxp == 0)
            grf = 0;
    } else {
        if (grf & 4) {
            for (index = 0; index < cxp; index++) {
                XP *pxp = axp[index];
                if (pxp->kind == 0xB) {
                    if (__builtin_fabsf(pxp->gScale) > 0.1f)
                        break;
                } else if (pxp->gScale < -2.0f)
                    break;
            }
            if (index >= cxp)
                grf &= ~4;
        }
        if (grf & 2) {
            for (index = 0; index < cxp; index++) {
                XP *pxp = axp[index];
                QW normal = pxp->normal;
                if (pxp->kind == 0xB ? __builtin_fabsf(LaneX(DotProduct(pxp->velRel, normal))) > 5.0f
                                       : LaneX(DotProduct(pxp->velRel, normal)) < -5.0f)
                    break;
            }
            if (index >= cxp)
                grf &= ~2;
        }
    }
    if (grf != 0)
        SolveSwGroup(psw, grf, cso, apso, cxp, axp);
}

extern "C" DZG *InitDzg(DZG *pdzg, int cxp, XP **axp, int cso, SO **apso);

extern "C" void SolveDzgFric__FP3DZGiiPP2XPPiPPP2SOf(DZG *pdzg, int grf);

extern "C" void ApplyDzg(DZG *pdzg, float sdvMax, float sdwMax);

extern "C" void ClearDzgSolution__FP3DZG(DZG *pdzg);

extern "C" void RecalcSwXpPos(SW *psw, int cpxp, XP **apxp);

extern "C" float GRandInRange(float gMin, float gMax);

extern "C" void SleepSo(SO *pso);

extern "C" SW B_003DD490;

/* how far a speed carries in a time step */
// steer-ok: the arguments load dt before the speed, as retail; speed * dt in place scores 4
static inline float DistanceInStep(float dt, float speed)
{
    return speed * dt;
}

/* first . second over x, y and z, the vectors passed by value */
static inline float DotVectors(VU_VECTOR first, VU_VECTOR second)
{
    return LaneX(DotProduct(first.m_q, second.m_q));
}

/* the squared angular speed of an object's transform */
// steer-ok: the by-value vectors give the second load; SquaredLength of the field scores 15
static inline float SquaredAngularSpeed(SO *pso)
{
    VU_VECTOR angular = (VU_VECTOR &)pso->pxfAngular->vel;
    return DotVectors(angular, (VU_VECTOR &)pso->pxfAngular->vel);
}

/* the speeds under which a group of objects is put to sleep, squared */
#define SLEEP_SPEED_SQUARED 25.0f
#define SLEEP_ANGULAR_SPEED_SQUARED 0.00250000018f

/* solves the contacts of one group of touching objects: grf 1 resting contacts, 2 impacts, 4 pushes interpenetrating objects apart */
extern "C" void SolveSwGroup(SW *psw, int grf, int cso, SO **apso, int cxp, XP **axp)
{
    CStackFrame frame;
    DZG dzg;
    int ixp;
    int iso;
    XP *pxp;
    DZ *pdz;
    InitDzg(&dzg, cxp, axp, cso, apso);
    for (ixp = 0; ixp < cxp; ixp++) {
        pxp = axp[ixp];
        pdz = &dzg.adz[ixp];
        XPARG *pxparg = (XPARG *)&dzg.axpd[ixp];
        pxparg->pxp = pxp;
        pxparg->impulse = pxp->normal;
        switch (pxp->kind) {
        case 0xB:
            pdz->dzk = 1;
            pdz->lo = -UNBOUNDED;
            pdz->hi = UNBOUNDED;
            break;
        case 0xE:
            if (grf & 1) {
                pdz->lo = DistanceInStep(g_2dded0.dt, pxp->s);
                pdz->hi = DistanceInStep(g_2dded0.dt, *(f32 *)&pxp->field_0xA4);
                pdz->dzk = pxp->s < 0.0f;
            } else {
                pdz->lo = 0.0f;
                pdz->hi = UNBOUNDED;
                pdz->dzk = 0;
            }
            break;
        default:
            pdz->dzk = 0;
            pdz->lo = 0.0f;
            pdz->hi = UNBOUNDED;
            break;
        }
        AppendDzgDz__FP3DZGP2DZ(&dzg, pdz, pxparg);
    }
    if (grf & 4) {
        float gMax = 0.0f;
        for (ixp = 0; ixp < cxp; ixp++) {
            pxp = axp[ixp];
            pdz = &dzg.adz[ixp];
            if (pdz->dzk == 1)
                pdz->sf = pxp->gScale;
            else
                pdz->sf = pxp->gScale + 1.0f;
            float gAbs = __builtin_fabsf(pxp->gScale);
            if (gAbs > gMax)
                gMax = gAbs;
        }
        SolveDzg__FP3DZGiiPP2XPPiPPP2SO(&dzg, 4);
        ApplyDzg(&dzg, 2.0f * gMax, TWO_PI);
        for (iso = 0; iso < cso; iso++)
            ;
        for (iso = 0; iso < cso; iso++)
            apso[iso]->Slot67();
        if (grf == 4)
            return;
        ClearDzgSolution__FP3DZG(&dzg);
    }
    float sqMax = 0.0f;
    if (grf & 1) {
        RecalcSwXpPos(psw, cxp, axp);
        RecalcSwXpMovement(psw, cxp, axp);
        for (int ixpResting = 0; ixpResting < cxp; ixpResting++) {
            pxp = axp[ixpResting];
            pdz = &dzg.adz[ixpResting];
            StoreLaneXWord(&pdz->sf, DotProduct(pxp->velRel, pxp->normal));
            float sq = LaneX(SquaredLength(pxp->velRel));
            if (sq > sqMax)
                sqMax = sq;
        }
    } else {
        for (ixp = 0; ixp < cxp; ixp++) {
            pxp = axp[ixp];
            pdz = &dzg.adz[ixp];
            float bounce = pxp->bounce * GRandInRange(0.9f, 1.1f);
            pdz->sf = LaneX(DotProduct(pxp->velRel, pxp->normal)) * (bounce + 1.0f);
            float sq = LaneX(SquaredLength(pxp->velRel));
            if (sq > sqMax)
                sqMax = sq;
        }
    }
    SolveDzgFric__FP3DZGiiPP2XPPiPPP2SOf(&dzg, grf);
    ApplyDzg(&dzg, 2.0f * Sqrt(sqMax), 50.0f);
    for (iso = 0; iso < cso; iso++)
        ;
    if (grf & 1) {
        for (iso = 0; iso < cso; iso++)
            apso[iso]->Slot65();
        for (iso = 0; iso < cso; iso++) {
            SO *pso = apso[iso];
            if (pso->pxfLinear->kind == 2)
                break;
            if (pso->pxfAngular->kind == 2)
                break;
            PHYS *pphys = pso->pphys;
            int fMoving = 0;
            if (LaneX(SquaredLength(pso->pxfLinear->vel)) > SLEEP_SPEED_SQUARED
                || SquaredAngularSpeed(pso) > SLEEP_ANGULAR_SPEED_SQUARED
                || LaneX(SquaredLength(pphys->linear)) > SLEEP_SPEED_SQUARED
                || LaneX(SquaredLength(pphys->angular)) > SLEEP_ANGULAR_SPEED_SQUARED)
                fMoving = 1;
            if (fMoving)
                break;
        }
        if (iso >= cso) {
            for (iso = 0; iso < cso; iso++)
                SleepSo(apso[iso]);
            RecalcSwXpPos(&B_003DD490, cxp, axp);
            RecalcSwXpMovement(&B_003DD490, cxp, axp);
        }
    } else {
        for (iso = 0; iso < cso; iso++)
            apso[iso]->Slot66();
    }
}

extern QW g_2a2dd0;

extern "C" int FFloatsNear__Ffff(float, float, float);

QW ApplyConstrLocal(void *, void *, QW);

void AddSoAcceleration(SO *, QW);

void UpdateSoDriven(SO *);

static inline int NearLane(float a, float b) { return FFloatsNear__Ffff(a, b, 0.0001f); }

static inline int FSameXyz(QW first, QW second)
{
    int same = 0;
    if (FFloatsNear__Ffff(LaneX(first), LaneX(second), 0.0001f)
        && FFloatsNear__Ffff(LaneYInGeneralRegister(first), LaneYInGeneralRegister(second), 0.0001f))
        same = FFloatsNear__Ffff(LaneZInGeneralRegister(first), LaneZInGeneralRegister(second), 0.0001f) != 0;
    return same;
}

void AddSoGravityAcceleration(SO *pso)
{
    QW gravity = pso->pphys->dvGravity;
    QW zero = g_2a2dd0;
    int apply = 0;
    if (!FSameXyz(zero, gravity))
        apply = pso->pphys->ctForce != CT_LOCKED;
    if (apply) {
        PHYS *pphys = pso->pphys;
        AddSoAcceleration(pso, ApplyConstrLocal(&pphys->cnstrForce, pso->pxfLinear, pphys->dvGravity));
    }
    if (pso->pxaFirst != 0) UpdateSoDriven(pso);
}

extern "C" MATRIX3Q LoadRotateMatrix(QW);

/* the rows of mat each rotated by the three rows of rotation, into out */
/* writes the three rows of a rotation into a transform, their fourth elements zero */
static inline void SetXfRotation(XF *pxf, const MATRIX3Q &rotation)
{
    pxf->mat.row[0] = rotation.row[0];
    pxf->mat.row[1] = rotation.row[1];
    pxf->mat.row[2] = rotation.row[2];
    pxf->mat.mat[2][3] = 0.0f;
    pxf->mat.mat[1][3] = 0.0f;
    pxf->mat.mat[0][3] = 0.0f;
}

static inline void ClearXyz(VECTOR *pvector)
{
    pvector->z = 0.0f;
    pvector->y = 0.0f;
    pvector->x = 0.0f;
}

static inline void StampXf(SW *psw, XF *pxf)
{
    pxf->generation = ++psw->generation;
}

static inline void RotateMatrix3(MATRIX3Q *out, const MATRIX3Q &rotation, const MATRIX3Q &mat)
{
    MATRIX3Q result;
    out->row[0] = TransformVectorRowsFirst(mat.row[0], rotation.row[0], rotation.row[1], rotation.row[2]);
    result.row[0] = out->row[0];
    out->row[1] = TransformVectorRowsFirst(mat.row[1], rotation.row[0], rotation.row[1], rotation.row[2]);
    result.row[1] = out->row[1];
    result.row[2] = TransformVectorRowsFirst(mat.row[2], rotation.row[0], rotation.row[1], rotation.row[2]);
    out->row[2] = result.row[2];
}

extern "C" void SleepXf(SO *, XF *);

extern "C" void *__as__6VECTORG9VU_VECTOR(void *, QW);

extern "C" void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);

extern "C" void func_001F38A8(GEOM *);

extern "C" void func_001F4D50(SO *);

extern "C" void SleepSo(SO *pso)
{
    VECTORQUAD scale;
    MATRIX3Q mat;
    XF *pxfLinear = pso->pxfLinear;
    XF *pxfAngular = pso->pxfAngular;
    VECTOR *pvelLinear = (VECTOR *)&pxfLinear->vel;
    VECTOR *pvelAngular = (VECTOR *)&pxfAngular->vel;
    SleepXf(pso, pxfLinear);
    SleepXf(pso, pxfAngular);
    QW pos = pxfLinear->mat.row[3];
    scale.q = VectorFromFloat(g_2dded0.dt * -0.5f);
    QW posNew = ScaleAddX(pos, pxfLinear->vel, scale.q);
    __as__6VECTORG9VU_VECTOR(&pxfLinear->mat.row[3], posNew);
    pxfLinear->mat.mat[3][3] = 1.0f;
    StampXf(&B_003DD490, pxfLinear);
    ClearXyz(pvelLinear);
    scale.q = VectorFromFloat(g_2dded0.dt * -0.5f);
    MATRIX3Q product;
    MATRIX3Q rotation = LoadRotateMatrix(VectorScaleX(pxfAngular->vel, scale.q));
    RotateMatrix3(&product, rotation, *(const MATRIX3Q *)&pxfAngular->mat);
    mat = product;
    NormalizeRotateMatrix3__FP7MATRIX3(&mat);
    SetXfRotation(pxfAngular, mat);
    StampXf(&B_003DD490, pxfAngular);
    ClearXyz(pvelAngular);
    pso->UpdateXfWorldHierarchy();
    func_001F3900(pso);
    if (pso->poxa != 0) {
        for (GEOM *pgeom = (GEOM *)pso->poxa->dlGeom.head; pgeom != 0; pgeom = pgeom->pgeomNext) {
            if (!(pgeom->grf & (1UL << 50)))
                func_001F38A8(pgeom);
        }
    }
    func_001F4D50(pso);
}

extern "C" void WakeXf(SO *, XF *);

extern "C" QW ConvertXfVec(XF *, XF *, QW);

extern "C" void func_001F4BF8(SO *);

/* FSameXyz again, reading x through LaneXMoved */
static inline int FSameXyzMoved(QW first, QW second)
{
    int same = 0;
    if (FFloatsNear__Ffff(LaneXMoved(first), LaneXMoved(second), 0.0001f)
        && FFloatsNear__Ffff(LaneYInGeneralRegister(first), LaneYInGeneralRegister(second), 0.0001f))
        same = FFloatsNear__Ffff(LaneZInGeneralRegister(first), LaneZInGeneralRegister(second), 0.0001f) != 0;
    return same;
}

/* turns the changes waiting on the object into velocity, clears them, and moves its transforms by half a frame of the velocity they add */
extern "C" void bevy_physics_driver_1f9e70(SO *pso)
{
    if (pso->pphys == 0)
        return;
    int changed = 0;
    XF *pxfLinear = pso->pxfLinear;
    XF *pxfAngular = pso->pxfAngular;
    QW dv;
    QW dw;
    if (!FSameXyzMoved(g_2a2dd0, pso->dposPending)) {
        VECTOR *pdv = (VECTOR *)&pso->dposPending;
        changed = 1;
        WakeXf(pso, pxfLinear);
        dv = ConvertXfVec(0, pxfLinear->pxfParent, pso->dposPending);
        ClearXyz(pdv);
        pxfLinear->vel = VectorAdd(pxfLinear->vel, dv);
    } else {
        dv = VectorZero();
    }
    if (!FSameXyzMoved(g_2a2dd0, pso->drotPending)) {
        VECTOR *pdw = (VECTOR *)&pso->drotPending;
        changed = 1;
        WakeXf(pso, pxfAngular);
        dw = ConvertXfVec(0, pxfAngular->pxfParent, pso->drotPending);
        ClearXyz(pdw);
        pxfAngular->vel = VectorAdd(pxfAngular->vel, dw);
    } else {
        dw = VectorZero();
    }
    if (changed != 0) {
        func_001F4BF8(pso);
        if (!FSameXyzMoved(g_2a2dd0, dv)) {
            __as__6VECTORG9VU_VECTOR(&pxfLinear->mat.row[3], ScaleAddX(pxfLinear->mat.row[3], dv, VectorHolderFromFloat(g_2dded0.dt * 0.5f).m_q));
            pxfLinear->mat.mat[3][3] = 1.0f;
            StampXf(&B_003DD490, pxfLinear);
        }
        if (!FSameXyzMoved(g_2a2dd0, dw)) {
            MATRIX3Q combined;
            MATRIX3Q product;
            MATRIX3Q rotation = LoadRotateMatrix(VectorScaleX(dw, VectorHolderFromFloat(g_2dded0.dt * 0.5f).m_q));
            RotateMatrix3(&product, rotation, *(const MATRIX3Q *)&pxfAngular->mat);
            combined = product;
            NormalizeRotateMatrix3__FP7MATRIX3(&combined);
            SetXfRotation(pxfAngular, combined);
            StampXf(&B_003DD490, pxfAngular);
        }
        pso->UpdateXfWorldHierarchy();
    }
}

extern "C" void func_001FA328(SO *pso)
{
    if (pso->pphys != 0) {
        if (!FSameXyz(g_2a2dd0, pso->dposPending)) {
            XF *pxf = pso->pxfLinear;
            VECTOR *pdv = (VECTOR *)&pso->dposPending;
            WakeXf(pso, pxf);
            QW dv = VectorFromQuad(ConvertXfVec(0, pxf->pxfParent, *(QW *)pdv));
            pdv->z = 0;
            pdv->y = 0;
            pdv->x = 0;
            pxf->vel = VectorAdd(pxf->vel, dv);
            func_001F4BF8(pso);
        }
        if (!FSameXyz(g_2a2dd0, pso->drotPending)) {
            XF *pxf = pso->pxfAngular;
            VECTOR *pdv = (VECTOR *)&pso->drotPending;
            WakeXf(pso, pxf);
            QW dv = VectorFromQuad(ConvertXfVec(0, pxf->pxfParent, *(QW *)pdv));
            pdv->z = 0;
            pdv->y = 0;
            pdv->x = 0;
            pxf->vel = VectorAdd(pxf->vel, dv);
            func_001F4BF8(pso);
        }
    }
}

/* applies the displacement and the rotation waiting on the object to its transforms, then clears them */
extern "C" void func_001FA528(SO *pso)
{
    int changed = 0;
    if (pso->pphys == 0)
        return;
    if (!FSameXyz(g_2a2dd0, pso->dposPending)) {
        XF *pxf = pso->pxfLinear;
        VECTOR *pdpos = (VECTOR *)&pso->dposPending;
        changed = 1;
        WakeXf(pso, pxf);
        QW moved = ConvertXfVec(0, pxf->pxfParent, pso->dposPending);
        ClearXyz(pdpos);
        __as__6VECTORG9VU_VECTOR(&pxf->mat.row[3], VectorAdd(pxf->mat.row[3], moved));
        pxf->mat.mat[3][3] = 1.0f;
        StampXf(&B_003DD490, pxf);
    }
    if (!FSameXyz(g_2a2dd0, pso->drotPending)) {
        XF *pxf = pso->pxfAngular;
        VECTOR *pdrot = (VECTOR *)&pso->drotPending;
        changed = 1;
        WakeXf(pso, pxf);
        QW moved = ConvertXfVec(0, pxf->pxfParent, pso->drotPending);
        ClearXyz(pdrot);
        MATRIX3Q *pmat = (MATRIX3Q *)&pxf->mat;
        MATRIX3Q combined;
        MATRIX3Q product;
        MATRIX3Q rotation = LoadRotateMatrix(moved);
        RotateMatrix3(&product, rotation, *pmat);
        combined = product;
        *pmat = combined;
        pxf->mat.mat[1][3] = 0.0f;
        pxf->mat.mat[2][3] = 0.0f;
        pxf->mat.mat[0][3] = 0.0f;
        StampXf(&B_003DD490, pxf);
    }
    if (changed != 0) {
        pso->UpdateXfWorldHierarchy();
        func_001F4BF8(pso);
    }
}

/* a constraint on a vector */
struct CONSTR {
    /* 0x00 */ QW normal;
    /* 0x10 */ int ct;
};

/* ApplyConstr with the normal given in the frame of the transform's parent */
extern "C" QW ApplyConstrLocal(CONSTR *pconstr, XF *pxf, QW v)
{
    switch (pconstr->ct) {
    case CT_LOCKED:
        v = VectorZero();
        break;
    case CT_OFF_NORMAL: {
        XF *pxfParent = pxf->pxfParent;
        if (pxfParent != 0) {
            const MATRIX3Q *pmat = (const MATRIX3Q *)&pxfParent->matWorld;
            QW world = TransformVector(pconstr->normal, pmat->row[0], pmat->row[1], pmat->row[2]);
            QW normal = ScaleByReciprocalX(world, SqrtX(DotProduct(world, world)));
            v = VectorScaleX(normal, DotProduct(v, normal));
        } else {
            v = VectorScaleX(pconstr->normal, DotProduct(v, pconstr->normal));
        }
        break;
    }
    case CT_ALONG_NORMAL: {
        XF *pxfParent = pxf->pxfParent;
        if (pxfParent != 0) {
            const MATRIX3Q *pmat = (const MATRIX3Q *)&pxfParent->matWorld;
            QW world = TransformVector(pconstr->normal, pmat->row[0], pmat->row[1], pmat->row[2]);
            QW normal = ScaleByReciprocalX(world, SqrtX(DotProduct(world, world)));
            v = VectorSub(v, VectorScaleX(normal, DotProduct(v, normal)));
        } else {
            v = VectorSub(v, VectorScaleX(pconstr->normal, DotProduct(v, pconstr->normal)));
        }
        break;
    }
    }
    return v;
}

extern "C" QW ApplyConstr(CONSTR *pconstr, QW v)
{
    switch (pconstr->ct) {
    case CT_LOCKED:
        v = VectorZero();
        break;
    case CT_OFF_NORMAL:
        v = VectorScaleX(pconstr->normal, DotProduct(v, pconstr->normal));
        break;
    case CT_ALONG_NORMAL:
        v = VectorSub(v, VectorScaleX(pconstr->normal, DotProduct(v, pconstr->normal)));
        break;
    }
    return v;
}

QW DvFromImpulse(SO *so, QW impulse)
{
    VectorHolder scale = VectorHolderFromMemory(so->pphys->field_0xD0);
    QW dv = ScaleByReciprocalX(impulse, scale.m_q);
    return ApplyConstrLocal(&so->pphys->cnstrForce, so->pxfLinear, dv);
}

extern "C" QW PosLoWorld(SO *);

QW DwFromTorque(SO *, QW);

QW DwFromImpulseAtPos(SO *pso, QW pos, QW impulse)
{
    QW offset = VectorSub(pos, PosLoWorld(pso));
    return DwFromTorque(pso, CrossProduct(offset, impulse));
}

QW DwFromTorque(SO *pso, QW torque)
{
    XF *pxf = pso->pxfAngular;
    MATRIX3Q inverse;
    InvertMatrix3(&inverse, (const MATRIX3Q *)&pxf->matWorld);
    QW local = TransformVector(torque, inverse.row[0], inverse.row[1], inverse.row[2]);
    const MATRIX3Q *pmatPhys = &pso->pphys->matTorqueScale;
    QW scaled = TransformVector(local, pmatPhys->row[0], pmatPhys->row[1], pmatPhys->row[2]);
    const MATRIX3Q *pmatWorld = (const MATRIX3Q *)&pxf->matWorld;
    QW world = TransformVector(scaled, pmatWorld->row[0], pmatWorld->row[1], pmatWorld->row[2]);
    return ApplyConstrLocal(&pso->pphys->cnstrTorque, pso->pxfAngular, world);
}

/* the velocity of the point `pos` of a body that moves at avel[0] and turns at avel[1] about its angular transform's position */
extern "C" QW VecVelocityAtPos(SO *pso, QW *avel, QW pos)
{
    QW offset = VectorSub(pos, pso->pxfAngular->matWorld.row[3]);
    QW turning = CrossProduct(avel[1], offset);
    return VectorAdd(avel[0], turning);
}

void AddSoImpulseAtPos(SO *pso, QW pos, QW impulse)
{
    QW dv = DvFromImpulse(pso, impulse);
    QW dw = DwFromImpulseAtPos(pso, pos, impulse);
    XF *pxfLinear = pso->pxfLinear;
    QW before = pxfLinear->accelQ;
    pxfLinear->accelQ = VectorAdd(before, ConvertXfVec(0, pxfLinear->pxfParent, dv));
    XF *pxfAngular = pso->pxfAngular;
    QW beforeAngular = pxfAngular->accelQ;
    pxfAngular->accelQ = VectorAdd(beforeAngular, ConvertXfVec(0, pxfAngular->pxfParent, dw));
}

void AddSoAcceleration(SO *pso, QW dv)
{
    if (FXfKindDynamic(pso->pxfLinear->kind)) {
        XF *pxf = pso->pxfLinear;
        QW before = pxf->accelQ;
        QW converted = ConvertXfVec(0, pxf->pxfParent, dv);
        pxf->accelQ = VectorAdd(before, converted);
    }
}

void AddSoAngularAcceleration(SO *pso, QW dw)
{
    if (FXfKindDynamic(pso->pxfAngular->kind)) {
        XF *pxf = pso->pxfAngular;
        QW before = pxf->accelQ;
        QW converted = ConvertXfVec(0, pxf->pxfParent, dw);
        pxf->accelQ = VectorAdd(before, converted);
    }
}

void AdjustSoXpVelocity(SO *pso, int, XPARG *pxp, int, int ixpd)
{
    PHYS *pphys = pso->pphys;
    if (pphys != 0) {
        QW impulse = pxp->impulse;
        if (ixpd != 0) {
            VectorHolder minusOne = VectorHolderFromFloat(-1.0f);
            impulse = VectorScaleX(impulse, minusOne.m_q);
        }
        XPARGSIDE *pside = &pxp->aside[ixpd];
        if (pphys->ctForce != CT_LOCKED)
            pside->dv = DvFromImpulse(pso, impulse);
        if (pphys->ctTorque != CT_LOCKED)
            pside->dw = DwFromImpulseAtPos(pso, (pxp->pxp->axpd + ixpd)->pos, impulse);
    }
}

/* the velocity at `pos` of an object that has physics, else zero */
extern "C" void func_001FADD0(SO *pso, QW *avel, QW pos, VECTOR *pvelocity)
{
    if (pso->pphys == 0) {
        pvelocity->z = 0.0f;
        pvelocity->y = 0.0f;
        pvelocity->x = 0.0f;
        return;
    }
    *(QW *)pvelocity = VecVelocityAtPos(pso, avel, pos);
}

extern "C" {
s32 CreateSlotheapSwAlign(void *, s32, s32, s32);

extern s32 B_002DD2E0;

extern s32 B_002DD2E4;

extern s32 B_002DD2E8;

extern s32 B_002DD2EC;

extern s32 B_002DD2F0;

extern s32 B_002DD2F4;

extern s32 B_004520A8;

extern s32 B_004520D0;

extern s32 B_004520F8;

extern s32 B_00452120;

extern s32 B_00452148;

extern s32 B_00452170;

void StaticInitSlotheaps_1fae18(s32 initialize, s32 priority) {
    if ((priority == 0xFFFF) && (initialize != 0)) {
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {
void StaticInitSlotheaps_1fae18(s32, s32);

void func_001FAF50(void) {
    StaticInitSlotheaps_1fae18(1, 0xFFFF);
}
}
