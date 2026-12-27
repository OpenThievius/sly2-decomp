#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct STEPGUARD;
extern "C" void func_001F17B0(STEPGUARD *, int oid);

extern "C" CRef func_00103D28(STEPGUARD *guard, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F17B0(guard, oid);
    return ref;
}
