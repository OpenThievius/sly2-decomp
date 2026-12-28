#include "sly2.h"
#include "laser.h"
extern "C" int FLoHasOid(LO *lo, int oid);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" int IMax(int, int);

extern "C" int NLaserIgnoreIntersection(LASER *plaser, LO *plo)
{
    int result = 1;
    for (int index = 0; index < plaser->coid; index++) {
        if (FLoHasOid(plo, plaser->aoid[index]))
            result = IMax(result, 2);
    }
    for (int index = 0; index < plaser->ccid; index++) {
        if (FIsBasicDerivedFrom((BASIC *)plo, plaser->acid[index]))
            result = IMax(result, 2);
    }
    return result;
}
