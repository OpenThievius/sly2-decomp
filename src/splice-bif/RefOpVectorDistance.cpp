#include "sly2.h"
#include "cref.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct CFrame;
struct CPAIR { int unknown_0x0[2]; CRef ref; };
extern "C" { extern QW g_2a2dd0; }
static inline float DistanceBetween(QW first, QW second)
{
    return LaneXMoved(SqrtX(SquaredLength(VectorSub(first, second))));
}
extern "C" CRef RefOpVectorDistance(int carg, CRef *aref, CFrame *pframe)
{
    CRef refDistance;
    refDistance.m_tagk = (TAGK)-1;
    if (aref[1].m_tagk == 0) {
        QW first = *(QW *)aref[0].m_tag.m_pvector;
        refDistance.SetF32(DistanceBetween(first, g_2a2dd0));
    } else {
        CPAIR *ppair = (CPAIR *)aref[1].m_tag.m_ppair;
        QW first = *(QW *)aref[0].m_tag.m_pvector;
        refDistance.SetF32(DistanceBetween(first, *(QW *)ppair->ref.m_tag.m_pvector));
    }
    return refDistance;
}
