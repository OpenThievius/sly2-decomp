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
    int xfk;
    int priority;
    RefSetArgsFromSplice(3, args, &aotyp, &xfk, &priority, &mat);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F8AD8(object, xfk, priority, &mat);
    return ref;
}
