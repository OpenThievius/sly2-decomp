#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct LO;
extern "C" void func_00171D58(void *, LO *plo);

extern "C" CRef func_00103E38(void *object, int count, CRef *args)
{
    int aotyp[1] = {0x2071};
    LO *plo;
    RefSetArgsFromSplice(1, args, aotyp, &plo);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00171D58(object, plo);
    return ref;
}
