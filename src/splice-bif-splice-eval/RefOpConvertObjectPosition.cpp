#include "sly2.h"
#include "cref.h"
struct CFrame;
struct LO;
extern "C" {
QW ConvertAloPos(LO *from, LO *to, QW position);
CRef *ConstructScriptValueVectorByValue(CRef *, QW);
}
extern "C" CRef RefOpConvertObjectPosition(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    ConstructScriptValueVectorByValue(&refResult, ConvertAloPos((LO *)aref[0].m_tag.m_pbasic, (LO *)aref[1].m_tag.m_pbasic,
                                                                *(QW *)aref[2].m_tag.m_pvector));
    return refResult;
}
