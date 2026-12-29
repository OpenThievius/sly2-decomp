#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3C08;
struct SPAWN;
extern "C" void Spawn_AddTask(SPAWN *pspawn, int oid, int state);
extern "C" CRef RefCallSpawnAddTask(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3C08;
    int oid;
    int state;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &state);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Spawn_AddTask((SPAWN *)object, oid, state);
    return ref;
}
