#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgActionRumble(STGSWITCH *pstg, int arg);

extern "C" CRef RefCallAddStgActionRumble(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1003};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionRumble((STGSWITCH *)object, value);
    return ref;
}
