// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "guard.h"
#include "clock.h"
#include "sly2.h"
#include "vu0inline.h"
extern "C" {
void CancelJumper(JUMPER *);
void StartJumpAnim(JUMPANIM *, STEP *, s32, JUMPER *);
QW PosLoWorld(LO *);
MATRIX4 *PmatLoWorld(LO *);
void RetractSmaRef(void *);
void ApplyAsegToHandle(float, float, void *, void *, int, void *);
extern QW g_2a2dd0;
}
/* The jump part of the player at 0x1850 (murray.h part1850): the jump animation, the jump it plays and the running one */
struct MURRAYJUMPVIEW {
    u8 unknown_0x0[0x1850];
    /* 0x1850 */ JUMPANIM jumpanim;
    /* 0x1890 */ JUMPER jumper;
    /* 0x1900 */ JUMPER *pjumper;
    /* 0x1904 */ ASEG *pasegState3;
};

void func_001B8D30(MURRAY *m, int state)
{
    MURRAYJUMPVIEW *view = (MURRAYJUMPVIEW *)m;
    if (state == m->field_0x1840)
        return;
    if (m->field_0x1840 == 2) {
        CancelJumper(view->pjumper);
        view->pjumper->Slot2();
        view->pjumper = 0;
    }
    m->field_0x1840 = state;
    void *paseg = 0;
    int grfapl = 0;
    m->field_0x1844 = g_2dded0.t;
    switch (state) {
    case 0: {
        paseg = m->field_0x1848;
        VECTOR *pvelGoal = (VECTOR *)&m->velGoal;
        grfapl = 1;
        pvelGoal->z = 0.0f;
        pvelGoal->y = 0.0f;
        pvelGoal->x = 0.0f;
        break;
    }
    case 1:
        paseg = m->field_0x184C;
        grfapl = 9;
        break;
    case 2: {
        m->field_0x1908 = 0;
        view->pjumper = &view->jumper;
        StartJumpAnim(&view->jumpanim, m, 1, &view->jumper);
        JUMPER *pjumper = view->pjumper;
        QW pos = PosLoWorld(m);
        VectorHolder distance = VectorHolderMoveFloat(-view->jumpanim.distance);
        pjumper->posTarget = ScaleAddX(pos, PmatLoWorld(m)->row[0], distance.m_q);
        m->velGoal = g_2a2dd0;
        break;
    }
    case 3:
        paseg = view->pasegState3;
        grfapl = 1;
        break;
    case -1:
        m->field_0x1908 = 0;
        return;
    }
    RetractSmaRef(&m->field_0x1034);
    ApplyAsegToHandle(0.0f, 1.0f, paseg, m, grfapl, &m->field_0x1030);
}
