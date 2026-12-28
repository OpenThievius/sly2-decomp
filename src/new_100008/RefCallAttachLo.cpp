#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AttachLo(BASIC *, int ploParent, int grf);
extern const ARGTYPES<2> RO_002A3A68;

extern "C" CRef RefCallAttachLo(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A68;
    int ploParent;
    int grf;
    RefSetArgsFromSplice(2, args, &aotyp, &ploParent, &grf);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AttachLo(object, ploParent, grf);
    return ref;
}
