#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"

extern "C" CRef RefCallRemoveLo(LO *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    object->Remove();
    return ref;
}
