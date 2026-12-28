#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StartMurrayThrow(BASIC *, int);

extern "C" CRef RefCallStartMurrayThrow(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StartMurrayThrow(object, plo);
    return ref;
}
