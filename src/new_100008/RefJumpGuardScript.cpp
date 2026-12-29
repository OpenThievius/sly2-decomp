#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct GUARDSCRIPTBEH;
extern "C" void JumpGuardScript(GUARDSCRIPTBEH *script, s32 label);

extern "C" CRef RefJumpGuardScript(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int label;
    RefSetArgsFromSplice(1, args, aotyp, &label);
    CRef ref;
    ref.SetTag(TAGK_Void);
    JumpGuardScript((GUARDSCRIPTBEH *)object, label);
    return ref;
}
