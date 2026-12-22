// SPDX-License-Identifier: GPL-3.0-or-later
#include "timedcall.h"
#include "vu0inline.h"

extern "C" CRef *CRef_SetVectorPtr(CRef *, VECTOR *);
struct MATRIX { QW row[4]; };
struct CFrame;
CRef *CRef_SetMatrixPtr(CRef *, MATRIX *);

static inline void SubtractMatrix(MATRIX4 *dst, MATRIX4 *src)
{
    dst->mat[0][0] -= src->mat[0][0];
    dst->mat[0][1] -= src->mat[0][1];
    dst->mat[0][2] -= src->mat[0][2];
    dst->mat[0][3] -= src->mat[0][3];
    dst->mat[1][0] -= src->mat[1][0];
    dst->mat[1][1] -= src->mat[1][1];
    dst->mat[1][2] -= src->mat[1][2];
    dst->mat[1][3] -= src->mat[1][3];
    dst->mat[2][0] -= src->mat[2][0];
    dst->mat[2][1] -= src->mat[2][1];
    dst->mat[2][2] -= src->mat[2][2];
    dst->mat[2][3] -= src->mat[2][3];
    dst->mat[3][0] -= src->mat[3][0];
    dst->mat[3][1] -= src->mat[3][1];
    dst->mat[3][2] -= src->mat[3][2];
    dst->mat[3][3] -= src->mat[3][3];
}

/* the list a reference holds */
// steer-ok: retail clears the list pointer in the branch's delay slot; the member read written in place scores 7
static inline CPair *PpairFromRef(const CRef &ref)
{
    return ref.m_tag.m_ppair;
}

extern "C" CRef RefOpSub(int carg, CRef *aref, CFrame *pframe)
{
    CRef ref;
    ref.m_tagk = TAGK_Nil;
    TAGK tagk = aref->m_tagk;
    CPair *pair;
    if (aref[1].m_tagk != 0)
        pair = PpairFromRef(aref[1]);
    else
        pair = 0;
    switch (tagk) {
    case TAGK_S32:
    case TAGK_F32: {
        float g;
        int fInteger;
        if (tagk == TAGK_S32) {
            g = (float)aref->m_tag.m_n;
            fInteger = 1;
        } else {
            g = aref->m_tag.m_g;
            fInteger = 0;
        }
        for (; pair; pair = pair->next) {
            if (pair->ref.m_tagk == TAGK_S32)
                g -= (float)pair->ref.m_tag.m_n;
            else {
                g -= pair->ref.m_tag.m_g;
                fInteger = 0;
            }
        }
        if (fInteger)
            ref.SetS32((int)g);
        else
            ref.SetF32(g);
        break;
    }
    case TAGK_Vector:
        CRef_SetVectorPtr(&ref, aref->m_tag.m_pvector);
        for (; pair; pair = pair->next) {
            VECTOR *dst = ref.m_tag.m_pvector;
            VECTOR *src = pair->ref.m_tag.m_pvector;
            *(QW *)dst = VectorSub(*(QW *)dst, *(QW *)src);
        }
        break;
    case TAGK_Matrix:
        CRef_SetMatrixPtr(&ref, (MATRIX *)aref->m_tag.m_pmatrix);
        for (; pair; pair = pair->next)
            SubtractMatrix(ref.m_tag.m_pmatrix, pair->ref.m_tag.m_pmatrix);
        break;
    }
    return ref;
}
