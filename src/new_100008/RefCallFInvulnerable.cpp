#include "sly2.h"
#include "cref.h"
#include "po.h"
#include "refsplice.h"

extern "C" CRef RefCallFInvulnerable(PO *object, int count, CRef *args)
{
    int aotyp[1] = {0x1011};
    int grf;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &grf);
    ref.SetBool(object->FInvulnerable(grf) != 0);
    return ref;
}
