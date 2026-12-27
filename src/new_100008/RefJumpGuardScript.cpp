#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void JumpGuardScript(BASIC *, int);

extern "C" CRef RefJumpGuardScript(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int label;
    RefSetArgsFromSplice(1, args, aotyp, &label);
    CRef result;
    result.SetTag(TAGK_Void);
    JumpGuardScript(object, label);
    return result;
}
