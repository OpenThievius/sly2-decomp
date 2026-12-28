#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void StickGadgetObj(BASIC *, int);

extern "C" CRef RefCallStickGadgetObj(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    int plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StickGadgetObj(object, plo);
    return ref;
}
