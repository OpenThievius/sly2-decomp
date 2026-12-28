#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct STGSWITCH;
extern "C" void SetStgSwitchStageHits(STGSWITCH *pstgswitch, s32 hits);

extern "C" CRef RefCallSetStgSwitchStageHits(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {5};
    int hits;
    RefSetArgsFromSplice(1, args, aotyp, &hits);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetStgSwitchStageHits((STGSWITCH *)object, hits);
    return ref;
}
