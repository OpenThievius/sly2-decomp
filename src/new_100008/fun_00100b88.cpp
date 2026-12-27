#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"

CRef func_00100B88(LO *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef result;
    result.SetTag(TAGK_Void);
    object->Remove();
    return result;
}
