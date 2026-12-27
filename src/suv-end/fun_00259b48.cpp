#include "lo.h"
extern "C" {
void func_00259B48(BASIC **ppbasic, BASIC *pbasic) {
    if (pbasic != 0)
        pbasic->OnAdd();
    BASIC *pbasicOld = *ppbasic;
    if (pbasicOld != 0)
        pbasicOld->Slot2();
    *ppbasic = pbasic;
}
}
