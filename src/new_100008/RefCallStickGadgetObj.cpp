#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StickGadgetObj(BASIC *, int);

CRef RefCallStickGadgetObj(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    StickGadgetObj(object, arg);
    return result;
}
