#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BARRIER;
extern "C" void AddBarrierClass(BARRIER *, int cid);

extern "C" CRef RefCallAddBarrierClass(BARRIER *barrier, int count, CRef *args)
{
    int aotyp[1] = {7};
    int cid;
    RefSetArgsFromSplice(1, args, aotyp, &cid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddBarrierClass(barrier, cid);
    return ref;
}
