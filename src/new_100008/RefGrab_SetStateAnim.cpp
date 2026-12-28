#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001816C0(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A40A8;

extern "C" CRef RefGrab_SetStateAnim(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A40A8;
    int index;
    int first;
    int second;
    RefSetArgsFromSplice(3, args, &aotyp, &index, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001816C0(object, index, first, second);
    return ref;
}
