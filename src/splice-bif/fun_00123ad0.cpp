#include "sw.h"
#include "cref.h"
extern SW B_003DD490;
struct CBasic;
extern "C" CRef *CRef_ConstructBasic(CRef *, CBasic *);
extern "C" CRef *func_00123AD0(CRef *prefReturn)
{
    CRef_ConstructBasic(prefReturn, ((CBasic *)B_003DD490.pjobCurrent));
    return prefReturn;
}
