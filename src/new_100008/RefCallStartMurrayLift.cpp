#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StartMurrayLift(BASIC *, int);

CRef RefCallStartMurrayLift(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2024};
    int lift;
    RefSetArgsFromSplice(1, args, aotyp, &lift);
    CRef result;
    result.SetTag(TAGK_Void);
    StartMurrayLift(object, lift);
    return result;
}
