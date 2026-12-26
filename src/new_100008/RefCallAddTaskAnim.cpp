#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddTaskAnim(BASIC *, int, int, int, int, int, int);
extern const ARGTYPES<6> RO_002A4018;

CRef RefCallAddTaskAnim(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp;
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    aotyp = RO_002A4018;
    RefSetArgsFromSplice(6, args, &aotyp, &a, &b, &c, &d, &e, &f);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddTaskAnim(object, a, b, c, d, e, f);
    return ref;
}
