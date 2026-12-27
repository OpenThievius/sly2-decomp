#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001F8AD8(BASIC *, int, int, void *);
extern const ARGTYPES<3> RO_002A3FA0;

CRef RefCallXfRefSetGoalEulerWorld(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3FA0;
    MATRIX4 mat;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &mat);
    CRef result;
    result.SetTag(TAGK_Void);
    func_001F8AD8(object, arg1, arg2, &mat);
    return result;
}
