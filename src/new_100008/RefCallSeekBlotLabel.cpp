#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct BLOT;
extern "C" void SeekBlotLabel(float fraction, BLOT *blot, int label);
extern const ARGTYPES<2> RO_002A3F70;

extern "C" CRef RefCallSeekBlotLabel(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F70;
    float fraction;
    int label;
    RefSetArgsFromSplice(2, args, &aotyp, &fraction, &label);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SeekBlotLabel(fraction, (BLOT *)object, label);
    return ref;
}
