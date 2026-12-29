#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STGSWITCH;
extern "C" void AddStgActionShake(STGSWITCH *pstg, int arg);

extern "C" CRef RefCallAddStgActionShake(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1004};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddStgActionShake((STGSWITCH *)object, value);
    return ref;
}
