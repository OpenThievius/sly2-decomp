#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SCRIPT;
extern "C" void AddScriptGoto(float, SCRIPT *, int oid, int);
extern const ARGTYPES<3> RO_002A3C60;
extern "C" CRef RefCallAddScriptGoto(SCRIPT *script, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3C60;
    int oid;
    float arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &oid, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddScriptGoto(arg1, script, oid, arg2);
    return ref;
}
