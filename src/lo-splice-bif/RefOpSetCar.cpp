#include "cref.h"
struct CFrame;
extern "C" CRef *RefOpSetCar(CRef *prefReturn, int carg, CRef *aref, CFrame *pframe)
{
    RefOpSetCarOrCdr(prefReturn, carg, aref, pframe, 0x23);
    return prefReturn;
}
