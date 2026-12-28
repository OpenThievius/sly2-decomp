#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct GADGETOBJ;
struct LO;
extern "C" void StickGadgetObj(GADGETOBJ *pgadget, LO *plo);

extern "C" CRef RefCallStickGadgetObj(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    StickGadgetObj((GADGETOBJ *)object, plo);
    return ref;
}
