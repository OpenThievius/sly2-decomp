#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B18;
extern "C" void func_00203CB8(BASIC *, int, int);
CRef func_00102858(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int first;
    int second;
    types = RO_002A3B18;
    RefSetArgsFromSplice(2, args, &types, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00203CB8(object, first, second);
    return ref;
}
