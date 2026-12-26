#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_00208018(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3B60;

CRef Thunk_1033E0(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3B60;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00208018(object, a, b, c);
    return ref;
}
