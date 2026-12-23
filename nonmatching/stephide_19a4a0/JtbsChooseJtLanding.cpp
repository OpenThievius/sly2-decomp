// SPDX-License-Identifier: GPL-3.0-or-later
// JtbsChooseJtLanding: pick the best landing target for a jump among every kind of landable object.
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

union V_19B110 { QW q; float f[4]; };
struct TRI_19B110 { int a; int b; int c; };
struct PHYS_19B110 { char pad[0x80]; V_19B110 grav; };
struct JTS_19B110 { char pad0[0xA8]; float tLand; char pad1[0xC0 - 0xAC]; QW posAim; QW vAim; };
struct VT108_19B110 { char pad[0x108]; short delta; short index; QW (*fn)(void *); };
struct JT_19B110 {
    char pad0[0xC];
    VT108_19B110 *vt;
    char pad1[0x58 - 0x10];
    JTS_19B110 *pjts;
    char pad2[0xE8 - 0x5C];
    PHYS_19B110 *pphys;
    void *poxa;
    char pad3[0x218 - 0xF0];
    QW *pposSearch;
    char pad4[0x240 - 0x21C];
    QW posOffset;
    char pad5[0x2C0 - 0x250];
    char jmp[0x4C0 - 0x2C0];
    char attach[0x1000 - 0x4C0];
    unsigned grfTarget;
    char pad6[0x1F30 - 0x1004];
    float gravSurface;
};
struct JMP_19B110 { JT_19B110 *pjt; char pad[0xC]; float u; float s; };
/* the target interface (sw.h TGTDEF) as this module calls it */
struct JT_19B110;
struct TARGET_19B110 {
    u8 unknown_0x0[8];
    f32 dzMax;
    u8 unknown_0xC[0x10];
    u32 grf;
    virtual int FGetWrapRange(float *);
    virtual void GetParam(JT_19B110 *, float *);
    virtual void GetIndicatorPos(JT_19B110 *, QW *, int, float);
};

// spots, handle points, other point targets: list linked at 0x104
struct BASEE0_19B110 { char pad0[0xE0]; };
struct BASE190_19B110 { char pad0[0x190]; };
struct SPOT_19B110 : BASEE0_19B110, TARGET_19B110 {
    SPOT_19B110 *next;
    char pad2[4];
    float scale;
};
// rails, pipes, hshapes: curves linked at 0x1B4
struct CRV_19B110 : BASE190_19B110, TARGET_19B110 {
    CRV_19B110 *next;
};
struct OBJ_19B110 {
    char pad0[0xE0];
    OBJ_19B110 *next;
    char pad1[0xE8 - 0xE4];
    unsigned flags;
    char pad2[0x108 - 0xEC];
    float dzMax;
    char pad3[0x11C - 0x10C];
    unsigned grf;
};
struct SPIRE_19B110 { char pad0[0x100]; SPIRE_19B110 *next; char pad1[4]; float dzMax; };
struct MURRAY_19B110 {
    char pad0[0xEC];
    void *poxa;
    char pad1[0x13D0 - 0xF0];
    int murrays;
    char pad2[0x1914 - 0x13D4];
    int fCarryBusy;
    char pad3[4];
    void *pcarry;
};

struct MJR_19B110 { void *pattach; void *pjmp; void *pobj; int pad; QW vLaunch; };
struct MJT_19B110 { JMP_19B110 *pjmp; void *pobj; int pad[2]; QW pos; };
struct FILTER_19B110 { int c; void **apoxa; };
struct MJP_19B110 { JMP_19B110 *pjmp; void *pobj; };

extern "C" {
extern SPOT_19B110 *B_003E13D8;
extern CRV_19B110 *B_003E13CC;
extern OBJ_19B110 *B_003E13B4;
extern SPIRE_19B110 *B_003E142C;
extern CRV_19B110 *B_003E13C0;
extern SPOT_19B110 *B_003E13FC;
extern CRV_19B110 *B_003E13F0;
extern SPOT_19B110 *B_003E1408;
extern MURRAY_19B110 *g_2f7900;
extern QW g_2a2dd0;
extern float g_2dded0;
extern float D_002BF8E0, D_002BF8E4, D_002BF8E8, D_002BF8EC, D_002BF8F0, D_002BF8F4, D_002BF8F8, D_002BF8FC;
extern float D_002BF904, D_002BF908, D_002BF90C, D_002BF914, D_002BF918;
QW PosLoWorld(void *);
QW GetJmpLaunchVelocity(JMP_19B110 *, int);
int FIsBasicDerivedFrom(void *, int);
float GAdjustJtLandingScore(JMP_19B110 *, void *, float, float);
void MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(JMP_19B110 *, QW, void *, QW, QW, float *, float *, QW *, QW *);
void MeasureJtJumpToTargetAtTime(JMP_19B110 *, void *, QW, float, float *, QW *, QW *);
int FFindJtObstruction(JMP_19B110 *, float, void *, void *, QW, QW, QW, QW, void *);
int FFilterOxa(void *, void *);
int func_0019B0A8(void *, void *);
float GMeasureJumpRail__FP3MJRf(void *, float);
float GMeasureJumpTargetTime(void *, float);
float GMeasureJumpSpire(void *, float);
float GMeasureJumpPipe(void *, float);
float GMeasureJumpHpnt(void *, float);
float GMeasureJumpToHshape(void *, float);
void FindCrvClosestPointAll(void *, QW, int, QW *, int, int, float *);
void Spire_FindClosestPoint(void *, QW, int, int, QW *, int);
void bevy_player_p5_target_1e7410(void *, void *, void *, int, int, float *, int);
float bevy_player_p5_target_1e77e8(void *);
float UFromCrvS(void *, float);
float SMaxCrv(void *);
float SFromCrvU(void *, float);
void GetAttachRopeSlide(void *, void *, float, QW *, QW *);
void PredictSurfaceLanding(void *, QW, QW, QW, float, float, TRI_19B110 *, QW *, QW *);
void GetPathPosFromS(float, void *, QW *, void *);
QW ConvertAloPos(void *, void *, QW);
float atan2f(float, float);
void SetJmpBodyState(JMP_19B110 *, int, void *);
}
float MinimizeRange(float (*)(void *, float), void *, float, float, float, float, float *, float *);

static inline float GMin(const float &a, const float &b) { return a <? b; }

static inline QW VAdd_19B110(QW a, QW b)
{
    return VectorAdd(a, b);
}

static inline QW VSub_19B110(QW a, QW b)
{
    return VectorSub(a, b);
}

// squared distance (VU0 dot product); result moved to an FPR
static inline float DistSq_19B110(QW a, QW b)
{
    return LaneX(SquaredLength(VectorSub(a, b)));
}

// distance (VU0 dot product and square root)
static inline float Dist_19B110(QW a, QW b)
{
    return LaneX(SqrtX(SquaredLength(VectorSub(a, b))));
}

static inline void SetBest(void *plo, int jtbs, const V_19B110 &posAim, const V_19B110 &vAim, float g, void **pplo, int *pjtbs, V_19B110 *ppos, V_19B110 *pv, float *pg)
{
    *pjtbs = jtbs; *pplo = plo; *ppos = posAim; *pv = vAim; *pg = GMin(*pg, g);
}

extern "C" void JtbsChooseJtLanding(JMP_19B110 *pjmp, void *ploForce)
{
    V_19B110 posJt;
    V_19B110 vJt;
    V_19B110 posAim;
    V_19B110 posAimBest;
    V_19B110 vAim;
    V_19B110 vAimBest;
    TRI_19B110 triBest;
    V_19B110 vLaunch;
    V_19B110 posTarget;
    float dt;
    float g;
    float sJump = 0.0f;
    float uJump = sJump;
    void *pobjBest = 0;
    int jtbsBest = -1;
    posJt.q = PosLoWorld(pjmp->pjt);
    {
        JT_19B110 *pjt = pjmp->pjt;
        vJt.q = pjt->vt->fn((char *)pjt + pjt->vt->delta);
    }
    unsigned grfTarget = pjmp->pjt->grfTarget;
    memset(&triBest, 0, sizeof(triBest));
    float gBest = ploForce ? -3.402823466e+38f : 3.402823466e+38f;
    vLaunch.q = GetJmpLaunchVelocity(pjmp, 4);
    float dtBest = 0.0f;

    if (FIsBasicDerivedFrom(pjmp->pjt, 0x35)) {
        for (SPOT_19B110 *pobj = B_003E13D8; pobj; pobj = pobj->next) {
            if (!(pobj->grf & grfTarget))
                continue;
            pobj->GetIndicatorPos(pjmp->pjt, &posTarget.q, 0, 0.0f);
            if (pobj != ploForce && posJt.f[2] - posTarget.f[2] > pobj->dzMax)
                continue;
            MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(pjmp, vLaunch.q, pobj, posTarget.q, g_2a2dd0,
                                                                 &dt, &g, &posAim.q, &vAim.q);
            vAim.f[2] = vLaunch.f[2] + dt * pjmp->pjt->pphys->grav.f[2];
            if (pobj != ploForce) {
                if (g >= D_002BF8E0)
                    continue;
                g = GAdjustJtLandingScore(pjmp, pobj, g, D_002BF8E4);
                if (gBest <= g)
                    continue;
                if (FFindJtObstruction(pjmp, dt, FFilterOxa, pjmp->pjt->poxa, posJt.q, vLaunch.q, posAim.q, vAim.q, 0))
                    continue;
            }
            SetBest(pobj, 9, posAim, vAim, g, &pobjBest, &jtbsBest, &posAimBest, &vAimBest, &gBest);
            dtBest = dt;
        }

        for (CRV_19B110 *pobj = B_003E13CC; pobj; pobj = pobj->next) {
            MJR_19B110 mjr;
            V_19B110 vRail;
            float uKnotBest;
            float uRail;
            if (!(pobj->grf & grfTarget))
                continue;
            if (pobj != ploForce) {
                FindCrvClosestPointAll(pobj, *pjmp->pjt->pposSearch, 0, &posTarget.q, 0, 0, 0);
                if (posJt.f[2] - posTarget.f[2] > pobj->dzMax)
                    continue;
            }
            mjr.pattach = pjmp->pjt->attach;
            mjr.pjmp = pjmp->pjt->jmp;
            mjr.vLaunch = vLaunch.q;
            mjr.pobj = pobj;
            bevy_player_p5_target_1e7410(pobj, (void *)GMeasureJumpRail__FP3MJRf, &mjr, 0, 0, &uKnotBest, 0);
            float uKnot = uKnotBest;
            float uFirst = bevy_player_p5_target_1e77e8(pobj);
            float uLow = UFromCrvS(pobj, 50.0f);
            float uHigh = UFromCrvS(pobj, SMaxCrv(pobj) - 50.0f);
            MinimizeRange(GMeasureJumpRail__FP3MJRf, &mjr, uKnot, uFirst, uLow, uHigh, &uRail, &g);
            if (pobj != ploForce) {
                if (g >= D_002BF8E0)
                    continue;
                g = GAdjustJtLandingScore(pjmp, pobj, g, D_002BF8E8);
                if (gBest <= g)
                    continue;
            }
            GetAttachRopeSlide(mjr.pattach, pobj, uRail, &posTarget.q, &vRail.q);
            MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(pjmp, vLaunch.q, pobj, posTarget.q,
                                                                 vRail.q, &dt, 0, &posAim.q, &vAim.q);
            vAim.f[2] = vLaunch.f[2] + dt * pjmp->pjt->pphys->grav.f[2];
            if (pobj != ploForce &&
                FFindJtObstruction(pjmp, dt, FFilterOxa, pjmp->pjt->poxa, posJt.q, vLaunch.q, posAim.q, vAim.q, 0))
                continue;
            pobjBest = pobj;
            gBest = GMin(gBest, g);
            jtbsBest = 10;
            posAimBest = posAim;
            vAimBest = vAim;
            uJump = uRail;
            dtBest = dt;
            sJump = SFromCrvU(pobjBest, uJump);
        }

        for (OBJ_19B110 *pobj = B_003E13B4; pobj; pobj = pobj->next) {
            MJT_19B110 mjt;
            if (pobj != ploForce) {
                if (ploForce)
                    continue;
                if ((pobj->flags & 1) == 0)
                    continue;
                if (!FIsBasicDerivedFrom(pobj, 0x13))
                    continue;
            }
            if (!(pobj->grf & grfTarget))
                continue;
            QW vTarget = PosLoWorld(pobj);
            posTarget.q = vTarget;
            if (pobj != ploForce) {
                if (posJt.f[2] - posTarget.f[2] > pobj->dzMax)
                    continue;
                if (DistSq_19B110(vTarget, posJt.q) > 1000000.0f)
                    continue;
            }
            mjt.pos = g_2a2dd0;
            mjt.pjmp = pjmp;
            mjt.pobj = pobj;
            MinimizeRange(GMeasureJumpTargetTime, &mjt, 0.5f, 0.25f, 0.25f, 3.0f, &dt, &g);
            MeasureJtJumpToTargetAtTime(mjt.pjmp, mjt.pobj, mjt.pos, dt, 0, &posAim.q, &vAim.q);
            if (pobj != ploForce) {
                if (g >= D_002BF8E0)
                    continue;
                g = GAdjustJtLandingScore(pjmp, pobj, g, D_002BF8EC);
                if (gBest <= g)
                    continue;
                if (FFindJtObstruction(pjmp, dt, FFilterOxa, pjmp->pjt->poxa, posJt.q, vJt.q, posAim.q, vAim.q, &posTarget))
                    continue;
            }
            jtbsBest = 14;
            pobjBest = pobj;
            posAimBest.q = VAdd_19B110(posAim.q, pjmp->pjt->posOffset);
            vAimBest = vAim;
            gBest = GMin(g, gBest);
            dtBest = dt;
        }

        for (SPIRE_19B110 *pobj = B_003E142C; pobj; pobj = pobj->next) {
            TRI_19B110 tri;
            MJT_19B110 mjs;
            float gSpire;
            Spire_FindClosestPoint(pobj, posJt.q, 0, 0, &posTarget.q, 0);
            if (pobj != ploForce) {
                if (posJt.f[2] - posTarget.f[2] > pobj->dzMax)
                    continue;
                if (Dist_19B110(posTarget.q, posJt.q) > 1000.0f)
                    continue;
            }
            mjs.pos = vLaunch.q;
            mjs.pjmp = pjmp;
            mjs.pobj = pobj;
            MinimizeRange(GMeasureJumpSpire, &mjs, 1.0f, 0.25f, 0.25f, 2.0f, &dt, &gSpire);
            if (pobj != ploForce) {
                if (gSpire >= D_002BF8E0)
                    continue;
                gSpire = GAdjustJtLandingScore(pjmp, pobj, gSpire, D_002BF908);
                if (gBest <= gSpire)
                    continue;
            }
            PredictSurfaceLanding(pobj, posJt.q, vLaunch.q, pjmp->pjt->pphys->grav.q, pjmp->pjt->gravSurface, dt,
                                  &tri, &posAim.q, &vAim.q);
            if (pobj != ploForce &&
                FFindJtObstruction(pjmp, dt, FFilterOxa, pjmp->pjt->poxa, posJt.q, vJt.q, posAim.q, vAim.q, 0))
                continue;
            jtbsBest = 16;
            pobjBest = pobj;
            posAimBest.q = VAdd_19B110(posAim.q, pjmp->pjt->posOffset);
            vAimBest = vAim;
            gBest = GMin(gSpire, gBest);
            dtBest = dt;
            triBest = tri;
        }
    }

    if (FIsBasicDerivedFrom(pjmp->pjt, 0x37)) {
        MURRAY_19B110 *pmurray = g_2f7900;
        if (pmurray && pmurray->murrays == 15 && !pmurray->fCarryBusy) {
            void *apoxa[2];
            FILTER_19B110 filter;
            QW posCarry = PosLoWorld(pmurray->pcarry);
            posTarget.q = posCarry;
            MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(pjmp, vLaunch.q, g_2f7900->pcarry, posCarry, g_2a2dd0,
                                                                 &dt, &g, &posAim.q, &vAim.q);
            vAim.f[2] = vLaunch.f[2] + dt * pjmp->pjt->pphys->grav.f[2];
            if (g_2f7900->pcarry != ploForce) {
                if (g >= D_002BF8E0)
                    goto LCarryDone;
                g = GAdjustJtLandingScore(pjmp, g_2f7900, g, D_002BF904);
                if (gBest <= g)
                    goto LCarryDone;
                apoxa[0] = pjmp->pjt->poxa;
                apoxa[1] = g_2f7900->poxa;
                filter.c = 2;
                filter.apoxa = apoxa;
                if (FFindJtObstruction(pjmp, dt, func_0019B0A8, &filter, posJt.q, vLaunch.q, posAim.q, vAim.q, 0))
                    goto LCarryDone;
            }
            posAimBest = posAim;
            jtbsBest = 18;
            vAimBest = vAim;
            pobjBest = g_2f7900->pcarry;
            dtBest = dt;
            gBest = GMin(gBest, g);
        }
    }
LCarryDone:

    for (CRV_19B110 *pobj = B_003E13C0; pobj; pobj = pobj->next) {
        MJP_19B110 mjp;
        MJT_19B110 mjt;
        float sPipeNear;
        float sPipeBest;
        float gPipe;
        if (!(pobj->grf & pjmp->pjt->grfTarget))
            continue;
        FindCrvClosestPointAll(pobj, posJt.q, 0, &posTarget.q, 0, 0, &sPipeNear);
        if (pobj != ploForce) {
            if (posJt.f[2] - posTarget.f[2] > pobj->dzMax)
                continue;
            if (Dist_19B110(posTarget.q, posJt.q) > 1000.0f)
                continue;
        }
        float sPipe = sPipeNear;
        mjp.pjmp = pjmp;
        mjp.pobj = pobj;
        MinimizeRange(GMeasureJumpPipe, &mjp, sPipe, 100.0f, 50.0f, SMaxCrv(pobj) - 50.0f, &sPipeBest, &gPipe);
        if (pobj != ploForce) {
            if (D_002BF8E0 <= gPipe)
                continue;
            gPipe = GAdjustJtLandingScore(pjmp, pobj, gPipe, D_002BF8F0);
            if (gBest <= gPipe)
                continue;
        }
        mjt.pjmp = pjmp;
        mjt.pobj = pobj;
        GetPathPosFromS(sPipeBest, pobj, &posTarget.q, 0);
        mjt.pos = ConvertAloPos(0, pobj, posTarget.q);
        MinimizeRange(GMeasureJumpTargetTime, &mjt, 0.5f, 0.25f, 0.25f, 3.0f, &dt, 0);
        MeasureJtJumpToTargetAtTime(mjt.pjmp, mjt.pobj, mjt.pos, dt, 0, &posAim.q, &vAim.q);
        if (pobj != ploForce &&
            FFindJtObstruction(pjmp, dt, FFilterOxa, pjmp->pjt->poxa, posJt.q, vJt.q, posAim.q, vAim.q, &posTarget))
            continue;
        jtbsBest = 15;
        pobjBest = pobj;
        posAimBest.q = VAdd_19B110(posAim.q, pjmp->pjt->posOffset);
        vAimBest = vAim;
        gBest = GMin(gPipe, gBest);
        dtBest = dt;
        sJump = sPipeBest;
    }

    for (SPOT_19B110 *pobj = B_003E13FC; pobj; pobj = pobj->next) {
        MJT_19B110 mjt;
        V_19B110 offset;
        V_19B110 vTargetHpnt;
        float radHpnt;
        if (!(pobj->grf & grfTarget))
            continue;
        QW vTarget = PosLoWorld(pobj);
        posTarget.q = vTarget;
        if (posJt.f[2] - posTarget.f[2] > pobj->dzMax)
            continue;
        offset.q = VSub_19B110(posJt.q, vTarget);
        mjt.pos = vJt.q;
        mjt.pjmp = pjmp;
        mjt.pobj = pobj;
        MinimizeRange(GMeasureJumpHpnt, &mjt, atan2f(offset.f[1], offset.f[0]) * pobj->scale, D_002BF914, -3.402823466e+38f, 3.402823466e+38f,
                      &radHpnt, &g);
        g = g * D_002BF90C;
        if (pobj != ploForce) {
            if (g >= D_002BF8E0)
                continue;
            g = GAdjustJtLandingScore(pjmp, pobj, g, D_002BF8F8);
            if (gBest <= g)
                continue;
        }
        pobj->GetIndicatorPos(pjmp->pjt, &vTargetHpnt.q, 0, radHpnt);
        MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(pjmp, vJt.q, pobj, vTargetHpnt.q, g_2a2dd0,
                                                             &dt, 0, &posAim.q, &vAim.q);
        vAim.f[2] = vJt.f[2] + dt * pjmp->pjt->pphys->grav.f[2];
        if (pobj != ploForce &&
            FFindJtObstruction(pjmp, dt, FFilterOxa, pjmp->pjt->poxa, posJt.q, vJt.q, posAim.q, vAim.q, 0))
            continue;
        jtbsBest = 12;
        pobjBest = pobj;
        posAimBest = posAim;
        vAimBest = vAim;
        gBest = GMin(g, gBest);
        dtBest = dt;
        sJump = radHpnt;
    }

    for (CRV_19B110 *pobj = B_003E13F0; pobj; pobj = pobj->next) {
        MJT_19B110 mjt;
        V_19B110 vTargetHshape;
        float sHshapeNear;
        float sHshapeBest;
        if (!(pobj->grf & grfTarget))
            continue;
        FindCrvClosestPointAll(pobj, posJt.q, 0, &posTarget.q, 0, 0, &sHshapeNear);
        if (posJt.f[2] - posTarget.f[2] > pobj->dzMax)
            continue;
        float sHshape = sHshapeNear;
        mjt.pos = vJt.q;
        mjt.pjmp = pjmp;
        mjt.pobj = pobj;
        MinimizeRange(GMeasureJumpToHshape, &mjt, sHshape, D_002BF918, 30.0f, SMaxCrv(pobj) - 30.0f, &sHshapeBest, &g);
        g = g * D_002BF90C;
        if (pobj != ploForce) {
            if (g >= D_002BF8E0)
                continue;
            g = GAdjustJtLandingScore(pjmp, pobj, g, D_002BF8F4);
            if (gBest <= g)
                continue;
        }
        pobj->GetIndicatorPos(pjmp->pjt, &vTargetHshape.q, 0, sHshapeBest);
        MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(pjmp, vJt.q, pobj, vTargetHshape.q, g_2a2dd0,
                                                             &dt, 0, &posAim.q, &vAim.q);
        vAim.f[2] = vJt.f[2] + dt * pjmp->pjt->pphys->grav.f[2];
        if (pobj != ploForce &&
            FFindJtObstruction(pjmp, dt, FFilterOxa, pjmp->pjt->poxa, posJt.q, vJt.q, posAim.q, vAim.q, 0))
            continue;
        jtbsBest = 11;
        pobjBest = pobj;
        posAimBest = posAim;
        vAimBest = vAim;
        gBest = GMin(g, gBest);
        dtBest = dt;
        sJump = sHshapeBest;
    }

    for (SPOT_19B110 *pobj = B_003E1408; pobj; pobj = pobj->next) {
        if (!(pobj->grf & grfTarget))
            continue;
        pobj->GetIndicatorPos(pjmp->pjt, &posTarget.q, 0, 0.0f);
        if (pobj != ploForce && posJt.f[2] - posTarget.f[2] > pobj->dzMax)
            continue;
        MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(pjmp, vJt.q, pobj, posTarget.q, g_2a2dd0,
                                                             &dt, &g, &posAim.q, &vAim.q);
        vAim.f[2] = vJt.f[2] + dt * pjmp->pjt->pphys->grav.f[2];
        if (pobj != ploForce) {
            if (g >= D_002BF8E0)
                continue;
            g = GAdjustJtLandingScore(pjmp, pobj, g, D_002BF8FC);
            if (gBest <= g)
                continue;
            if (FFindJtObstruction(pjmp, dt, FFilterOxa, pjmp->pjt->poxa, posJt.q, vJt.q, posAim.q, vAim.q, 0))
                continue;
        }
        SetBest(pobj, 13, posAim, vAim, g, &pobjBest, &jtbsBest, &posAimBest, &vAimBest, &gBest);
            dtBest = dt;
    }

    if (jtbsBest != -1) {
        JTS_19B110 *pjts = pjmp->pjt->pjts;
        pjts->tLand = g_2dded0 + dtBest;
        pjts->posAim = VSub_19B110(posAimBest.q, pjmp->pjt->posOffset);
        pjts->vAim = vAimBest.q;
        pjmp->u = uJump;
        pjmp->s = sJump;
        SetJmpBodyState(pjmp, jtbsBest, pobjBest);
    }
}
