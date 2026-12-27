#include "sly2.h"
#include "cref.h"
#include "sohit.h"
#include "refsplice.h"

extern "C" CRef RefCallSlot298(SOHIT *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef result;
    result.SetTag(TAGK_Void);
    object->Slot83();
    return result;
}
