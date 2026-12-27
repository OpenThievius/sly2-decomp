#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void SetJtAttach9(BASIC *, int);

CRef RefCallSetJtAttach9(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int target;
    RefSetArgsFromSplice(1, args, aotyp, &target);
    CRef result;
    result.SetTag(TAGK_Void);
    SetJtAttach9(object, target);
    return result;
}
