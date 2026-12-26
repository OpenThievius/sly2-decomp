#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct SCROLLER;
extern "C" const ARGTYPES<2> RO_002A3A80;
void SetScrollerMasterSpeeds__FP8SCROLLERff(SCROLLER *, float, float);
CRef RefCallSetScrollerMasterSpeeds(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    float first;
    float second;
    types = RO_002A3A80;
    RefSetArgsFromSplice(2, args, &types, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetScrollerMasterSpeeds__FP8SCROLLERff((SCROLLER *)object, first, second);
    return ref;
}
