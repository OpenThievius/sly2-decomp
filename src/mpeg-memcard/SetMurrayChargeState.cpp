// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "guard.h"
#include "clock.h"
#include "sly2.h"
#include "vu0inline.h"
extern "C" {
void CancelJumper(JUMPER *);
struct STEP;
void StartJumpAnim(struct JUMPANIM *pjumpanim, struct STEP *pso, s32 field_0x3C, struct JUMPER *pjumper);
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *);
struct SMA;
void RetractSmaRef(SMA **ppsma);
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
extern QW g_2a2dd0;
}
/* The jump part of the player at 0x1850 (murray.h part1850): the jump animation and the jump it plays. */
struct MURRAYJUMPVIEW {
    u8 unknown_0x0[0x1850];
    /* 0x1850 */ JUMPANIM jumpanim;
    /* 0x1890 */ JUMPER jumper;
    u8 unknown_0x1900[0x4];
    /* 0x1904 */ ASEG *pasegState3;
};

void SetMurrayChargeState(MURRAY *pmurray, int state)
{
    MURRAYJUMPVIEW *pview = (MURRAYJUMPVIEW *)pmurray;
    if (state == pmurray->field_0x1840)
        return;
    if (pmurray->field_0x1840 == 2) {
        CancelJumper(pmurray->jumper);
        pmurray->jumper->Slot2();
        pmurray->jumper = 0;
    }
    pmurray->field_0x1840 = state;
    void *paseg = 0;
    int grfapl = 0;
    pmurray->field_0x1844 = g_2dded0.t;
    switch (state) {
    case 0: {
        paseg = pmurray->field_0x1848;
        VECTOR *pvelGoal = (VECTOR *)&pmurray->velGoal;
        grfapl = 1;
        pvelGoal->z = 0.0f;
        pvelGoal->y = 0.0f;
        pvelGoal->x = 0.0f;
        break;
    }
    case 1:
        paseg = pmurray->field_0x184C;
        grfapl = 9;
        break;
    case 2: {
        pmurray->field_0x1908 = 0;
        pmurray->jumper = &pview->jumper;
        StartJumpAnim(&pview->jumpanim, pmurray, 1, &pview->jumper);
        JUMPER *pjumper = pmurray->jumper;
        QW pos = PosLoWorld(pmurray);
        VectorHolder distance = VectorHolderMoveFloat(-pview->jumpanim.distance);
        pjumper->posTarget = ScaleAddX(pos, PmatLoWorld(pmurray)->row[0], distance.m_q);
        pmurray->velGoal = g_2a2dd0;
        break;
    }
    case 3:
        paseg = pview->pasegState3;
        grfapl = 1;
        break;
    case -1:
        pmurray->field_0x1908 = 0;
        return;
    }
    RetractSmaRef((SMA **)&pmurray->field_0x1034);
    ApplyAsegToHandle((ASEG *)paseg, (ALO *)pmurray, 0.0f, 1.0f, grfapl, (ASEGA **)&pmurray->field_0x1030);
}
