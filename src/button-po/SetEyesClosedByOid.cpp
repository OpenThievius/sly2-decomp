#include "so.h"
struct EYES;
struct SW;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" SAA *PsaaFromOid(int oid);
extern "C" void SetAloEyesClosed(SO *alo, float closed);
extern "C" void SetEyesClosed__FP4EYESf(EYES *, float);
extern "C" void SetEyesClosedByOid(void *psw, int oidAlo, int oidEyes, void *ploContext, void *ploUnused, float u)
{
    SO *palo = 0;
    SAA *peyes = 0;
    if (oidAlo != -1) {
        LO *plo = PloFindSwObject_thunk((SW *)psw, 4, oidAlo, (LO *)ploContext);
        if (plo && FIsBasicDerivedFrom(plo, CID_SO)) palo = (SO *)plo;
    }
    if (oidEyes != -1) {
        peyes = PsaaFromOid(oidEyes);
        if (peyes && !FIsBasicDerivedFrom((BASIC *)peyes, 0x8E)) peyes = 0;
    }
    if (palo) SetAloEyesClosed(palo, u);
    if (peyes) SetEyesClosed__FP4EYESf((EYES *)peyes, u);
}
