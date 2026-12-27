#include "sly2.h"
#include "so.h"
struct SW; struct LO; struct ALO;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void func_001F6AC8(void*, int);
extern "C" void func_001F6B48(void*, int);
extern "C" void EnableDisableLoPart(SW* psw, int fShow, int oid, int oidGlob, ALO* paloDefault, LO* ploContext, LO *ploUnused)
{
    ALO* palo;
    if (oid == -1)
        palo = paloDefault;
    else
        palo = (ALO*)PloFindSwObject_thunk(psw, 4, oid, ploContext);
    if (palo != 0 && FIsBasicDerivedFrom((BASIC *)palo, CID_SO) != 0) {
        if (fShow != 0)
            func_001F6AC8(palo, oidGlob);
        else
            func_001F6B48(palo, oidGlob);
    }
}
