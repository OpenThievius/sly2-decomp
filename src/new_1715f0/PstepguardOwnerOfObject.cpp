#include "types.h"
#include "lo.h"
#include "stepguard.h"
/* the object a class 0x4F object belongs to */
struct OWNED { u8 unknown_0x0[0x200]; LO *powner; };
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
/* the guard (class 0x38) at the root of the object, or of its owner; 0 when there is none */
extern "C" void *PstepguardOwnerOfObject(LO *plo)
{
    if (!plo)
        return 0;
    if (FIsBasicDerivedFrom(*(LO **)plo->prootEntry, CID_STEPGUARD))
        return *(LO **)plo->prootEntry;
    if (FIsBasicDerivedFrom(plo, 0x4F)) {
        if (FIsBasicDerivedFrom(*(LO **)((OWNED *)plo)->powner->prootEntry, CID_STEPGUARD))
            return *(LO **)((OWNED *)plo)->powner->prootEntry;
        return 0;
    }
    return 0;
}
