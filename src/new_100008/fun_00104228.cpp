#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B80;
extern "C" void func_00154038(BASIC *, int, int);
CRef func_00104228(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int first;
    int second;
    types = RO_002A3B80;
    RefSetArgsFromSplice(2, args, &types, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00154038(object, first, second);
    return ref;
}
