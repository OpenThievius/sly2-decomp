#include "bytes8.h"
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct CHASER;
extern "C" void Chaser_SetStateAngleRanges(CHASER *chaser, u32 state, BYTES8 *angleMin, BYTES8 *angleMax);
extern "C" const ARGTYPES<3> RO_002A4098;

extern "C" CRef RefChaser_SetStateAngleRanges(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A4098;
    BYTES8 angleMin;
    BYTES8 angleMax;
    int state;
    RefSetArgsFromSplice(3, args, &aotyp, &state, &angleMin, &angleMax);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Chaser_SetStateAngleRanges((CHASER *)object, state, &angleMin, &angleMax);
    return ref;
}
