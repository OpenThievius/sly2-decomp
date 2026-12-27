#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void Chaser_SetStateDistanceRanges(BASIC *, int, VECTOR *, VECTOR *);
extern "C" const ARGTYPES<3> RO_002A4098;

CRef RefChaser_SetStateDistanceRanges(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A4098;
    VECTOR vec1;
    VECTOR vec2;
    int arg;
    RefSetArgsFromSplice(3, args, &aotyp, &arg, &vec1, &vec2);
    CRef result;
    result.SetTag(TAGK_Void);
    Chaser_SetStateDistanceRanges(object, arg, &vec1, &vec2);
    return result;
}
