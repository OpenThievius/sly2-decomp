#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3C70;
extern "C" void AddScriptAlarm(void *, int, int);

extern "C" CRef F1065E0(void *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int arg;
    int value;
    RefSetArgsFromSplice(2, args, &aotyp, &arg, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddScriptAlarm(object, arg, value);
    return ref;
}
