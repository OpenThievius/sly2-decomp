#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A4048;
extern "C" void AddGuardPost(OBJ *, int, int, int, int);

CRef RefAddGuardPost(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> types;
    int a;
    int b;
    int c;
    int d;
    types = RO_002A4048;
    RefSetArgsFromSplice(4, args, &types, &a, &b, &c, &d);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddGuardPost(object, a,b,c,d);
    return ref;
}
