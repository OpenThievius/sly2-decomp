#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct XFREF;
struct MATRIX3Q;
extern "C" void XfRef_SetGoalEulerWorld(XFREF *ref, int xfk, int priority, const MATRIX3Q *pmat);
extern const ARGTYPES<3> RO_002A3FA0;

extern "C" CRef RefCallXfRefSetGoalEulerWorld(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3FA0;
    MATRIX4 mat;
    int xfk;
    int priority;
    RefSetArgsFromSplice(3, args, &aotyp, &xfk, &priority, &mat);
    CRef ref;
    ref.SetTag(TAGK_Void);
    XfRef_SetGoalEulerWorld((XFREF *)object, xfk, priority, (const MATRIX3Q *)&mat);
    return ref;
}
