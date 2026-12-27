// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "cg.h"
#include "lsg.h"

/* one span of the edge still to walk: the node to visit (the end of the nodes once it is a leaf), the leaf's face when it counts as inside
   (0 otherwise), its start parameter and the line it entered through */
struct CGSPAN
{
    CGE *pcge;
    CGF *pcgf;
    float s;
    QW pln;
};

extern "C" int CbskFromG(float gDist);

static inline QW PosOnEdge(QW pos0, QW pos1, float s)
{
    VectorHolder scale0 = VectorHolderFromFloat(1.0f - s);
    VectorHolder scale1 = VectorHolderFromFloat(s);
    return BlendX(scale0.m_q, pos0, scale1.m_q, pos1);
}

/* probe = (x, y, -1): dotted with a node's line it gives the distance to that line */
static inline void ProbeFromPos(QW &probe, const QW &pos)
{
    probe = VectorFromFloats3(LaneX(pos), LaneYInGeneralRegister(pos), -1.0f);
    VECTOR vecProbe;
    *(QW *)&vecProbe = probe; /* stored and not read, as in PcgtPointInCgSafe */
}

/* Clips the edge pos0..pos1 against the graph in the xy plane: every stretch of it that lies in a face goes into alsg (unk48 = 3), joined
   to the one before when it goes on in the same face, or in any face with CG_MERGE_FACES. Returns the number of stretches, clsgMax when
   there are more. */
extern "C" int ClsgClipEdgeToCg(CG *pcg, QW pos0, QW pos1, int clsgMax, LSG *alsg, int grf)
{
    CGSPAN span;
    CGSPAN aspan[32];
    LSG *plsg = 0;
    LSG *plsgCursor = alsg;
    CGE *acge = pcg->acge;
    CGE *pcgeMax = acge + pcg->ccge;
    CGF *acgf = pcg->acgf;
    int grfLeaf = CGE_LEAF_INSIDE;
    if (grf & CG_ALL_LEAVES)
        grfLeaf = CGE_LEAF;
    memset(&span, 0, sizeof(span));
    CGSPAN *pspan = aspan;
    span.pcge = acge;
    memset(pspan, 0, sizeof(*pspan));
    pspan->s = 1.0f;
    QW probe0;
    ProbeFromPos(probe0, pos0);
    QW probe1;
    ProbeFromPos(probe1, pos1);
    for (;;)
    {
        if (span.pcge == pcgeMax)
        {
            do
            {
                if (span.pcgf)
                {
                    if (plsg && span.s == plsg->as[1] && ((grf & CG_MERGE_FACES) || span.pcgf == (CGF *)plsg->aiface[0]))
                    {
                        plsg->apos[1] = PosOnEdge(pos0, pos1, pspan->s);
                        plsg->as[1] = pspan->s;
                        plsg->anormal[1] = pspan->pln;
                    }
                    else
                    {
                        if (plsgCursor - alsg >= clsgMax)
                            return clsgMax;
                        plsg = plsgCursor++;
                        memset(plsg, 0, sizeof(*plsg));
                        plsg->unk48 = 3;
                        float sStart = span.s;
                        float sEnd = pspan->s;
                        plsg->apos[0] = PosOnEdge(pos0, pos1, sStart);
                        plsg->apos[1] = PosOnEdge(pos0, pos1, sEnd);
                        plsg->as[0] = sStart;
                        plsg->as[1] = sEnd;
                        plsg->anormal[0] = span.pln;
                        plsg->anormal[1] = pspan->pln;
                        plsg->aiface[0] = (s32)span.pcgf;
                    }
                }
                if (pspan <= aspan)
                    return plsgCursor - alsg;
                span = *pspan--;
            } while (span.pcge == pcgeMax);
        }
        QW pln = *(QW *)span.pcge;
        float dist0 = LaneXMoved(DotProduct(pln, probe0));
        float dist1 = LaneXMoved(DotProduct(pln, probe1));
        int cbsk0 = CbskFromG(dist0);
        int cbsk1 = CbskFromG(dist1);
        int fBack = 0;
        if (cbsk0 == CBSK_Back || cbsk1 == CBSK_Back)
            fBack = 1;
        int fFront = 0;
        if (cbsk0 == CBSK_Front || cbsk1 == CBSK_Front)
            fFront = 1;
        int icge;
        if (!(fBack && fFront))
        {
            icge = span.pcge->aicge[fFront];
            if (icge & CGE_LEAF)
            {
                span.pcge = pcgeMax;
                if (icge & grfLeaf)
                {
                    icge &= CGE_LEAF_FACE;
                    span.pcgf = acgf + icge;
                }
                else
                {
                    span.pcgf = 0;
                }
            }
            else
            {
                span.pcge = acge + icge;
            }
        }
        else
        {
            float sEnd = pspan->s;
            float s = dist0 / (dist0 - dist1);
            float distStart = span.s * dist1 + (1.0f - span.s) * dist0;
            float distEnd = sEnd * dist1 + (1.0f - sEnd) * dist0;
            if (span.s < s && s < sEnd)
            {
                pspan++;
                pspan->s = s;
                ((VECTOR *)&pspan->pln)->x = span.pcge->xNormal;
                ((VECTOR *)&pspan->pln)->y = span.pcge->yNormal;
                ((VECTOR *)&pspan->pln)->z = 0.0f;
                ((VECTOR *)&pspan->pln)->w = span.pcge->gDist;
                icge = span.pcge->aicge[distStart <= 0.0f ? 1 : 0];
                if (icge & CGE_LEAF)
                {
                    pspan->pcge = pcgeMax;
                    if (icge & grfLeaf)
                    {
                        icge &= CGE_LEAF_FACE;
                        pspan->pcgf = acgf + icge;
                    }
                    else
                    {
                        pspan->pcgf = 0;
                    }
                }
                else
                {
                    pspan->pcgf = 0;
                    pspan->pcge = acge + icge;
                }
            }
            int fStartBack = 0;
            if (distStart < 0.0f || (distStart == 0.0f && distEnd <= 0.0f))
                fStartBack = 1;
            icge = span.pcge->aicge[fStartBack ? 0 : 1];
            if (icge & CGE_LEAF)
            {
                span.pcge = pcgeMax;
                if (icge & grfLeaf)
                {
                    icge &= CGE_LEAF_FACE;
                    span.pcgf = acgf + icge;
                }
                else
                {
                    span.pcgf = 0;
                }
            }
            else
            {
                span.pcge = acge + icge;
            }
        }
    }
}
