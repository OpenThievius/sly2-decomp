struct STEPGUARD;
extern "C" {
#include "stepguard.h"
struct SW;
extern SW g_sw;
extern int D_002C3D10[];
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
void AddGuardIgnoredClass(STEPGUARD *guard, int cid);
}
extern "C" void AddGuardIgnoredSpecialClasses(STEPGUARD *pguard)
{
    for (unsigned i = 0; i < 5; i++) {
        int cid = D_002C3D10[i];
        if (CploFindSwObjectsByClass(&g_sw, 0x605, cid, 0, 0, 0) != 0)
            AddGuardIgnoredClass(pguard, cid);
    }
}
