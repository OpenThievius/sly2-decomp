#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001E0790(BASIC *, int, int);
extern "C" const ARGTYPES<2> RO_002A3CB8;

CRef func_00107728(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3CB8;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E0790(object, a, b);
    return ref;
}
