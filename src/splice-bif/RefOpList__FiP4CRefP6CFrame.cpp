#include "cref.h"
struct CFrame;
extern "C" CRef *CRef_CopyConstruct(CRef *, CRef *);
CRef *RefOpList__FiP4CRefP6CFrame(CRef *prefReturn, int carg, CRef *aref)
{
    CRef_CopyConstruct(prefReturn, aref);
    return prefReturn;
}
