#include "so.h"
struct EYES;
extern "C" void *PloFindSwObject_thunk(void *, int, int, void *);
extern "C" int FIsBasicDerivedFrom(void *, int);
extern "C" EYES *PsaaFromOid(int);
extern "C" void SetAloEyesClosed(void *, float);
extern "C" void SetEyesClosed__FP4EYESf(EYES *, float);
void SetEyesClosedByOid(void *psw, int oidAlo, int oidEyes, void *ploContext, void *ploUnused, float u)
{
    void *palo = 0;
    EYES *peyes = 0;
    if (oidAlo != -1) {
        void *plo = PloFindSwObject_thunk(psw, 4, oidAlo, ploContext);
        if (plo && FIsBasicDerivedFrom(plo, CID_SO)) palo = plo;
    }
    if (oidEyes != -1) {
        peyes = PsaaFromOid(oidEyes);
        if (peyes && !FIsBasicDerivedFrom(peyes, 0x8E)) peyes = 0;
    }
    if (palo) SetAloEyesClosed(palo, u);
    if (peyes) SetEyesClosed__FP4EYESf(peyes, u);
}
