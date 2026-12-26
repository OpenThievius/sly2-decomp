#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SetMethod__4CRefP7CMethod(BASIC *, int, int);
extern "C" const ARGTYPES<2> RO_002A3C70;

CRef RefAddJsgEvent21(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3C70;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetMethod__4CRefP7CMethod(object, a, b);
    return ref;
}
