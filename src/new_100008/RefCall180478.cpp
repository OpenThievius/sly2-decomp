#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SOHITTURNER;
struct SO;
extern "C" void SoHitTurner_SetIgnore(SOHITTURNER *, SO *psoIgnore);

extern "C" CRef RefCall180478(SOHITTURNER *psohit, int count, CRef *args)
{
    int aotyp[1] = {0x2030};
    SO *psoIgnore;
    RefSetArgsFromSplice(1, args, aotyp, &psoIgnore);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SoHitTurner_SetIgnore(psohit, psoIgnore);
    return ref;
}
