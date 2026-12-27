#include "cref.h"
#include "splicebuiltins.h"
struct CFrame;
extern "C" CRef RefOpHitTestObjectsImpl(int, int, CRef *, CFrame *);
extern "C" CRef RefOpHitTestObjects(int carg, CRef *aref, CFrame *pframe)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    result = RefOpHitTestObjectsImpl(BUILTIN_HIT_TEST_OBJECTS, carg, aref, pframe);
    return result;
}
