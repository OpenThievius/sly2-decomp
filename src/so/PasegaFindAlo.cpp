#include "sw.h"
#include "asega.h"
#include "sly2.h"
extern SW B_003DD490;


ASEGA *PasegaFindAlo(void *plo, int id) {
    VECTOR local;
    ASEGA *ppasega;
    for (ppasega = ((ASEGA *)B_003DD490.dlAsega.head); ppasega != 0; ppasega = ppasega->pasegaNextAll) {
        if (ppasega->paloRoot == plo && (id == -1 || ppasega->paseg->oid == id))
            return ppasega;
    }
    return 0;
}
