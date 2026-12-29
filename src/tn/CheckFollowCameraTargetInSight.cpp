// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "so.h"
#include "cm.h"
#include "sw.h"
#include "matrix3q.h"
#include "tn.h"
#include "clock.h"
#include "vectorquad.h"
void SetResetFlag(CM *pcm);

#define PAD_SELECT_SCENE 2        // a bit of g_grfPadSelect: a scene has the controller
#define SIGHT_POINTS 5
#define SHORTEST_LENGTH 0.0001f
#define DESTROY_STACK_FRAME 2     // CStackFrame_Destructor's flag for an object on the stack

struct CSTACKFRAME { int unknown_0x0; };

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
s32 CStackFrame_Construct(CSTACKFRAME *frame);
void CStackFrame_Destructor(CSTACKFRAME *, int);
void bevy_camera_follow_push_out(SW *, QW, QW, void *, void *, int *, SO ***);
QW ConvertCmScreenToWorld(CM *, QW);
int FFindCmClearInterval(int, SO **, QW, QW, float *, float *, float);

extern "C" int func_0014F030(void* unused, struct BSPHOLDER* holder);
extern int g_grfPadSelect;     // the pad select flags
extern int g_fCameraNoSightCut;     // set: no cuts at all
extern float D_FLT_002C4110; // how long after the last clear sight the next look is taken
extern float D_FLT_002C4114; // how long without sight before the camera cuts
extern QW g_adposCameraSightProbe[];      // the points about the focus that are looked for
extern SW g_sw;
extern QW g_2a2dc0;
extern QW g_2a2da0;
}

static inline QW NormalizeOrDefault(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < SHORTEST_LENGTH)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

// Cuts the camera to a new place once the focus has been out of sight for too long: none of five points about it can be seen from the
// near plane past the objects in between.
extern "C" void CheckFollowCameraTargetInSight(CPTN *pcptn)
{
    SO *pso = (SO *)pcptn->active;
    if (g_grfPadSelect & PAD_SELECT_SCENE) {
        pcptn->tClear = g_2dded0.t;
    } else if ((pcptn->ptn == 0 || pcptn->ptn->fNoSightCut == 0) && g_fCameraNoSightCut == 0) {
        if (g_2dded0.t - pcptn->tClear < D_FLT_002C4110)
            return;
        QW *ppos = (QW *)&g_cm; // steered: one pointer local holds the camera address, later the points; keeps both in $s0; honest best 3
        if (((CM *)ppos)->fCut)
            return;
        VECTORQUAD boxMin;
        VECTORQUAD boxMax;
        VECTORQUAD screen;
        VECTOR apos[SIGHT_POINTS];
        MATRIX3Q basis;
        CSTACKFRAME frame;
        int cpso;
        SO **apso;
        float uTo;
        QW *pposFirst = (QW *)&g_2a2dc0; // steered: pointer local for the constant, reused below; honest best 3
        QW up = *pposFirst;
        boxMin.q = boxMax.q = ((CM *)ppos)->mat.row[3];
        basis.row[2] = up;
        pposFirst = (QW *)apos; // steered: dead store, gives the points address an early equivalent so the set before the constructor is rematerialised; honest best 3
        QW toTarget = VectorSub(PosLoWorld(pso), ((CM *)ppos)->mat.row[3]);
        QW cross = CrossProduct(up, toTarget);
        QW side = NormalizeOrDefault(cross, g_2a2da0);
        QW forward = CrossProduct(basis.row[2], side);
        basis.row[1] = side;
        basis.row[0] = forward;
        unsigned int i;
        for (i = 0; i < SIGHT_POINTS; i++) {
            QW point = VectorAdd(PosLoWorld(pso), TransformVector(g_adposCameraSightProbe[i], basis.row[0], basis.row[1], basis.row[2]));
            boxMin.q = VectorMiniXyz(boxMin.q, point);
            boxMax.q = VectorMaxXyz(boxMin.q, point);
            ((QW *)apos)[i] = point;
        }
        ppos = (QW *)apos;
        CStackFrame_Construct(&frame);
        bevy_camera_follow_push_out(&g_sw, boxMin.q, boxMax.q, (void *)func_0014F030, 0, &cpso, &apso);
        QW *pposCur;
        for (i = 0, pposCur = ppos; i < SIGHT_POINTS; i++, pposCur++) {
            QW pos = *pposCur;
            screen.q = ConvertCmWorldToScreen(&g_cm, pos);
            screen.v.z = g_cm.sNearClip;
            screen.q = ConvertCmScreenToWorld(&g_cm, screen.q);
            if (FFindCmClearInterval(cpso, apso, *pposCur, screen.q, 0, &uTo, 0.0f) && uTo >= 1.0f) {
                pcptn->tClear = g_2dded0.t;
                break;
            }
        }
        if (D_FLT_002C4114 < g_2dded0.t - pcptn->tClear)
            SetResetFlag(&g_cm);
        CStackFrame_Destructor(&frame, DESTROY_STACK_FRAME);
    }
}
