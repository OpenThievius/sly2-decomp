#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct Raw8 { char b[8]; };
extern "C" void AddSeqRecordHandsOff(BASIC *, int, int);
extern "C" const Raw8 RO_002A3CB0;

CRef RefCallHandsOff(BASIC *object, int count, CRef *args)
{
    Raw8 types;
    int a;
    int b;
    types = RO_002A3CB0;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordHandsOff(object, a, b);
    return ref;
}
