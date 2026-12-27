#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddStgActionRumble(BASIC *, int);

extern "C" CRef RefCallAddStgActionRumble(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1003};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionRumble(object, value);
    return ref;
}
