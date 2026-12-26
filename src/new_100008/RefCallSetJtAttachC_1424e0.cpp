#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3EB8;
extern "C" void func_001424E0(BASIC *, int, int, int);
CRef RefCallSetJtAttachC_1424e0(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3EB8;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001424E0(object, a, b, -1);
    return ref;
}
