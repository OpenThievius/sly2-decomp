#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgActionSound(STGSWITCH *pstg, int arg);

extern "C" CRef RefCallAddStgActionSound(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {5};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionSound((STGSWITCH *)object, value);
    return ref;
}
