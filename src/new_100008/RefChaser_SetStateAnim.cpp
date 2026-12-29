#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void Chaser_SetStateAnim(BASIC *, int, int, int);
extern const ARGTYPES<3> RO_002A4088;

extern "C" CRef RefChaser_SetStateAnim(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A4088;
    int index;
    int first;
    int second;
    RefSetArgsFromSplice(3, args, &aotyp, &index, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Chaser_SetStateAnim(object, index, first, second);
    return ref;
}
