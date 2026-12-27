// SPDX-License-Identifier: GPL-3.0-or-later
// FMatchJtXmg: keeps a planted foot on the ground it touches. Tests the contact's clipped edge and the way down to its bottom against the
// world and moves the foot's look-at act to the hit. Returns 0 when the foot hangs far below the surface Sly stands on.
#include "sly2.h"
#include "sly.h"
#include "sw.h"
#include "act.h"
#include "asega.h"
#include "lsg.h"
#include "vu0inline.h"
#include "stackframe.h"
#include "act_api.h"
#include "xmg.h"

struct OXA;
struct GEOM;

extern "C" {
extern SW B_003DD490;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
int FFilterOxa(OXA *poxaIgnore, GEOM *pgeom);
void bevy_camera_follow_push_out(SW *, QW, QW, int (*)(OXA *, GEOM *), OXA *, int *, SO ***);
SO *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, SO **, LSG *);

int FMatchJtXmg(JT *pjt, XMG *pxmg, ACTADJ *padj)
{
    if (pxmg->fRail == 0)
        return 1;
    LSG lsg;
    char frame[0x10];
    VECTOR posLocal;
    int cpso;
    SO **apso;
    CStackFrame_Construct(frame);
    QW posStart = ConvertAloPos(pjt, 0, pxmg->posClip[0]);
    QW posEnd = ConvertAloPos(pjt, 0, pxmg->posClip[1]);
    QW posBottom = ConvertAloPos(pjt, 0, pxmg->posBottom);
    QW posMin = VectorMiniXyz(posStart, VectorMiniXyz(posEnd, posBottom));
    QW posMax = VectorMaxXyz(posStart, VectorMaxXyz(posEnd, posBottom));
    bevy_camera_follow_push_out(&B_003DD490, posMin, posMax, FFilterOxa, pjt->poxa, &cpso, &apso);
    if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posStart, posEnd, cpso, apso, &lsg) != 0 ||
        PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posEnd, posBottom, cpso, apso, &lsg) != 0) {
        if (lsg.as[0] != 0.0f && ((VECTOR *)&lsg.anormal[0])->z > 0.7f) {
            lsg.apos[0] = VectorSub(lsg.apos[0], g_2a2dc0);
            *(QW *)&posLocal = ConvertAloPos(0, pjt, lsg.apos[0]);
            SetActadjOffset(padj, VectorSub(*(QW *)&posLocal, pxmg->posA));
            CStackFrame_Destructor(frame, 2);
            return 1;
        }
    }
    SetActadjOffset(padj, g_2a2dd0);
    if (pjt->psoSurface != 0 && ((VECTOR *)&pxmg->posClip[1])->z < -85.0f) {
        CStackFrame_Destructor(frame, 2);
        return 0;
    }
    CStackFrame_Destructor(frame, 2);
    return 1;
}
}
