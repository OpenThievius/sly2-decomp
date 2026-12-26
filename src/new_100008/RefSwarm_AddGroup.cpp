#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;

extern "C" void Swarm_AddGroup(BASIC *, int, int, int, float);
extern "C" const ARGTYPES<4> RO_002A40B8;

CRef RefSwarm_AddGroup(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> types;
    int a;
    int b;
    int c;
    float d;
    types = RO_002A40B8;
    RefSetArgsFromSplice(4, args, &types, &a, &b, &c, &d);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Swarm_AddGroup(object, a, b, c, d);
    return ref;
}
