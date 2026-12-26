#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordSoundEffect(BASIC *, int, int, int, int, float, float, float);
extern const ARGTYPES<7> RO_002A3DC0;

extern "C" CRef RefCallSoundEffect(BASIC *object, int count, CRef *args)
{
    ARGTYPES<7> aotyp = RO_002A3DC0;
    int a;
    int b;
    int c;
    int d;
    float e;
    float f;
    float g;
    RefSetArgsFromSplice(7, args, &aotyp, &a, &b, &c, &d, &e, &f, &g);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddSeqRecordSoundEffect(object, a, b, c, d, e, f, g);
    return refResult;
}

