#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddSeqRecordAddTaskRequest(BASIC *, int, int);
extern "C" const ARGTYPES<2> RO_002A3C08;

CRef RefCallAddTaskRequest(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> types;
    int a;
    int b;
    types = RO_002A3C08;
    RefSetArgsFromSplice(2, args, &types, &a, &b);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddSeqRecordAddTaskRequest(object, a, b);
    return ref;
}
