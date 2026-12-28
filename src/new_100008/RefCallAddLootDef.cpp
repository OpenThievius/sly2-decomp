#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void func_0013C3B8(BASIC *, int id, int value4, int value14);
extern const ARGTYPES<3> RO_002A3F78;

extern "C" CRef RefCallAddLootDef(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3F78;
    int id;
    int value4;
    int value14;
    RefSetArgsFromSplice(3, args, &aotyp, &id, &value4, &value14);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_0013C3B8(object, id, value4, value14);
    return ref;
}
