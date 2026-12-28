#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StepStgSwitch(BASIC *, int);

extern "C" CRef RefCallStepStgSwitch(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oidStage;
    RefSetArgsFromSplice(1, args, aotyp, &oidStage);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StepStgSwitch(object, oidStage);
    return ref;
}
