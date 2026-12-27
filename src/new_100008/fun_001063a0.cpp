#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3B18;
extern "C" void func_00170D70(void *, int, int);

extern "C" CRef F1063A0(void *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B18;
    int arg;
    int value;
    RefSetArgsFromSplice(2, args, &aotyp, &arg, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00170D70(object, arg, value);
    return ref;
}
