#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct LO;
extern "C" void AttachLo(LO *plo, LO *ploParent, int grf);
extern const ARGTYPES<2> RO_002A3A68;

extern "C" CRef RefCallAttachLo(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A68;
    LO *ploParent;
    int grf;
    RefSetArgsFromSplice(2, args, &aotyp, &ploParent, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AttachLo((LO *)object, ploParent, grf);
    return ref;
}
