#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct JSG;
extern "C" void func_001E0790(JSG *jsg, int label, int value);
extern "C" const ARGTYPES<2> RO_002A3CB8;

extern "C" CRef func_00107728(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3CB8;
    int label;
    int value;
    RefSetArgsFromSplice(2, args, &aotyp, &label, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E0790((JSG *)object, label, value);
    return ref;
}
