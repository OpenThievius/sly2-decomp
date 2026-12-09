#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddScriptLabel(BASIC *, int);

extern "C" CRef RefCallAddScriptLabel(BASIC *object, int count, CRef *args)
{
    int aotyp = 6;
    int value;
    RefSetArgsFromSplice(1, args, &aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddScriptLabel(object, value);
    return refResult;
}
