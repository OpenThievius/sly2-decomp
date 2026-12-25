#include "sly2.h"
#include "cref.h"
int memcmp(const void *, const void *, unsigned int);

// Whether two values have the same tag and payload: words as they are (so lists and procedures by address), boxed kinds by their contents. The
// other tags hold nothing to compare.
int CRef::operator==(const CRef &other)
{
    float *first;
    float *second;
    int isEqual;
    if (m_tagk != other.m_tagk)
        return 0;
    switch (m_tagk) {
    case TAGK_S32:
    case TAGK_F32:
    case TAGK_Bool:
    case TAGK_Symid:
    case TAGK_Bifk:
    case TAGK_Pair:
    case TAGK_Proc:
    case TAGK_Basic:
    case TAGK_Method:
    case 0x23: /* a kind no setter names */
        return m_tag.m_n == other.m_tag.m_n;
    case TAGK_Matrix:
        return memcmp(m_tag.m_pmatrix, other.m_tag.m_pmatrix, sizeof(MATRIX4)) == 0;
    case TAGK_Lm:
        first = (float *)m_tag.m_plm;
        second = (float *)other.m_tag.m_plm;
        isEqual = 0;
        if (first[0] == second[0] && first[1] == second[1])
            isEqual = 1;
        return isEqual;
    case TAGK_Vector:
    case TAGK_Clq:
    case TAGK_Smp:
        first = (float *)m_tag.m_pvector;
        second = (float *)other.m_tag.m_pvector;
        isEqual = 0;
        if (first[0] == second[0] && first[1] == second[1] && first[2] == second[2])
            isEqual = 1;
        return isEqual;
    default:
        return 1;
    }
}
