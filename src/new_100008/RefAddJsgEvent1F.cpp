#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void func_001E0A20(BASIC *, int, int);
extern "C" const ARGTYPES<2> RO_002A3C70;

extern "C" CRef RefAddJsgEvent1F(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C70;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E0A20(object, arg0, arg1);
    return ref;
}
