// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "geom.h"
#include "oxa.h"
#include "lsg.h"
#include "sw.h"
#include "xp.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
extern SW B_003DD490;
extern QW g_2a2dc0;
void func_001F5990(SO *pso, GEOM *pgeom, int cbsp, void *absp, void *pbspLast, void *ptarget); /* SO slot 60 */
int FIsBasicDerivedFrom(SO *, int);
QW PosLoWorld(void *);
int ClsgClipEdgeToObjectPruned(GEOM *, void *, QW, QW, int, LSG *);
int bevy_physics_motor_2048c8(STEP *, QW, GEOM *, int);
void PxpAdd(SW *, GEOM *, GEOM *, QW, QW, int, int, int, float, XP **);
}

/* SO slot 60 of the step: adds a contact where the edge from its world position to its foot (or bumper) position enters the other shape */
extern "C" void AddStepCustomXps(STEP *pstep, GEOM *pgeomOther, int cbsp, void *absp, void *pbspLast, XP **ppxpFirst)
{
    LSG lsg;
    func_001F5990(pstep, pgeomOther, cbsp, absp, pbspLast, ppxpFirst);
    int grf = pstep->Slot85();
    if ((grf & 1) == 0)
        return;
    if (FIsBasicDerivedFrom(pgeomOther->pso->poxa->owner, 0x33) != 0)
        return;
    QW pos = PosLoWorld(pstep);
    QW *ppos = (grf & 2) ? pstep->pposBumper : pstep->ppos;
    if (ClsgClipEdgeToObjectPruned(pgeomOther, pbspLast, pos, *ppos, 1, &lsg) <= 0)
        return;
    if (lsg.as[0] > 0.0f) {
        QW normal = lsg.anormal[0];
        if ((grf & 8) == 0) {
            if (((VECTOR *)&lsg.anormal[0])->z > 0.7f) {
                normal = g_2a2dc0;
            } else if (lsg.unk48 == 0) {
                if (bevy_physics_motor_2048c8(pstep, *pstep->ppos, pgeomOther, lsg.aiface[0]) != 0)
                    normal = g_2a2dc0;
                else
                    normal = lsg.anormal[0];
            }
        }
        QW posHit = *pstep->ppos;
        float distance = LaneXMoved(DotProduct(VectorSub(posHit, lsg.apos[0]), normal));
        PxpAdd(&B_003DD490, pstep->pgeomHull, pgeomOther, posHit, normal, 0xE, 0, 0, distance, ppxpFirst);
    }
}
