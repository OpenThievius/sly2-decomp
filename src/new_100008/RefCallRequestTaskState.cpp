#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct B8 { char b[8]; };
extern "C" void RequestTaskState(BASIC *, int, int);
extern const B8 RO_002A4000;

CRef RefCallRequestTaskState(BASIC *object, int count, CRef *args)
{
    B8 aotyp;
    int first;
    int second;
    aotyp = RO_002A4000;
    RefSetArgsFromSplice(2, args, (const int *)&aotyp, &first, &second);
    CRef ref;
    ref.SetTag(TAGK_Void);
    RequestTaskState(object, first, second);
    return ref;
}
