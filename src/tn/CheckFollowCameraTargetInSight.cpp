// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "so.h"
#include "cm.h"
#include "sw.h"
#include "matrix3q.h"

#define PAD_SELECT_SCENE 2        // a bit of B_002DFBC4: a scene has the controller
#define SIGHT_POINTS 5
#define SHORTEST_LENGTH 0.0001f
#define DESTROY_STACK_FRAME 2     // CStackFrame_Destructor's flag for an object on the stack

/* the word of TN's unknown_0x184 (tn.h) that this function reads */
struct TNVIEW {
    u8 unknown_0x0[0x18C];
    /* 0x18C */ s32 fNoSightCut; /* set: the camera never cuts for want of sight in this tunnel */
};

/* the words of CPTN (cplcy.h) that this function uses */
struct SQUISHCUT {
    /* 0x00 */ SO *pso;
    u8 unknown_0x4[0xC];
    /* 0x10 */ TNVIEW *ptn;
    u8 unknown_0x14[0x6C];
    /* 0x80 */ float tClear; /* the last time the focus was in sight */
};
union QUADVECTOR { QW q; float f[4]; };
struct CSTACKFRAME { int unknown_0x0; };

extern "C" {
QW PosLoWorld(SO *);
void *CStackFrame_Construct(CSTACKFRAME *);
void CStackFrame_Destructor(CSTACKFRAME *, int);
void bevy_camera_follow_push_out(SW *, QW, QW, void *, void *, int *, SO ***);
QW ConvertCmWorldToScreen(CM *, QW);
QW ConvertCmScreenToWorld(CM *, QW);
int FFindCmClearInterval(int, SO **, QW, QW, float *, float *, float);
void SetResetFlag__FP2CM(CM *);
int func_0014F030(void);
extern int B_002DFBC4;     // the pad select flags
extern float g_2dded0;
extern int D_002C4118;     // set: no cuts at all
extern float D_FLT_002C4110; // how long after the last clear sight the next look is taken
extern float D_FLT_002C4114; // how long without sight before the camera cuts
extern QW D_002C4290[];      // the points about the focus that are looked for
extern SW B_003DD490;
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
extern "C" void CheckFollowCameraTargetInSight(SQUISHCUT *pcut)
{
    SO *pso = pcut->pso;
    if (B_002DFBC4 & PAD_SELECT_SCENE) {
        pcut->tClear = g_2dded0;
    } else if ((pcut->ptn == 0 || pcut->ptn->fNoSightCut == 0) && D_002C4118 == 0) {
        if (g_2dded0 - pcut->tClear < D_FLT_002C4110)
            return;
        QW *ppos = (QW *)&B_002DDF40; // steered: one pointer local holds the camera address, later the points; keeps both in $s0; honest best 3
        if (((CM *)ppos)->fCut)
            return;
        QUADVECTOR boxMin;
        QUADVECTOR boxMax;
        QUADVECTOR screen;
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
            QW point = VectorAdd(PosLoWorld(pso), TransformVector(D_002C4290[i], basis.row[0], basis.row[1], basis.row[2]));
            boxMin.q = VectorMiniXyz(boxMin.q, point);
            boxMax.q = VectorMaxXyz(boxMin.q, point);
            ((QW *)apos)[i] = point;
        }
        ppos = (QW *)apos;
        CStackFrame_Construct(&frame);
        bevy_camera_follow_push_out(&B_003DD490, boxMin.q, boxMax.q, (void *)func_0014F030, 0, &cpso, &apso);
        QW *pposCur;
        for (i = 0, pposCur = ppos; i < SIGHT_POINTS; i++, pposCur++) {
            QW pos = *pposCur;
            screen.q = ConvertCmWorldToScreen(&B_002DDF40, pos);
            screen.f[2] = B_002DDF40.sNearClip;
            screen.q = ConvertCmScreenToWorld(&B_002DDF40, screen.q);
            if (FFindCmClearInterval(cpso, apso, *pposCur, screen.q, 0, &uTo, 0.0f) && 1.0f <= uTo) {
                pcut->tClear = g_2dded0;
                break;
            }
        }
        if (D_FLT_002C4114 < g_2dded0 - pcut->tClear)
            SetResetFlag__FP2CM(&B_002DDF40);
        CStackFrame_Destructor(&frame, DESTROY_STACK_FRAME);
    }
}
