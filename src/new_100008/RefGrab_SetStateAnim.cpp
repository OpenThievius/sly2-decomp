#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001816C0(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A40A8;

CRef RefGrab_SetStateAnim(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A40A8;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001816C0(object, a, b, c);
    return ref;
}
