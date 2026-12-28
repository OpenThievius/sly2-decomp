#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void Swarm_AddGroup(BASIC *, int, int, int, float);
extern "C" const ARGTYPES<4> RO_002A40B8;

extern "C" CRef RefSwarm_AddGroup(BASIC *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A40B8;
    int oid;
    int total;
    int value;
    float rate;
    RefSetArgsFromSplice(4, args, &aotyp, &oid, &total, &value, &rate);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Swarm_AddGroup(object, oid, total, value, rate);
    return ref;
}
