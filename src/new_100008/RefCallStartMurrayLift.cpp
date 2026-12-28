#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StartMurrayLift(BASIC *, int);

extern "C" CRef RefCallStartMurrayLift(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2024};
    int plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartMurrayLift(object, plo);
    return ref;
}
