#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetHubAllowedStates(BASIC *, CRef *);

extern "C" CRef RefSetHubAllowedStates(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x8006};
    CRef states;
    states.m_tagk = TAGK_Nil;
    RefSetArgsFromSplice(1, args, aotyp, &states);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetHubAllowedStates(object, &states);
    return ref;
}
