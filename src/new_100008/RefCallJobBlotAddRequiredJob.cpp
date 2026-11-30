#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void JobBlot_AddRequiredJob(BASIC *, int);

CRef RefCallJobBlotAddRequiredJob(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x6};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    JobBlot_AddRequiredJob(object, value);
    return refResult;
}
