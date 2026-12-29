#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct MURRAY;
struct LO;
extern "C" void StartMurrayLift(MURRAY *pmurray, LO *plo);

extern "C" CRef RefCallStartMurrayLift(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2024};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartMurrayLift((MURRAY *)object, plo);
    return ref;
}
