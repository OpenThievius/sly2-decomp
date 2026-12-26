#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;

extern "C" void func_001816E8(BASIC *, int, int, int, int);
extern "C" const ARGTYPES<4> RO_002A3BF8;

CRef RefGrab_FAddRsmg(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> types;
    int a;
    int b;
    int c;
    int d;
    types = RO_002A3BF8;
    RefSetArgsFromSplice(4, args, &types, &a, &b, &c, &d);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001816E8(object, a, b, c, d);
    return ref;
}
