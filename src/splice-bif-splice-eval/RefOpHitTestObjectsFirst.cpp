#include "splicenodes.h"
extern "C" {
CRef RefOpHitTestObjectsImpl(int, int, CRef *, CFrame *);
}
extern "C" CRef RefOpHitTestObjectsFirst(int carg, CRef *aref, CFrame *pframe)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    result = RefOpHitTestObjectsImpl(0x7C, carg, aref, pframe);
    return result;
}
