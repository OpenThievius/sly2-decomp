#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddStgActionSound(BASIC *, int);

extern "C" CRef RefCallAddStgActionSound(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {5};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionSound(object, value);
    return ref;
}
