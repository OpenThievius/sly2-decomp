#include "sly2.h"
#include "so.h"
extern int D_002C42E8[4];
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);

/* false when plo, or an object it is part of, is of one of the classes in D_002C42E8 */
extern "C" int FGadgetObjAcceptsStick(void *pgadget, LO *plo)
{
    for (; plo; plo = plo->psoParent) {
        for (unsigned i = 0; i < 4; i++) {
            if (FIsBasicDerivedFrom(plo, D_002C42E8[i]))
                return 0;
        }
    }
    return 1;
}
