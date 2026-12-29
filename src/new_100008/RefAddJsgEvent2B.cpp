#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<5> RO_002A3D48;
struct JSG;
extern "C" void func_001E0E78(JSG *jsg, int oidTarget, int fAsync, int oidSubject, float gravity, float gain);

extern "C" CRef RefAddJsgEvent2B(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp = RO_002A3D48;
    int arg0;
    float arg1;
    float arg2;
    int fAsync;
    int arg3;
    RefSetArgsFromSplice(5, args, &aotyp, &arg0, &arg1, &arg2, &fAsync, &arg3);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E0E78((JSG *)object, arg0, fAsync, arg3, arg1, arg2);
    return ref;
}
