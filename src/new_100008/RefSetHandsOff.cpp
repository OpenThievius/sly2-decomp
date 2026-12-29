#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct SW;
extern "C" void SetHandsOff(SW *psw, int grf);

extern "C" CRef RefSetHandsOff(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1058};
    int grf;
    RefSetArgsFromSplice(1, args, aotyp, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetHandsOff((SW *)object, grf);
    return ref;
}
