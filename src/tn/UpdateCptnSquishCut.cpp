// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "so.h"
#include "cm.h"
#include "sw.h"
#include "matrix3q.h"
struct PSOHOLDER { char pad[0x18C]; int field_0x18C; };
struct SQUISHCUT { SO *pso; char field_0x4[0xC]; PSOHOLDER *pholder; char field_0x14[0x6C]; float tClear; };
union QUADVECTOR { QW q; float f[4]; };
struct CSTACKFRAME { int field_0x0; };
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
extern int B_002DFBC4;
extern float g_2dded0;
extern int D_002C4118;
extern float D_FLT_002C4110;
extern float D_FLT_002C4114;
extern QW D_002C4290[];
extern SW B_003DD490;
extern QW g_2a2dc0;
extern QW g_2a2da0;
}

static inline QW NormalizeOrDefault(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

extern "C" void UpdateCptnSquishCut(SQUISHCUT *pcut)
{
    SO *pso = pcut->pso;
    if (B_002DFBC4 & 2) {
        pcut->tClear = g_2dded0;
    } else if ((pcut->pholder == 0 || pcut->pholder->field_0x18C == 0) && D_002C4118 == 0) {
        if (g_2dded0 - pcut->tClear < D_FLT_002C4110)
            return;
        QW *ppos = (QW *)&B_002DDF40; // steered: one pointer local holds the camera address, later the points; keeps both in $s0; honest best 3
        if (((CM *)ppos)->fCut)
            return;
        QUADVECTOR boxMin;
        QUADVECTOR boxMax;
        QUADVECTOR screen;
        VECTOR apos[5];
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
        for (i = 0; i < 5; i++) {
            QW point = VectorAdd(PosLoWorld(pso), TransformVector(D_002C4290[i], basis.row[0], basis.row[1], basis.row[2]));
            boxMin.q = VectorMiniXyz(boxMin.q, point);
            boxMax.q = VectorMaxXyz(boxMin.q, point);
            ((QW *)apos)[i] = point;
    }
        ppos = (QW *)apos;
        CStackFrame_Construct(&frame);
        bevy_camera_follow_push_out(&B_003DD490, boxMin.q, boxMax.q, (void *)func_0014F030, 0, &cpso, &apso);
        QW *pposCur;
        for (i = 0, pposCur = ppos; i < 5; i++, pposCur++) {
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
        CStackFrame_Destructor(&frame, 2);
    }
}
