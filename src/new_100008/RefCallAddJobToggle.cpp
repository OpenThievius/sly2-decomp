#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3FD8;
extern "C" void AddJobToggle(OBJ *, int, int, int, int);

CRef RefCallAddJobToggle(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> types;
    int a;
    int b;
    int c;
    int d;
    types = RO_002A3FD8;
    RefSetArgsFromSplice(4, args, &types, &a, &b, &c, &d);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJobToggle(object, a,b,c,d);
    return ref;
}
