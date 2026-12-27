#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddStgActionShake(BASIC *, int);

extern "C" CRef RefCallAddStgActionShake(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1004};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionShake(object, value);
    return ref;
}
