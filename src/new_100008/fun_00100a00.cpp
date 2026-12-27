#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"

CRef func_00100A00(LO *object, int count, CRef *args)
{
    int aotyp[1] = {0x2002};
    LO *lo;
    RefSetArgsFromSplice(1, args, aotyp, &lo);
    CRef result;
    result.SetTag(TAGK_Void);
    object->SetPosMatFromLo(lo);
    return result;
}
