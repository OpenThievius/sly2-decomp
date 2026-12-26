#include "sly2.h"
#include "laser.h"
extern "C" int FLoHasOid(void *, int);
extern "C" int FIsBasicDerivedFrom(void *, int);
extern "C" int IMax(int, int);

int func_001DE2D8(LASER *plaser, void *pobject)
{
    int result = 1;
    for (int index = 0; index < plaser->coid; index++) {
        if (FLoHasOid(pobject, plaser->aoid[index]))
            result = IMax(result, 2);
    }
    for (int index = 0; index < plaser->ccid; index++) {
        if (FIsBasicDerivedFrom(pobject, plaser->acid[index]))
            result = IMax(result, 2);
    }
    return result;
}
