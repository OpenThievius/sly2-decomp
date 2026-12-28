#include "sw.h"
#include "swfind.h"
#include "button.h"
extern "C" SW B_003DD490;
/* ASHLIST under its own name, so PostAshLoad keeps its symbol */
struct ASHLISTLOADED : ASHLIST {};

/* replaces each entry's object id with the object, taken out of the world */
extern "C" void PostAshLoad(ASHLISTLOADED *pashlist, void *pvContext)
{
    for (int ientry = 0; ientry < (s32)pashlist->count; ientry++) {
        ASHENTRY *pentry = &pashlist->aentry[ientry];
        LO *plo = PloFindSwObject_thunk(&B_003DD490, 4, pentry->oid, (LO *)pvContext);
        if (plo != 0) {
            pentry->plo = plo;
            plo->Remove();
        } else {
            pentry->plo = 0;
        }
    }
}
