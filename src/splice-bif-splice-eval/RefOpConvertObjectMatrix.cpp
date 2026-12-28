#include "sly2.h"
#include "cref.h"
struct CFrame;
struct LO;
extern "C" MATRIX4 ConvertAloMat(LO *paloFrom, LO *paloTo, MATRIX4 *pmat);

extern "C" CRef RefOpConvertObjectMatrix(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    refResult.SetTag(TAGK_Matrix);
    MATRIX4 *pmatResult = refResult.m_tag.m_pmatrix;
    MATRIX4 mat = ConvertAloMat((LO *)aref[0].m_tag.m_pbasic, (LO *)aref[1].m_tag.m_pbasic, aref[2].m_tag.m_pmatrix);
    *pmatResult = mat;
    return refResult;
}
