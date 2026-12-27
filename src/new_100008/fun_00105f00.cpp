#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_00170BE0(void *pscript, int oid);

extern "C" CRef RefFunc170BE0(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int oid;
    RefSetArgsFromSplice(1, args, aotyp, &oid);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00170BE0(object, oid);
    return ref;
}
