#include "types.h"
#include "jsg.h"
#include "seqnode.h"
extern "C" int func_001E0128(JSG *jsg)
{
    SEQNODE *pseqnode = jsg->pseqnodeSplice;
    if (pseqnode == 0) return 0;
    if (pseqnode->precCur->jsgek == 9) return (sptr)pseqnode->ploCtx;
    return 0;
}
