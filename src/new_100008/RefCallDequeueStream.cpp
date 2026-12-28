#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void DequeueStream(BASIC *, int id);

extern "C" CRef RefCallDequeueStream(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x13};
    int id;
    RefSetArgsFromSplice(1, args, aotyp, &id);
    CRef ref;
    ref.SetTag(TAGK_Void);
    DequeueStream(object, id);
    return ref;
}
