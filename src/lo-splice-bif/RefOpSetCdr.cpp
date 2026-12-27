#include "cref.h"
struct CFrame;
#define SET_CDR 0x24 /* RefOpSetCarOrCdr's tagkSet for the rest of the list */
extern "C" CRef *RefOpSetCdr(CRef *prefReturn, int carg, CRef *aref, CFrame *pframe)
{
    RefOpSetCarOrCdr(prefReturn, carg, aref, pframe, SET_CDR);
    return prefReturn;
}
