#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BOMB;
struct BASIC;
extern "C" void AddTrigBombCid(BOMB *, int cid);

extern "C" CRef RefAddTrigBombCid(BOMB *bomb, int count, CRef *args)
{
    int aotyp[1] = {0x7};
    int cid;
    RefSetArgsFromSplice(1, args, aotyp, &cid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddTrigBombCid(bomb, cid);
    return ref;
}
