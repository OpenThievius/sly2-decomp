#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"

extern "C" CRef RefCallSetLoPosMatFromLo(LO *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    LO *lo;
    RefSetArgsFromSplice(1, args, aotyp, &lo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    object->SetPosMatFromLo(lo);
    return ref;
}
