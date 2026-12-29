#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3BF8;
struct SPAWN;
extern "C" void Spawn_AddRsmg(SPAWN *pspawn, int oid1, int oid2, int oid3, int oid4);

extern "C" CRef RefCallSpawnAddRsmg(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3BF8;
    int oid1;
    int oid2;
    int oid3;
    int oid4;
    RefSetArgsFromSplice(4, args, &aotyp, &oid1, &oid2, &oid3, &oid4);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Spawn_AddRsmg((SPAWN *)object, oid1, oid2, oid3, oid4);
    return ref;
}
