#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct MOUNT;
extern "C" void Mount_SetStateAnim(MOUNT *pmount, unsigned state, int oid, int flags);
extern const ARGTYPES<3> RO_002A4078;

extern "C" CRef RefCall1800D8(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A4078;
    int index;
    int oid;
    int flags;
    RefSetArgsFromSplice(3, args, &aotyp, &index, &oid, &flags);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Mount_SetStateAnim((MOUNT *)object, index, oid, flags);
    return ref;
}
