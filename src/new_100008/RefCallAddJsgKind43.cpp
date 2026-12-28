#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3E40;
extern "C" void func_001E15B0(BASIC *, int, int);
extern "C" CRef RefCallAddJsgKind43(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3E40;
    int arg0;
    int arg1;
    RefSetArgsFromSplice(2, args, &aotyp, &arg0, &arg1);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E15B0(object, arg0, arg1);
    return ref;
}
