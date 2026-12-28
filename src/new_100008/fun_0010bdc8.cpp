#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct COIN;
extern "C" void func_001C7988(COIN *coin, s32 id, s32 lootkc);
extern const ARGTYPES<2> RO_002A3F18;

extern "C" CRef func_0010BDC8(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F18;
    int id;
    int lootkc;
    RefSetArgsFromSplice(2, args, &aotyp, &id, &lootkc);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001C7988((COIN *)object, id, lootkc);
    return ref;
}
