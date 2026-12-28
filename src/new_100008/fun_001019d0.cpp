#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_0012FDE8(BASIC *, int, float, float);
extern const ARGTYPES<3> RO_002A3AD0;

extern "C" CRef func_001019D0(BASIC *object, int count, CRef *args)
{
    float x;
    float y;
    int value;
    ARGTYPES<3> aotyp = RO_002A3AD0;
    RefSetArgsFromSplice(3, args, &aotyp, &x, &y, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0012FDE8(object, value, x, y);
    return ref;
}
