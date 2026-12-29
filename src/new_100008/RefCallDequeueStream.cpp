#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SNDSYSTEM;
extern "C" void DequeueStream(SNDSYSTEM *snd, int id);

extern "C" CRef RefCallDequeueStream(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x13};
    int id;
    RefSetArgsFromSplice(1, args, aotyp, &id);
    CRef ref;
    ref.SetTag(TAGK_Void);
    DequeueStream((SNDSYSTEM *)object, id);
    return ref;
}
