#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<5> RO_002A3FE8;
extern "C" void AddJobAnim(OBJ *, int, int, int, int, int);

CRef RefCallAddJobAnim(OBJ *object, int count, CRef *args)
{
    ARGTYPES<5> types;
    int a;
    int b;
    int c;
    int d;
    int e;
    types = RO_002A3FE8;
    RefSetArgsFromSplice(5, args, &types, &a, &b, &c, &d, &e);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJobAnim(object, a, b, c, d, e);
    return ref;
}
