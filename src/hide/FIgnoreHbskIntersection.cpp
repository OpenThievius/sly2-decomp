#include "sly2.h"
#include "jt.h"
extern "C" int FIgnoreSoIntersection(void *, void *);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" int IMax(int, int);

extern "C" int FIgnoreHbskIntersection(void *phbsk, void *pother)
{
    int ignore = FIgnoreSoIntersection(phbsk, pother);
    if (FIsBasicDerivedFrom((BASIC *)pother, CID_JT) != 0) {
        JT *pjt = (JT *)pother;
        if (pjt->attachKind == 1 && phbsk == (void *)pjt->field_0x4D4)
            ignore = IMax(ignore, 1);
        /* the word compared here is the JMP's pasega in jt.h */
        if ((pjt->jmpState == 6 || pjt->jmpState == 7) && phbsk == (void *)pjt->pasegaJmp)
            ignore = IMax(ignore, 1);
    }
    return ignore;
}
