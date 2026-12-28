#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddScriptPause(void *pscript, float seconds);

extern "C" CRef RefCallAddScriptPause(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1};
    float seconds;
    RefSetArgsFromSplice(1, args, aotyp, &seconds);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddScriptPause(object, seconds);
    return ref;
}
