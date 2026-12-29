#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
struct JOB;
extern "C" void SetJobCompleteAseg(JOB *pjob, int oidBlot, int labelComplete, int labelClose);
extern const ARGTYPES<3> RO_002A3B88;

extern "C" CRef RefCallSetJobCompleteAseg(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3B88;
    int arg0;
    int arg1;
    int arg2;
    RefSetArgsFromSplice(3, args, &aotyp, &arg0, &arg1, &arg2);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJobCompleteAseg((JOB *)object, arg0, arg1, arg2);
    return ref;
}
