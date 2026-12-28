#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct OBJ;
extern "C" const ARGTYPES<4> RO_002A3F40;
extern "C" void AddWrSwivelNoise(OBJ *, float amplitude, float frequency, float phase, float randomness);

extern "C" CRef RefCallAddWrSwivelNoise(OBJ *object, int count, CRef *args)
{
    ARGTYPES<4> aotyp = RO_002A3F40;
    float amplitude;
    float frequency;
    float phase;
    float randomness;
    RefSetArgsFromSplice(4, args, &aotyp, &amplitude, &frequency, &phase, &randomness);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddWrSwivelNoise(object, amplitude, frequency, phase, randomness);
    return ref;
}
