#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3E30;
extern "C" void AddSeqRecordBinocZoom(BASIC *, float, int);
CRef RefCallBinocZoom(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    float a;
    int b;
    types = RO_002A3E30;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordBinocZoom(object, a, b);
    return ref;
}
