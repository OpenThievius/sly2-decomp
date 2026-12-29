#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SMA;
extern "C" void SnapSmaToGoal(SMA *, int oid);

extern "C" CRef RefCallSnapSmaToGoal(SMA *sma, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SnapSmaToGoal(sma, oid);
    return ref;
}
