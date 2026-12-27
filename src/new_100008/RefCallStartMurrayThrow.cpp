#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StartMurrayThrow(BASIC *, int);

CRef RefCallStartMurrayThrow(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    StartMurrayThrow(object, arg);
    return result;
}
