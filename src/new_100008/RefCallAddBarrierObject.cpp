#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BARRIER;
extern "C" void AddBarrierObject(BARRIER *, int oid);

extern "C" CRef RefCallAddBarrierObject(BARRIER *barrier, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddBarrierObject(barrier, oid);
    return ref;
}
