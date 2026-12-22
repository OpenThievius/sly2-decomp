// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* a plane: its unit normal in xyz, its distance along it in w (SetPlane writes the normal, then w) */
union PLANE {
    QW normal;
    VECTOR parts;
};

/* the planes the caller collects (func_001856B8 clears the count, func_001856C0 adds them) */
struct PLANELIST {
    s32 cplane;
    u8 unknown_0x4[0xC];
    PLANE aplane[1];
};

struct FACESHAPE;

extern "C" void SolveInequalities(int, const float *, const float *, float *, float);

/* the signed distance of v past the plane (the offset is stored negated) */
static inline float DistanceFromPlane(const PLANE &plane, const QW &v)
{
    return plane.parts.w + LaneX(DotProductByReference(v, plane.normal));
}

/* the vector v pushed out of the planes: one inequality per plane, the correction runs along the normals */
extern "C" QW func_00185A80(FACESHAPE *pshape, PLANELIST *plist, QW v)
{
    if (plist->cplane == 0)
        return v;
    float aag[36];
    float ag[6];
    float agSoln[6];
    float *pg = aag;
    int iplane;
    for (iplane = 0; iplane < plist->cplane; iplane++) {
        for (int iplaneOther = 0; iplaneOther < plist->cplane; iplaneOther++) {
            StoreLaneXWord(pg, DotProductByReference(plist->aplane[iplane].normal, plist->aplane[iplaneOther].normal));
            pg++;
        }
    }
    pg = ag;
    for (iplane = 0; iplane < plist->cplane; iplane++)
        *pg++ = DistanceFromPlane(plist->aplane[iplane], v);
    SolveInequalities(plist->cplane, aag, ag, agSoln, 3.402823466e+38f);
    for (iplane = 0; iplane < plist->cplane; iplane++) {
        VectorHolder scale = VectorHolderFromValue(agSoln[iplane]);
        v = ScaleAddX(v, plist->aplane[iplane].normal, scale.m_q);
    }
    return v;
}
