#include "sly2.h"
#include "cref.h"
#include "sohit.h"
#include "refsplice.h"

CRef RefCallSlot290(SOHIT *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    object->Slot82(arg);
    return result;
}
