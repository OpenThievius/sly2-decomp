#include "bytes8.h"
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct CHASER;
extern "C" void Chaser_SetStateDistanceRanges(CHASER *chaser, u32 state, BYTES8 *distanceMin, BYTES8 *distanceMax);
extern "C" const ARGTYPES<3> RO_002A4098;

extern "C" CRef RefChaser_SetStateDistanceRanges(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A4098;
    BYTES8 distanceMin;
    BYTES8 distanceMax;
    int state;
    RefSetArgsFromSplice(3, args, &aotyp, &state, &distanceMin, &distanceMax);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Chaser_SetStateDistanceRanges((CHASER *)object, state, &distanceMin, &distanceMax);
    return ref;
}
