#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001B1B18(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A3F50;

extern "C" CRef RefCallSetSlotSoSlot(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3F50;
    int index;
    int value;
    int extra;
    RefSetArgsFromSplice(3, args, &aotyp, &index, &value, &extra);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001B1B18(object, index, value, extra);
    return ref;
}
