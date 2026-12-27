#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StartJsg(BASIC *, int);

extern "C" CRef RefCallStartJsg(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    StartJsg(object, arg);
    return result;
}
