#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetJtAttach5(BASIC *, int);

CRef RefCallSetJtAttach5(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    SetJtAttach5(object, arg);
    return result;
}
