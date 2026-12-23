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

/* which side of a line a distance is on: 0 in front, 1 behind, 2 on it */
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
    *(QW *)&vecProbe = probe; /* retail stores it and never reads it back, as in PcgtPointInCgSafe */
}

/* Clips the edge pos0..pos1 against the graph in the xy plane: every stretch of it that lies in a face goes into alsg (kind 3), joined to the
   one before when it goes on in the same face, or in any face with bit 1 of grf. Bit 0 of grf counts only the leaves with bit 15.
   Returns the number of stretches, clsgMax when there are more. */
extern "C" int ClsgClipEdgeToCg(CG *pcg, QW pos0, QW pos1, int clsgMax, LSG *alsg, int grf)
{
    CGSPAN span;
    CGSPAN aspan[32];
    CGSPAN *pspan;
    LSG *plsg = 0;
    LSG *plsgCursor = alsg;
    CGE *acge = pcg->acge;
    CGE *pcgeMax = acge + pcg->ccge;
    CGF *acgf = pcg->acgf;
    int grfLeaf = 0x4000;
    if (grf & 1)
        grfLeaf = 0x8000;
    memset(&span, 0, sizeof(span));
    pspan = aspan;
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
                    if (plsg && span.s == plsg->as[1] && ((grf & 2) || span.pcgf == (CGF *)plsg->aiface[0]))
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
        float g0 = LaneXMoved(DotProduct(pln, probe0));
        float g1 = LaneXMoved(DotProduct(pln, probe1));
        int cbsk0 = CbskFromG(g0);
        int cbsk1 = CbskFromG(g1);
        int fBack = 0;
        if (cbsk0 == 1 || cbsk1 == 1)
            fBack = 1;
        int fFront = 0;
        if (cbsk0 == 0 || cbsk1 == 0)
            fFront = 1;
        int icge;
        if (!(fBack && fFront))
        {
            icge = span.pcge->aicge[fFront];
            if (icge & 0x8000)
            {
                span.pcge = pcgeMax;
                if (icge & grfLeaf)
                {
                    icge &= 0x3FFF;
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
            float s = g0 / (g0 - g1);
            float gStart = span.s * g1 + (1.0f - span.s) * g0;
            float gEnd = sEnd * g1 + (1.0f - sEnd) * g0;
            if (span.s < s && s < sEnd)
            {
                pspan++;
                pspan->s = s;
                ((VECTOR *)&pspan->pln)->x = span.pcge->xNormal;
                ((VECTOR *)&pspan->pln)->y = span.pcge->yNormal;
                ((VECTOR *)&pspan->pln)->z = 0.0f;
                ((VECTOR *)&pspan->pln)->w = span.pcge->gDist;
                icge = span.pcge->aicge[gStart <= 0.0f ? 1 : 0];
                if (icge & 0x8000)
                {
                    pspan->pcge = pcgeMax;
                    if (icge & grfLeaf)
                    {
                        icge &= 0x3FFF;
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
            if (gStart < 0.0f || (gStart == 0.0f && gEnd <= 0.0f))
                fStartBack = 1;
            icge = span.pcge->aicge[fStartBack ? 0 : 1];
            if (icge & 0x8000)
            {
                span.pcge = pcgeMax;
                if (icge & grfLeaf)
                {
                    icge &= 0x3FFF;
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
