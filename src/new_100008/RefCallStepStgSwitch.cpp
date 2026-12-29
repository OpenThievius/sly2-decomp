#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct STGSWITCH;
extern "C" void StepStgSwitch(STGSWITCH *pstg, int oidStage);

extern "C" CRef RefCallStepStgSwitch(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oidStage;
    RefSetArgsFromSplice(1, args, aotyp, &oidStage);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StepStgSwitch((STGSWITCH *)object, oidStage);
    return ref;
}
