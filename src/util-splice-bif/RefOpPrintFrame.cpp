#include "sly2.h"
#include "cref.h"

// Script built-in: does nothing. No value.
CRef *RefOpPrintFrame(CRef *result)
{
    result->SetTag(TAGK_Void);
    return result;
}
