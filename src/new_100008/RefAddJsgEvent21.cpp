#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void SetMethod__4CRefP7CMethod(JSG *jsg, int oidTarget, int oidSubject);
extern "C" const ARGTYPES<2> RO_002A3C70;

extern "C" CRef RefAddJsgEvent21(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetMethod__4CRefP7CMethod((JSG *)object, arg0, arg1);
    return ref;
}
