#include "cref.h"
struct CFrame;
#define SET_CAR 0x23 /* RefOpSetCarOrCdr's tagkSet for the item of the pair */
extern "C" CRef *RefOpSetCar(CRef *prefReturn, int carg, CRef *aref, CFrame *pframe)
{
    RefOpSetCarOrCdr(prefReturn, carg, aref, pframe, SET_CAR);
    return prefReturn;
}
