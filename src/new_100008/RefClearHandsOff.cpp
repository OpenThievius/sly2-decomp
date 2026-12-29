#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct SW;
extern "C" void ClearHandsOff(SW *psw, int grf);

extern "C" CRef RefClearHandsOff(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1058};
    int grf;
    RefSetArgsFromSplice(1, args, aotyp, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ClearHandsOff((SW *)object, grf);
    return ref;
}
