#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void func_00132E40(BASIC *, int oid);

extern "C" CRef RefCallEnsureOptionBasicNull(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x15};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00132E40(object, oid);
    return ref;
}
