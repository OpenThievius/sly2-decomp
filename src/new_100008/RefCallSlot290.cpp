#include "sly2.h"
#include "cref.h"
#include "sohit.h"
#include "refsplice.h"

extern "C" CRef RefCallSlot290(SOHIT *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    int arg0;
    RefSetArgsFromSplice(1, args, aotyp, &arg0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    object->Slot82(arg0);
    return ref;
}
