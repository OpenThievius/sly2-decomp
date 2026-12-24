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
void func_0014F030(void);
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
        if (B_002DDF40.fCut)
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
        boxMin.q = boxMax.q = B_002DDF40.mat.row[3];
        QW up = g_2a2dc0;
        basis.row[2] = g_2a2dc0;
        QW toTarget = VectorSub(PosLoWorld(pso), B_002DDF40.mat.row[3]);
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
        CStackFrame_Construct(&frame);
        bevy_camera_follow_push_out(&B_003DD490, boxMin.q, boxMax.q, (void *)func_0014F030, 0, &cpso, &apso);
        for (i = 0; i < 5; i++) {
            QW pos = ((QW *)apos)[i];
            screen.q = ConvertCmWorldToScreen(&B_002DDF40, pos);
            screen.f[2] = B_002DDF40.sNearClip;
            screen.q = ConvertCmScreenToWorld(&B_002DDF40, screen.q);
            if (FFindCmClearInterval(cpso, apso, ((QW *)apos)[i], screen.q, 0, &uTo, 0.0f) && 1.0f <= uTo) {
                pcut->tClear = g_2dded0;
                break;
            }
    }
        if (D_FLT_002C4114 < g_2dded0 - pcut->tClear)
            SetResetFlag__FP2CM(&B_002DDF40);
        CStackFrame_Destructor(&frame, 2);
    }
}
