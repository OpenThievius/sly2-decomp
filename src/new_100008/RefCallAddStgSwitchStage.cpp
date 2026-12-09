#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddStgSwitchStage(BASIC *, int);

extern "C" CRef RefCallAddStgSwitchStage(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddStgSwitchStage(object, value);
    return refResult;
}
