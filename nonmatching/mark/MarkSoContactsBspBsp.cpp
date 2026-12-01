// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
#include "sw.h"
#include "geom.h"
#include "xf.h"
#include "xp.h"
struct SURF { QW plane; u8 unknown_0x10[0x10]; };
struct LSG {
    QW apos[2];
    QW anormal[2];
    f32 as[2];
    s32 unk48;
    SURF *apsurf[2];
    u16 *aipos;
    s32 iipos;
    LSG *plsgNext;
};
struct GEOMBSP { s32 unknown_0x0; QW *apos; s32 unknown_0x8; SURF *asurf; };
struct BSP;
union VU_SCALE { QW q; VECTOR v; };
extern QW g_2a2dc0;
extern "C" {
int ClsgClipSoAllEdges(SW *, GEOM *, GEOM *, BSP *, int, LSG *);
int ClsgClipSoBspEdges(SW *, GEOM *, GEOM *, BSP *, BSP *, int, LSG *);
void MarkSoEmbeddedContacts(SW *, GEOM *, GEOM *, int, int *, LSG **, XP **);
void func_0011EA60(QW, QW, QW, QW, float *, QW *);
void PxpAdd(SW *, GEOM *, GEOM *, QW, QW, float, int, void *, void *, XP **);
}
void CategorizeAlsg(int, LSG *, int *, int *, LSG **, LSG **);
int CplsgFindEdgePath(SURF *, int, int, LSG *, LSG **);

extern "C" void MarkSoContactsBspBsp(SW *psw, GEOM *pgeomA, GEOM *pgeomB, BSP *pbspA, BSP *pbspB, BSP *pbsp, XP **ppxp)
{
    int aclsg[2];
    LSG aalsg[2][0x80];
    int acpos[2];
    int aapos[2][0x80];
    LSG *aaplsg[2][0x80];
    LSG *aplsgFree[2];
    LSG *aplsgPath[0x20];
    float au[4];
    VU_SCALE normal;
    VU_SCALE posA;
    VU_SCALE posB;
    XP *pxpFirst = *ppxp;
    aclsg[0] = ClsgClipSoAllEdges(psw, pgeomB, pgeomA, pbsp, 0x80, aalsg[0]);
    aclsg[1] = ClsgClipSoBspEdges(psw, pgeomA, pgeomB, pbspA, pbspB, 0x80, aalsg[1]);
    if (aclsg[0] == 0 && aclsg[1] == 0)
        return;
    for (int i = 0; i < 2; i++)
        CategorizeAlsg(aclsg[i], aalsg[i], &acpos[i], aapos[i], aaplsg[i], &aplsgFree[i]);
    MarkSoEmbeddedContacts(psw, pgeomA, pgeomB, acpos[0], aapos[0], aaplsg[0], ppxp);
    MarkSoEmbeddedContacts(psw, pgeomB, pgeomA, acpos[1], aapos[1], aaplsg[1], ppxp);
    for (LSG *plsg = aplsgFree[0]; plsg; plsg = plsg->plsgNext) {
        if (!plsg->apsurf[0] || !plsg->apsurf[1])
            continue;
        SURF *asurfB = ((GEOMBSP *)pgeomB->field_0x90)->asurf;
        int cplsg = CplsgFindEdgePath(asurfB, plsg->apsurf[0] - asurfB, plsg->apsurf[1] - asurfB, aplsgFree[1], aplsgPath);
        if (cplsg > 0) {
            for (int iplsg = 0; iplsg < cplsg; iplsg++) {
                LSG *plsgOther = aplsgPath[iplsg];
                QW posA0 = ((GEOMBSP *)pgeomA->field_0x90)->apos[plsg->aipos[0]];
                QW posA1 = ((GEOMBSP *)pgeomA->field_0x90)->apos[plsg->aipos[1]];
                QW posB0 = ((GEOMBSP *)pgeomB->field_0x90)->apos[plsgOther->aipos[0]];
                QW posB1 = ((GEOMBSP *)pgeomB->field_0x90)->apos[plsgOther->aipos[1]];
                func_0011EA60(posA0, posA1, posB0, posB1, au, &normal.q);
                VectorHolder scaleA0 = VectorHolderFromFloat(1.0f - au[0]);
                VectorHolder scaleA1 = VectorHolderFromFloat(au[0]);
                VectorHolder scaleB0 = VectorHolderFromFloat(1.0f - au[1]);
                VectorHolder scaleB1 = VectorHolderFromFloat(au[1]);
                posA.q = BlendX(scaleA0.m_q, posA0, scaleA1.m_q, posA1);
                posB.q = BlendX(scaleB0.m_q, posB0, scaleB1.m_q, posB1);
                float distance = LaneXMoved(SqrtX(SquaredLength(VectorSub(posA.q, posB.q))));
                PxpAdd(psw, pgeomA, pgeomB, posA.q, normal.q, -distance, 3, plsg->aipos, plsgOther->aipos, ppxp);
            }
            continue;
        }
        for (int ilsg = 0; ilsg < aclsg[1]; ilsg++) {
            LSG *plsgT = &aalsg[1][ilsg];
            SURF *asurfA = ((GEOMBSP *)pgeomA->field_0x90)->asurf;
            if (plsgT->apsurf[0] == &asurfA[plsg->aipos[2]] || plsgT->apsurf[0] == &asurfA[plsg->aipos[3]] || plsgT->apsurf[1] == &asurfA[plsg->aipos[2]] || plsgT->apsurf[1] == &asurfA[plsg->aipos[3]])
                goto next;
        }
        {
        float distance0 = LaneXMoved(PlaneDistance(plsg->anormal[0], pgeomA->pxf->matWorld.row[3]));
        float distance1 = LaneXMoved(PlaneDistance(plsg->anormal[1], pgeomA->pxf->matWorld.row[3]));
        SURF *psurf;
        int iipos;
        if (distance1 < distance0) {
            iipos = 1 - plsg->iipos;
            psurf = plsg->apsurf[0];
        } else {
            iipos = plsg->iipos;
            psurf = plsg->apsurf[1];
        }
        QW *ppos = &((GEOMBSP *)pgeomA->field_0x90)->apos[plsg->aipos[iipos]];
        XP *pxp;
        for (pxp = *ppxp; pxp; pxp = pxp->pxpNext) {
            if (pxp->kind == 1 && pxp->nUser == (s32)ppos && pxp->field_0xA4 == (s32)psurf)
                break;
        }
        if (pxp)
            continue;
        QW pos = *ppos;
        QW plane = psurf->plane;
        float distance = LaneXMoved(PlaneDistance(plane, pos));
        PxpAdd(psw, pgeomA, pgeomB, pos, plane, distance, 1, ppos, psurf, ppxp);
        }
    next:;
    }
    if (pxpFirst != *ppxp)
        return;
    if (aclsg[0] != 0 && aclsg[1] != 0)
        return;
    PxpAdd(psw, pgeomA, pgeomB, pgeomA->pxf->matWorld.row[3], g_2a2dc0, 0.0f, 0xD, 0, 0, ppxp);
}
