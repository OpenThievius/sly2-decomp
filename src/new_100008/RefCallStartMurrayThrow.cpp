#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct MURRAY;
struct LO;
extern "C" void StartMurrayThrow(MURRAY *pmurray, LO *plo);

extern "C" CRef RefCallStartMurrayThrow(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartMurrayThrow((MURRAY *)object, plo);
    return ref;
}
