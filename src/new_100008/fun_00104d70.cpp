#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BOMB;
struct BASIC;
extern "C" void AddTrigBombOid(BOMB *, int oid);

extern "C" CRef RefAddTrigBombOid(BOMB *bomb, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddTrigBombOid(bomb, oid);
    return ref;
}
