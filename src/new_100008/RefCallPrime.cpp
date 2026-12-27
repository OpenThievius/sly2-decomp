#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void PrimeBomb__FP4BOMBf(BASIC *, float);

extern "C" CRef RefCallPrime(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {1};
    float value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    PrimeBomb__FP4BOMBf(object, value);
    return ref;
}
