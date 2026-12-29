// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetmenu.h"
#include "joy.h"
#include "lsg.h"
#include "clock.h"
#include "vu0inline.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vectorquad.h"

struct AMB;
struct LO;

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW, float, QW, QW, int, LSG *);
void FindClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);
void GadgetMenu_SelectGadget(GADGETMENU *, int);
struct MENU;
void Menu_ClearDialog(MENU *menu);
AMB *NewEmitter(int);
extern float g_2c3274, g_2c3278, g_2c327c, g_2c3280;
}

static inline VectorHolder GadgetSlotPos(GADGETMENUENTRY *pgme)
{
    VectorHolder holder;
    holder.m_q = VectorFromFloats3(pgme->x, pgme->y * g_2c3280, 0.0f);
    VECTORQUAD position;
    position.q = holder.m_q;
    return holder;
}

extern "C" void GadgetMenu_SetDirection(GADGETMENU *menu, int direction)
{
    if (direction == menu->direction)
        return;
    menu->direction = direction;
    menu->tDirection = g_2dded0.tReal;
    if (direction == -1 || menu->gadget == -1)
        return;

    GADGETMENUENTRY *pgmeCur = GadgetMenu_PgmeFind(menu, menu->gadget);
    VectorHolder posCur = GadgetSlotPos(pgmeCur);
    QW vStick;
    JOY *pjoy = menu->pjoy;
    if (pjoy)
    {
        VECTORQUAD stick;
        stick.q = VectorFromFloats3(pjoy->xStick, -pjoy->yStick, 0.0f);
        vStick = stick.q;
    }
    else
        vStick = VectorZero();
    QW unit = ScaleByReciprocalX(vStick, SqrtX(SquaredLength(vStick)));
    QW vReach = VectorScaleX(unit, VectorHolderFromMemory(g_2c3274).m_q);

    int gadgetBest = -1;
    float gBest = 3.402823466e+38f;
    for (int ientry = 0; ientry < menu->cgme; ientry++) {
        GADGETMENUENTRY *pgme = &menu->agme[ientry];
        if (pgme != pgmeCur && (pgme->flags & GADGETMENUFLAG_Acquired)) {
            QW pos = GadgetSlotPos(pgme).m_q;
            LSG lsg;
            float g;
            if (ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(pos, g_2c3278, posCur.m_q, VectorAdd(posCur.m_q, vReach), 1, &lsg) > 0) {
                g = lsg.as[0] * g_2c3274;
            } else {
                float u;
                float dist;
                FindClosestPointOnSegment(pos, posCur.m_q, VectorAdd(posCur.m_q, vReach), 0, &u, &dist);
                if (dist < g_2c327c && u > 0.0f)
                    g = g_2c3274 + dist;
                else
                    continue;
            }
            if (g < gBest) {
                gadgetBest = pgme->id;
                gBest = g;
            }
        }
    }
    if (gadgetBest != -1) {
        GadgetMenu_SelectGadget(menu, gadgetBest);
        Menu_ClearDialog(menu);
        SetEmitterUnpositioned(NewEmitter(MENUSFX_Move), 0);
    }
}
