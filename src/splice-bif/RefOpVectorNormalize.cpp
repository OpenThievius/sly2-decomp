// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct CFrame;
/* a list cell of Splice: the argument after the first is held at +8 */
struct CPair { int m_cref; int m_unknown4; CRef m_ref; CPair *m_ppairNext; };
extern "C" {
CRef *CRef_ConstructVector(CRef *pref, VECTOR *pvector);
CRef *CRef_CopyConstruct(CRef *pref, CRef *prefSource);
extern QW g_2a2dd0;

CRef RefOpVectorNormalize(int cref, CRef *aref)
{
    CRef refVector;
    CRef_ConstructVector(&refVector, aref[0].m_tag.m_pvector);
    if (aref[1].m_tagk == 0) {
        QW *pquadDefault = &g_2a2dd0;
        QW vector = VectorFromQuad(*(QW *)refVector.m_tag.m_pvector);
        QW length = SqrtX(SquaredLength(vector));
        if (LaneX(length) < 0.0001f)
            *(QW *)refVector.m_tag.m_pvector = *pquadDefault;
        else
            *(QW *)refVector.m_tag.m_pvector = ScaleByReciprocalX(vector, length);
    } else {
        VECTOR *pvectorDefault = aref[1].m_tag.m_ppair->m_ref.m_tag.m_pvector;
        QW vector = *(QW *)refVector.m_tag.m_pvector;
        QW length = SqrtX(SquaredLength(vector));
        if (LaneX(length) < 0.0001f)
            *(QW *)refVector.m_tag.m_pvector = *(QW *)pvectorDefault;
        else
            *(QW *)refVector.m_tag.m_pvector = ScaleByReciprocalX(vector, length);
    }
    return refVector;
}
}
