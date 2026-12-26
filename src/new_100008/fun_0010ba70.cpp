#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3BF8;
extern "C" void Spawn_AddRsmg(OBJ *, int, int, int, int);

CRef func_0010BA70(OBJ *object, int count, CRef *args)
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
    Spawn_AddRsmg(object, a,b,c,d);
    return ref;
}
