#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" const ARGTYPES<5> RO_002A3D48;
extern "C" void AddSeqRecordCrawl(BASIC *, int, float, float, int, int);

CRef RefCallCrawl(BASIC *object, int count, CRef *args)
{
    ARGTYPES<5> aotyp;
    int v0;
    float v1;
    float v2;
    int v3;
    int v4;
    aotyp = RO_002A3D48;
    RefSetArgsFromSplice(5, args, &aotyp, &v0, &v1, &v2, &v3, &v4);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordCrawl(object, v0, v1, v2, v3, v4);
    return ref;
}
