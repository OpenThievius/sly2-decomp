// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "sly.h"
#include "sma.h"
#include "asega.h"
#include "xf.h"
#include "lsg.h"

struct ALO;
struct ACTADJ;

/* a foot's contact, one per leg (SLY 0x1520 and 0x1620; MatchJtXmgRail and FMatchJtXmg read it): where the heel is while the ball touches the ground */
struct XMG {
    /* 0x00 */ ASEG *paseg;   /* the animation it was built for */
    /* 0x04 */ s32 fRail;     /* 1 when the edge through posA meets the sphere at posB */
    /* 0x08 */ f32 radius;
    u8 unknown_0xC[0x4];
    /* 0x10 */ QW posA;
    /* 0x20 */ QW posB;
    /* 0x30 */ QW posClip[2]; /* the two ends of the clipped edge */
    /* 0x50 */ QW posBottom;  /* posB less the radius along z */
};

/* what the heel's XF (kind 6) holds at 0xA8: one reader, not in xf.h */
struct XFLINK {
    /* 0x00 */ XF *pxf;
    u8 unknown_0x4[0x9C];
    /* 0xA0 */ QW pos;        /* in pxf's space */
    u8 unknown_0xB0[0x10];
    /* 0xC0 */ f32 lengthA;
    /* 0xC4 */ f32 lengthB;
};
struct XFLINKVIEW {
    u8 unknown_0x0[0xA8];
    /* 0xA8 */ XFLINK *plink;
};

extern "C" {
extern QW g_2a2dc0;
extern float g_2bf340;
extern float g_2bf344;
float *PeaFindAsegLabel(ASEG *, s32);
void PredictAsegEffect(ASEG *paseg, ALO *paloRoot, float t, float svt, XF *pxfLeaf, XF *pxfBasis, MATRIX4 *pmat, MATRIX4 *pmatRate);
int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW, float, QW, QW, int, LSG *);
}

void RebuildJtXmg(JT *pjt, ALO *ploBall, float dzBall, ALO *ploHeel, ACTADJ *padj, XMG *pxmg)
{
    SLY *psly = (SLY *)pjt;
    SMA *psma;
    ASEGA *pasega;
    if (psly->jts == 0) {
        switch (psly->jtcs) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 12:
        case 13:
            pasega = psly->pasegaJtcs;
            break;
        default:
            pasega = ((SMA *)pjt->field_0x1034)->pasega;
            break;
        }
    } else {
        psma = (SMA *)pjt->field_0x1034;
        pasega = psma ? psma->pasega : (ASEGA *)pjt->field_0x1030;
    }
    if (pasega->paseg == pxmg->paseg)
        return;
    pxmg->paseg = pasega->paseg;

    float t = 0.0f;
    float *plabel = PeaFindAsegLabel(pasega->paseg, 0x16A);
    if (plabel)
        t = *plabel;

    MATRIX4 matBall;
    PredictAsegEffect(pasega->paseg, (ALO *)pjt, t, 0.0f, (XF *)ploBall, pjt->pxfRoot, &matBall, 0);
    QW posBall = ScaleAddX(matBall.row[3], g_2a2dc0, VectorHolderFromFloat(-dzBall).m_q);
    MATRIX4 matHeel;
    PredictAsegEffect(pasega->paseg, (ALO *)pjt, t, 0.0f, (XF *)ploHeel, pjt->pxfRoot, &matHeel, 0);
    MATRIX4 matLink;
    PredictAsegEffect(pasega->paseg, (ALO *)pjt, t, 0.0f, ((XFLINKVIEW *)ploHeel)->plink->pxf, pjt->pxfRoot, &matLink, 0);
    QW posLink = TransformPoint(((XFLINKVIEW *)ploHeel)->plink->pos, matLink.row[0], matLink.row[1], matLink.row[2], matLink.row[3]);
    pxmg->posB = VectorAdd(matHeel.row[3], VectorSub(posBall, posLink));
    pxmg->radius = ((XFLINKVIEW *)ploHeel)->plink->lengthA + ((XFLINKVIEW *)ploHeel)->plink->lengthB + 10.0f;
    LSG lsg;
    pxmg->fRail = ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(pxmg->posB, pxmg->radius, ScaleAddX(posBall, g_2a2dc0, VectorHolderFromValue(g_2bf340).m_q), ScaleAddX(posBall, g_2a2dc0, VectorHolderFromValue(g_2bf344).m_q), 1, &lsg) > 0;
    pxmg->posA = posBall;
    pxmg->posClip[0] = lsg.apos[0];
    pxmg->posClip[1] = lsg.apos[1];
    pxmg->posBottom = ScaleAddX(pxmg->posB, g_2a2dc0, VectorHolderFromFloat(-pxmg->radius).m_q);
}
