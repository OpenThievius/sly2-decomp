#include "lo.h"
extern "C" {
void SetBasicRef(BASIC **ppbasic, BASIC *pbasic) {
    if (pbasic != 0)
        pbasic->OnAdd();
    BASIC *pbasicOld = *ppbasic;
    if (pbasicOld != 0)
        pbasicOld->Slot2();
    *ppbasic = pbasic;
}
}
