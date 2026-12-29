#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct HUB;
extern "C" void SetHubAllowedStates(HUB *phub, CRef *prefStates);

extern "C" CRef RefSetHubAllowedStates(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x8006};
    CRef states;
    states.m_tagk = TAGK_Nil;
    RefSetArgsFromSplice(1, args, aotyp, &states);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetHubAllowedStates((HUB *)object, &states);
    return ref;
}
