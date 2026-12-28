#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct SW;
extern "C" void func_00195608(SW *psw, int oid);

extern "C" CRef func_0010C2E8(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00195608((SW *)object, oid);
    return ref;
}
