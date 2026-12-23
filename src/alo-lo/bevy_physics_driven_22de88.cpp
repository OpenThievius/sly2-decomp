// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "alo.h"
#include "xf.h"
#include "sw.h"
#include "clock.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vu0class.h"
#include "microprograms.h"
#include "vectorops.h"

/* a smoothing block: the fast speed, the slow speed and the time between them */
struct SMP {
    f32 svFast, svSlow, dtFast;
};

struct XFMIRROR;

/* a value on the stack, passed by address and read as one quadword */
union GOALVECTOR { QW q; VECTOR v; s32 word[4]; };

void SetXfKind(ALO *, XF *, int);

extern "C" {
extern SW B_003DD490;
extern QW g_2a2dd0; /* the zero vector */
extern QW g_2a2da0; /* the x axis */
extern SMP D_002C45F0;
extern float D_002C45FC;
extern SMP D_002C4600;
extern SMP D_002C4610;
extern float D_002C461C;
extern float D_002C4620;
extern float D_002C4624;
extern float D_002C4628;
extern float D_002C462C;
extern float D_002C4630;

void RefreshXfActSegment(ALO *, XF *);
int FFloatsNear__Ffff(float, float, float);
float RadNormalize__Ff(float);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
QW GetXfDofValue(XF *, XF *);
MATRIX4 BuildXfLocalMatrix(XF *, QW);
QW ConvertDeulToW__FP6VECTORN20(QW deul, QW rate);
QW DecomposeRotateMatrixEuler(QW *);
MATRIX3Q LoadRotateMatrix(QW);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
MATRIX3Q MatMulMatTransMat(const MATRIX3Q &, const MATRIX3Q &);
void NormalizeRotateMatrix3__FP7MATRIX3(MATRIX3Q *);
void DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(MATRIX3Q *, float *, QW *);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
VECTOR *__as__6VECTORG9VU_VECTOR(VECTOR *, QW);
void SolveIkLimb(ALO *, XF *);
void UpdateXfMirror(ALO *, XFMIRROR *);
void UpdateXfSegNode(ALO *, XF *);
void func_0022FA20(ALO *);
}

static inline int Bump(SW *psw) { int next = psw->generation + 1; psw->generation = next; return next; }

static inline int Near(float a, float b) { return FFloatsNear__Ffff(a, b, 0.0001f); }
static inline int Near3(QW p, QW q)
{
    return Near(LaneX(p), LaneX(q)) && Near(LaneYInGeneralRegister(p), LaneYInGeneralRegister(q)) &&
           Near(LaneZInGeneralRegister(p), LaneZInGeneralRegister(q));
}

/* a scale on the stack, passed by address or read as one quadword (AccelSoTowardMatSmooth's) */
union VU_SCALE { QW q; VECTOR v; };
static inline QW Scale(float value)
{
    VU_SCALE scale;
    scale.q = VectorFromFloat(value);
    return scale.q;
}

/* base + scale * offset, the operands in that order (FBounceRip's helper of the same name) */
static inline QW AddScaled(QW base, QW scale, QW offset) { return ScaleAddX(base, offset, scale); }
static inline QW ScaleVector(QW scale, QW vector) { return VectorScaleX(vector, scale); }

static inline MATRIX3Q &RotationOf(MATRIX4 &mat) { return *(MATRIX3Q *)&mat; }

/* the rotation part of a transform matrix, its w column cleared */
static inline void SetRotation(MATRIX4 &mat, const MATRIX3Q &rotation)
{
    RotationOf(mat) = rotation;
    mat.mat[2][3] = 0.0f;
    mat.mat[1][3] = 0.0f;
    mat.mat[0][3] = 0.0f;
}

static inline void SetPosition(MATRIX4 &mat, QW pos)
{
    __as__6VECTORG9VU_VECTOR((VECTOR *)&mat.row[3], pos);
    mat.mat[3][3] = 1.0f;
}

/* where the act wants the transform now, by the kind of its segment */
static inline QW GoalOf(XF *pxf)
{
    QW goal;
    switch (pxf->sub) {
    case 0:
        goal = GetXfDofValue(pxf, pxf);
        break;
    case 1: {
        GOALVECTOR value;
        float start = pxf->tMin;
        EvaluateBezierPos__FfffP6VECTORN63(pxf->tMax - start, *pxf->ptMin - start, *pxf->ptMax,
            pxf->posGoal, pxf->velGoal, pxf->field_0xE0, pxf->accelQ, &value.q, 0, 0);
        goal = value.q;
        break;
    }
    case 2:
    case 3:
    case 4:
        goal = pxf->posGoal;
        break;
    case 5:
        goal = DecomposeRotateMatrixEuler(&pxf->posGoal);
        break;
    default:
        goal = g_2a2dd0;
        break;
    }
    return goal;
}

/* how fast that goal moves */
static inline QW GoalVelocityOf(XF *pxf)
{
    QW rate;
    switch (pxf->sub) {
    case 3:
    case 4:
        rate = pxf->velGoal;
        break;
    case 1: {
        GOALVECTOR value;
        float start = pxf->tMin;
        EvaluateBezierPos__FfffP6VECTORN63(pxf->tMax - start, *pxf->ptMin - start, *pxf->ptMax,
            pxf->posGoal, pxf->velGoal, pxf->field_0xE0, pxf->accelQ, 0, &value.q, 0);
        rate = value.q;
        break;
    }
    case 0:
    case 2:
    case 5:
    default:
        rate = g_2a2dd0;
        break;
    }
    return rate;
}

/* the goal and its velocity as vector values */
static inline VectorHolder GoalNow(XF *pxf) { return HolderOf(GoalOf(pxf)); }
static inline VectorHolder GoalVelocityNow(XF *pxf) { return HolderOf(GoalVelocityOf(pxf)); }

static inline int FMoving(QW velocityNew, XF *pxf)
{
    return !(Near3(g_2a2dd0, velocityNew) && Near3(g_2a2dd0, pxf->vel));
}

static inline void SetLimits(SMP *psmp, XF *pxf, const SMP &unit, float svGoal)
{
    psmp->svFast = pxf->limitLo * unit.svFast + __builtin_fabsf(svGoal);
    psmp->svSlow = pxf->limitLo * unit.svSlow + __builtin_fabsf(svGoal);
    psmp->dtFast = unit.dtFast;
}

static inline int MaxGeneration(int first, int second) { return first >= second ? first : second; }

/* product of two transforms, the generation brought up to the parent's while VU0 multiplies */
static inline void UpdateWorld(XF *pxf)
{
    if (pxf->pxfParent) {
        MATRIX4 world;
        const MATRIX4 &parent = pxf->pxfParent->matWorld;
        LoadProductFirst(parent.row[0], parent.row[1], parent.row[2], parent.row[3]);
        LoadProductSecond(pxf->mat.row[0], pxf->mat.row[1], pxf->mat.row[2], pxf->mat.row[3]);
        StartProduct();
        pxf->generation = MaxGeneration(pxf->pxfParent->generation, pxf->generation);
        FinishProduct(&world.row[0], &world.row[1], &world.row[2], &world.row[3]);
        pxf->matWorld = world;
    } else {
        pxf->matWorld = pxf->mat;
    }
}

static inline void ClearGrf(ALO *palo, u32 grf)
{
    u32 word = palo->grfSw;
    if ((word ^ 1) & 1)
        palo->pgrfentry->grf &= ~grf;
    else
        palo->grfSw = word & ~grf;
}

/* ProjectAloTransform: advances every transform of an object by one frame, by its kind, then its world matrix */
extern "C" void bevy_physics_driven_22de88(ALO *palo)
{
    int fRest = palo->psoParent == 0 || (palo->psoParent->pgrfentry->grf & 4) == 0;
    int ixf = 0;
    int fSnap = palo->pgrfentry->grf & 0x10;
    for (; ixf < palo->cxf; ixf++) {
        XF *pxf = &palo->axf[ixf];
        RefreshXfActSegment(palo, pxf);
        switch (pxf->kind) {
        case 0:
        case 3:
            break;
        case 1:
        case 2:
            switch (pxf->dof) {
            case 1: {
                float dt = g_2dded0.dt;
                QW velocityOld = pxf->vel;
                QW velocity = AddScaled(velocityOld, Scale(dt), pxf->accelQ);
                if (FMoving(velocity, pxf)) {
                    fRest = 0;
                    QW pos = pxf->mat.row[3];
                    SetPosition(pxf->mat, AddScaled(pos, Scale(dt * 0.5f), VectorAdd(velocity, pxf->vel)));
                    pxf->vel = velocity;
                    pxf->generation = Bump(&B_003DD490);
                } else {
                    VECTOR *pvel = (VECTOR *)&pxf->vel;
                    pvel->z = 0.0f;
                    pvel->y = 0.0f;
                    pvel->x = 0.0f;
                    if (pxf->kind != 2)
                        SetXfKind(palo, pxf, 3);
                    else
                        fRest = 0;
                }
                break;
            }
            case 6: {
                float dt = g_2dded0.dt;
                QW velocityOld = pxf->vel;
                QW velocity = AddScaled(velocityOld, Scale(dt), pxf->accelQ);
                if (FMoving(velocity, pxf)) {
                    fRest = 0;
                    MATRIX3Q rotation;
                    rotation = TransformRows3(RotationOf(pxf->mat), LoadRotateMatrix(ScaleVector(Scale(dt * 0.5f), VectorAdd(pxf->vel, velocity))));
                    NormalizeRotateMatrix3__FP7MATRIX3(&rotation);
                    SetRotation(pxf->mat, rotation);
                    pxf->vel = velocity;
                    pxf->generation = Bump(&B_003DD490);
                } else {
                    VECTOR *pvel = (VECTOR *)&pxf->vel;
                    pvel->z = 0.0f;
                    pvel->y = 0.0f;
                    pvel->x = 0.0f;
                    if (pxf->kind != 2)
                        SetXfKind(palo, pxf, 3);
                    else
                        fRest = 0;
                }
                break;
            }
            }
            break;
        case 0x14:
            if (pxf->dof == 6) {
                fRest = 0;
                float *prad = (float *)&pxf->field_0xE0;
                *prad = RadNormalize__Ff(*prad + g_2dded0.dt * *(float *)&pxf->velGoal);
                SetRotation(pxf->mat, LoadRotateMatrixRad(pxf->posGoal, *prad));
                pxf->generation = Bump(&B_003DD490);
            }
            break;
        case 4:
            pxf->mat.mat[3][0] = -pxf->pxfSource->mat.mat[3][0];
            pxf->mat.mat[3][1] = -pxf->pxfSource->mat.mat[3][1];
            pxf->mat.mat[3][2] = -pxf->pxfSource->mat.mat[3][2];
            pxf->generation = pxf->pxfSource->generation;
            break;
        case 5:
        case 6:
            if (pxf->sub == 5)
                SetRotation(pxf->mat, *(MATRIX3Q *)&pxf->posGoal);
            else {
                QW goal = GoalNow(pxf).m_q;
                pxf->mat = BuildXfLocalMatrix(pxf, goal);
            }
            pxf->generation = Bump(&B_003DD490);
            if (pxf->kind == 6 && pxf->sub == 2)
                SetXfKind(palo, pxf, 10);
            fRest = 0;
            break;
        case 0x15:
            fRest = 0;
            break;
        case 7:
        case 8:
        case 9:
        case 11:
            switch (pxf->dof) {
            case 6:
            case 7: {
                MATRIX3Q matOld;
                MATRIX3Q matDelta;
                MATRIX3Q rotation;
                VECTOR axis;
                float rad;
                float sv;
                QW velocityGoal;
                matOld = RotationOf(pxf->mat);
                if (pxf->sub == 5) {
                    SetRotation(pxf->mat, *(MATRIX3Q *)&pxf->posGoal);
                    velocityGoal = g_2a2dd0;
                } else {
                    QW goal = GoalNow(pxf).m_q;
                    QW rate = GoalVelocityOf(pxf);
                    pxf->mat = BuildXfLocalMatrix(pxf, goal);
                    velocityGoal = ConvertDeulToW__FP6VECTORN20(goal, rate);
                }
                matDelta = MatMulMatTransMat(matOld, RotationOf(pxf->mat));
                DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&matDelta, &rad, (QW *)&axis);
                float svGoal = LaneX(DotProduct(velocityGoal, *(QW *)&axis));
                SMP smp;
                if (pxf->sub == 3) {
                    smp.svFast = pxf->limitLo * D_002C45F0.svFast;
                    smp.svSlow = pxf->limitLo * D_002C45F0.svSlow;
                    smp.dtFast = D_002C45F0.dtFast;
                } else {
                    SetLimits(&smp, pxf, D_002C45F0, svGoal);
                }
                float radStep;
                if (fSnap) {
                    radStep = rad;
                } else {
                    radStep = GSmooth__FfffP3SMPPf(0.0f, rad, g_2dded0.dt, &smp, &sv);
                    switch (pxf->kind) {
                    case 11: {
                        float accelMax = pxf->limitLo * D_002C45FC;
                        QW dv = VectorSub(ScaleAddXScaleFirst(velocityGoal, *(QW *)&axis, Scale(sv - svGoal)), pxf->vel);
                        float accel = LaneX(SqrtX(SquaredLength(dv))) / g_2dded0.dt;
                        if (accelMax < accel) {
                            QW velocityOld = pxf->vel;
                            QW velocity = AddScaled(velocityOld, Scale(accelMax / accel), dv);
                            MATRIX3Q turn;
                            MATRIX3Q turned;
                            turn = LoadRotateMatrix(ScaleVector(Scale(g_2dded0.dt * 0.5f), VectorAdd(pxf->vel, velocity)));
                            turned = TransformRows3(matOld, turn);
                            NormalizeRotateMatrix3__FP7MATRIX3(&turned);
                            pxf->vel = velocity;
                            SetRotation(pxf->mat, turned);
                            goto moved;
                        }
                        break;
                    }
                    case 9: {
                        float radMin;
                        if (g_2dded0.t < pxf->tArrive)
                            radMin = rad * g_2dded0.dt / (pxf->tArrive - g_2dded0.t + g_2dded0.dt);
                        else
                            radMin = rad;
                        if (radStep < radMin) {
                            radStep = radMin;
                            sv = radStep / g_2dded0.dt;
                        }
                        break;
                    }
                    }
                }
                if (rad <= radStep) {
                    if (pxf->kind != 8) {
                        if (pxf->kind == 11) {
                            if (pxf->sub == 2)
                                SetXfKind(palo, pxf, 12);
                        } else if (pxf->sub == 1) {
                            SetXfKind(palo, pxf, 6);
                        } else if (pxf->sub == 2) {
                            SetXfKind(palo, pxf, 10);
                        }
                    }
                    pxf->vel = velocityGoal;
                } else {
                    rotation = TransformRows3(matOld, LoadRotateMatrixRad(*(QW *)&axis, radStep));
                    NormalizeRotateMatrix3__FP7MATRIX3(&rotation);
                    SetRotation(pxf->mat, rotation);
                    pxf->vel = AddScaled(velocityGoal, Scale(sv - svGoal), *(QW *)&axis);
                }
                break;
            }
            default: {
                QW goal = GoalNow(pxf).m_q;
                VectorHolder velocityGoal = GoalVelocityNow(pxf);
                QW now = GetXfDofValue(pxf, pxf);
                QW direction = VectorSub(goal, now);
                float distance = LaneX(SqrtX(SquaredLength(direction)));
                if (0.0001f < distance)
                    direction = ScaleByReciprocalX(direction, Scale(distance));
                else
                    direction = g_2a2da0;
                float svGoal = LaneXMoved(DotProduct(velocityGoal.m_q, direction));
                SMP smp;
                switch (pxf->dof) {
                case 11:
                case 12:
                    SetLimits(&smp, pxf, D_002C4610, svGoal);
                    break;
                default:
                    SetLimits(&smp, pxf, D_002C4600, svGoal);
                    break;
                }
                float step = distance;
                float sv;
                if (!fSnap) {
                    step = GSmooth__FfffP3SMPPf(0.0f, distance, g_2dded0.dt, &smp, &sv);
                    switch (pxf->kind) {
                    case 11: {
                        QW dv = ScaleAddX(velocityGoal.m_q, direction, VectorHolderFromFloat(sv - svGoal).m_q);
                        // read in place, after the loads around it, as retail does (39 words differ with pxf->vel in the call)
                        const QW &velocityNow = pxf->vel;
                        dv = VectorSub(dv, velocityNow);
                        float accel = LaneX(SqrtX(SquaredLength(dv))) / g_2dded0.dt;
                        float accelMax;
                        switch (pxf->dof) {
                        case 11:
                        case 12:
                            accelMax = pxf->limitLo * D_002C4620;
                            break;
                        default:
                            accelMax = pxf->limitLo * D_002C461C;
                            break;
                        }
                        if (accelMax < accel) {
                            QW velocityOld = pxf->vel;
                            dv = ScaleAddX(velocityOld, dv, Scale(accelMax / accel));
                            QW moved = AddScaled(now, Scale(g_2dded0.dt * 0.5f), VectorAdd(pxf->vel, dv));
                            pxf->vel = dv;
                            pxf->mat = BuildXfLocalMatrix(pxf, moved);
                            goto moved;
                        }
                        break;
                    }
                    case 9: {
                        float stepMin;
                        if (g_2dded0.t < pxf->tArrive)
                            stepMin = distance * g_2dded0.dt / (pxf->tArrive - g_2dded0.t + g_2dded0.dt);
                        else
                            stepMin = distance;
                        if (step < stepMin) {
                            step = stepMin;
                            sv = step / g_2dded0.dt;
                        }
                        break;
                    }
                    }
                }
                QW pos = AddScaled(now, Scale(step), direction);
                pxf->mat = BuildXfLocalMatrix(pxf, pos);
                if (distance <= step) {
                    if (pxf->kind != 8) {
                        if (pxf->sub == 1)
                            SetXfKind(palo, pxf, 6);
                        else if (pxf->sub == 2)
                            SetXfKind(palo, pxf, 10);
                    }
                    pxf->vel = velocityGoal.m_q;
                } else {
                    pxf->vel = AddScaled(velocityGoal.m_q, Scale(sv - svGoal), direction);
                }
                break;
            }
            }
        moved:
            fRest = 0;
            pxf->generation = Bump(&B_003DD490);
            break;
        case 13:
            SolveIkLimb(palo, pxf->pxfSource);
            break;
        case 15:
            UpdateXfMirror(palo, pxf->pxfmirror);
            break;
        case 16:
            UpdateXfSegNode(palo, pxf->pxfSource);
            break;
        case 17: {
            GOALVECTOR pos;
            GOALVECTOR velocity;
            if (pxf->tArrive <= g_2dded0.t) {
                pos.q = pxf->posGoal;
                velocity.v.z = 0.0f;
                velocity.v.y = 0.0f;
                velocity.v.x = 0.0f;
            } else {
                EvaluateBezierPos__FfffP6VECTORN63(pxf->tArrive - g_2dded0.t + g_2dded0.dt, g_2dded0.dt, 1.0f,
                    pxf->mat.row[3], pxf->vel, pxf->posGoal, pxf->velGoal, &pos.q, &velocity.q, 0);
            }
            fRest = 0;
            SetPosition(pxf->mat, pos.q);
            pxf->vel = velocity.q;
            pxf->generation = Bump(&B_003DD490);
            break;
        }
        case 18:
            switch (pxf->dof) {
            case 1: {
                QW goal = GoalNow(pxf).m_q;
                QW velocityGoal = GoalVelocityOf(pxf);
                float dt = g_2dded0.dt;
                QW velocity = pxf->vel;
                QW offset = VectorSub(goal, pxf->mat.row[3]);
                float uOffset = pxf->limitLo * D_002C4624;
                float uRate = pxf->limitHi * D_002C4628;
                QW dv = VectorSub(velocityGoal, velocity);
                QW accel = BlendX(VectorHolderFromFloat(uOffset).m_q, offset, VectorHolderFromFloat(uRate).m_q, dv);
                QW velocityNew = AddScaled(velocity, VectorHolderFromFloat(dt).m_q, accel);
                // a named condition, as in func_001EA000: retail holds its value in a register before the test
                int fSettled = pxf->sub == 2 && LaneXMoved(DotProduct(velocityNew, velocityNew)) < 25.0f && LaneXMoved(DotProduct(offset, offset)) < 4.0f;
                if (fSettled) {
                    velocityNew = VectorZero();
                    SetXfKind(palo, pxf, 0x13);
                }
                QW pos = pxf->mat.row[3];
                QW half = Scale(dt * 0.5f);
                SetPosition(pxf->mat, ScaleAddTwoX(pos, velocity, half, velocityNew, half));
                pxf->vel = velocityNew;
                break;
            }
            case 6: {
                float dt = g_2dded0.dt;
                MATRIX3Q matOld;
                MATRIX3Q matGoal;
                MATRIX3Q matDelta;
                MATRIX3Q rotation;
                VECTOR axis;
                float rad;
                QW velocityGoal;
                matOld = RotationOf(pxf->mat);
                QW velocity = pxf->vel;
                if (pxf->sub == 5) {
                    // retail forms the address of the goal first, then copies the three rows (35 words differ with a direct copy)
                    const MATRIX3Q &rotationGoal = *(const MATRIX3Q *)&pxf->posGoal;
                    matGoal = rotationGoal;
                    velocityGoal = g_2a2dd0;
                } else {
                    QW goal = GoalNow(pxf).m_q;
                    QW rate = GoalVelocityOf(pxf);
                    const MATRIX4 &mat = BuildXfLocalMatrix(pxf, goal);
                    matGoal = *(const MATRIX3Q *)&mat;
                    velocityGoal = ConvertDeulToW__FP6VECTORN20(goal, rate);
                }
                matDelta = MatMulMatTransMat(RotationOf(pxf->mat), matGoal);
                DecomposeRotateMatrixRad__FP7MATRIX3PfP6VECTOR(&matDelta, &rad, (QW *)&axis);
                float uOffset = pxf->limitLo * D_002C462C * rad;
                float uRate = pxf->limitHi * D_002C4630;
                QW dv = VectorSub(velocityGoal, velocity);
                QW normal = *(QW *)&axis;
                QW accel = BlendX(VectorHolderFromFloat(uOffset).m_q, normal, VectorHolderFromFloat(uRate).m_q, dv);
                QW velocityNew = AddScaled(velocity, VectorHolderFromFloat(dt).m_q, accel);
                // a named condition, as in func_001EA000: retail holds its value in a register before the test
                int fSettled = pxf->sub == 2 && LaneXMoved(DotProduct(velocityNew, velocityNew)) < 0.0025000002f && rad < 0.01f;
                if (fSettled) {
                    velocityNew = VectorZero();
                    SetXfKind(palo, pxf, 0x13);
                }
                QW half = Scale(dt * 0.5f);
                rotation = TransformRows3(matOld, LoadRotateMatrix(BlendX(half, velocity, half, velocityNew)));
                NormalizeRotateMatrix3__FP7MATRIX3(&rotation);
                SetRotation(pxf->mat, rotation);
                pxf->vel = velocityNew;
                break;
            }
            }
            fRest = 0;
            pxf->generation = Bump(&B_003DD490);
            break;
        }
        UpdateWorld(pxf);
    }
    if (fRest)
        ClearGrf(palo, 4);
    if (fSnap)
        ClearGrf(palo, 0x10);
    func_0022FA20(palo);
}
