#include "cref.h"
struct CFrame;
extern "C" CRef *RefOpSetCdr(CRef *prefReturn, int carg, CRef *aref, CFrame *pframe)
{
    RefOpSetCarOrCdr(prefReturn, carg, aref, pframe, 0x24);
    return prefReturn;
}
