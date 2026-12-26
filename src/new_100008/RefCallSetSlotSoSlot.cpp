#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001B1B18(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3F50;

CRef RefCallSetSlotSoSlot(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp;
    int a;
    int b;
    int c;
    aotyp = RO_002A3F50;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &c);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001B1B18(object, a, b, c);
    return ref;
}
