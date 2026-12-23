// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "clq.h"
#include "dprize.h"
#include "geom.h"
#include "link.h"
#include "pathzone.h"
#include "phys.h"
#include "po.h"
#include "ps2inline.h"
#include "sw.h"
#include "vu0inline.h"
#include "vectorops.h"

union VU_LANES { QW q; VECTOR v; };
extern "C" {
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
PO *PpoSwFocusBase(SW *);
PATHZONE *PpathzoneFindPos(QW, int);
int FFindPathzoneClosestPoint(PATHZONE *, QW, QW *, int);
int FClipEdgeToPathzone(PATHZONE *, QW, QW, int);
QW PosLoWorld(LO *);
int FFilterDprizeObjects(void *, GEOM *);
void bevy_camera_follow_push_out(SW *, QW, QW, int (*)(void *, GEOM *), void *, int *, GEOM ***);
float GRandInRange(float, float);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
float DtSolveJumpLaunch(QW, QW, float, float, float, float);
float RadNormalize__Ff(float);
extern SW B_003DD490;
extern QW D_002C0D60;
extern float D_FLT_002C0D70;
extern float D_FLT_002C0E80;
extern float D_FLT_002C0E84;
extern float D_FLT_002C0E88;
extern float D_FLT_002C0E8C;
extern float D_FLT_002C0E90;
extern float D_FLT_002C0E94;
extern CLQ D_FLT_002C0EA0;
extern LM D_FLT_002C0EB0;
extern float D_FLT_002C0EB8;
extern float D_FLT_002C0EBC;
extern float D_FLT_002C0EC0;
extern float D_FLT_002C0EC4;
extern QW RO_002A2DE0;
extern QW g_2a2da0;
extern QW g_2a2dc0;
}
void func_001C6BD0(DPRIZE *, QW, QW, float, float);
int func_001C6CE8(SW *, int, int, DPRIZE **);
int func_001C6DE8(QW, float, float, float, int, GEOM **, QW *);

struct CStackFrame {
    char unknown_0x0[0x10];
    CStackFrame() { CStackFrame_Construct(this); }
    ~CStackFrame() { CStackFrame_Destructor(this, 2); }
};

static inline void *PvAllocStack(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return PvAllocStackImpl__Fi(&req);
}

static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

static inline float GEvaluateClq(CLQ *pclq, float u)
{
    return pclq->g0 + u * (pclq->g1 + u * pclq->g2);
}

/* The unit vector along `v`, or `fallback` when `v` is too short to have a direction */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW magnitude = SqrtX(SquaredLength(v));
    if (LaneX(magnitude) < 0.0001f)
        magnitude = fallback;
    else
        magnitude = ScaleByReciprocalX(v, magnitude);
    return magnitude;
}

/* `pos` moved by lane x of `scale` along `v`, or along `fallback` when `v` is too short to have a direction */
static inline QW MoveAlongX(QW pos, QW v, QW fallback, QW scale)
{
    VectorHolder start;
    start = HolderOf(pos);
    return ScaleAddX(start.m_q, NormalizeOr(v, fallback), scale);
}

/* the same with the length as a float */
static inline QW MoveAlong(QW pos, QW v, QW fallback, float length)
{
    VU_LANES scale;
    scale.q = VectorFromFloat(length);
    return MoveAlongX(pos, v, fallback, scale.q);
}

/* the pathzone an object's physics link it to */
static inline PATHZONE *PpathzoneOfSo(SO *pso)
{
    LINK *plink = pso->pphys != 0 ? pso->pphys->plink : 0;
    return plink != 0 ? plink->zone : 0;
}

/* drops `cprize` prizes of class `cid` around the player's side of `pos`: each is launched from there to a spot on a widening spiral that the
   pathzone and the ground allow; what finds no spot in fifty tries is hidden again */
extern "C" void CpdprizeAttractSwDprizes(SW *psw, int cid, QW pos, SO *psoSource, int cprize)
{
    VU_LANES posStart;
    VU_LANES posZone;
    if (!func_001C6DE8(pos, 0.0f, 300.0f, -3.402823466e+38f, 0, 0, &posStart.q))
        return;
    PATHZONE *ppathzone = 0;
    PO *ppo = PpoSwFocusBase(psw);
    if (ppo != 0)
        ppathzone = PpathzoneOfSo(ppo);
    if (ppathzone == 0)
        ppathzone = PpathzoneFindPos(posStart.q, 1);
    if (FFindPathzoneClosestPoint(ppathzone, posStart.q, &posZone.q, 1)) {
        posZone.v.z = posStart.v.z;
    } else {
        QW posFocus = PosLoWorld(ppo);
        if (!FFindPathzoneClosestPoint(ppathzone, posFocus, &posZone.q, 1))
            return;
        posZone.v.z = LaneZInGeneralRegister(posFocus);
    }
    int fFar = LaneX(SqrtX(SquaredLengthXy(VectorSub(posStart.q, posZone.q)))) > D_FLT_002C0E80;
    if (fFar)
        return;
    if (!func_001C6DE8(posZone.q, -250.0f, 1500.0f, -3.402823466e+38f, 0, 0, &posZone.q))
        return;

    CStackFrame frame;
    DPRIZE **apdprize = (DPRIZE **)PvAllocStack(cprize * sizeof(DPRIZE *));
    int cpdprize = func_001C6CE8(psw, cid, cprize, apdprize);
    if (cpdprize == 0)
        return;

    int cgeom;
    GEOM **apgeom;
    VU_LANES posMin;
    VU_LANES posMax;
    posMin.q = ScaleAddX(posZone.q, RO_002A2DE0, VectorHolderFromFloat(-D_FLT_002C0E84).m_q);
    posMax.q = ScaleAddX(posZone.q, RO_002A2DE0, VectorHolderFromFloat(D_FLT_002C0E84).m_q);
    bevy_camera_follow_push_out(&B_003DD490, posMin.q, posMax.q, FFilterDprizeObjects, 0, &cgeom, &apgeom);
    int ipdprize = 0;
    float rad = GRandInRange(-3.1415927f, 3.1415927f);
    float radius = D_FLT_002C0E8C;
    for (int itry = 0; itry < 50 && ipdprize < cpdprize; itry++) {
        float reach = GLimitLm(&D_FLT_002C0EB0, GEvaluateClq(&D_FLT_002C0EA0, itry * 0.02f));
        QW posCenter = posZone.q;
        QW posNear = VectorAdd(posCenter, SetVectorCylind__FP6VECTORfff(rad, radius, 0.0f));
        QW delta = VectorSub(posNear, posStart.q);
        QW flat = VectorSub(delta, VectorScaleX(g_2a2dc0, DotProduct(delta, g_2a2dc0)));
        QW posFar = MoveAlong(posNear, flat, g_2a2da0, reach);
        int fClear = !FClipEdgeToPathzone(ppathzone, posZone.q, posNear, 0) && !FClipEdgeToPathzone(ppathzone, posNear, posFar, 0);
        VU_LANES posGround;
        if (fClear && func_001C6DE8(posNear, -300.0f, 300.0f, 0.7f, cgeom, apgeom, &posGround.q)) {
            QW posLand = ScaleAddX(posGround.q, g_2a2dc0, VectorHolderFromFloat(apdprize[ipdprize]->field_0x1D8 - 1.0f).m_q);
            float dt = DtSolveJumpLaunch(VectorSub(posLand, posStart.q), D_002C0D60, D_FLT_002C0EB8, D_FLT_002C0EBC, D_FLT_002C0EC0, D_FLT_002C0EC0);
            dt += ipdprize * D_FLT_002C0EC4;
            QW velocity = BlendX(VectorHolderFromFloat(1.0f / dt).m_q, VectorSub(posLand, posStart.q), VectorHolderFromFloat(dt * -0.5f).m_q, D_002C0D60);
            DPRIZE *pdprize = apdprize[ipdprize++];
            func_001C6BD0(pdprize, posStart.q, velocity, ipdprize * D_FLT_002C0D70, 3.402823466e+38f);
        }
        rad = RadNormalize__Ff(rad + D_FLT_002C0E94);
        radius += D_FLT_002C0E90;
        if (D_FLT_002C0E84 < radius)
            radius -= D_FLT_002C0E84 - D_FLT_002C0E88;
    }
    for (; ipdprize < cpdprize; ipdprize++)
        apdprize[ipdprize]->SetDprizes(2);
}
