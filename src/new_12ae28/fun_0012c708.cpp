#include "acr.h"
extern "C" {
int func_0012C708(ACRAXIS *pacr, float time) {
    int last = pacr->ckey - 1;
    int index;
    for (index = 1; index < last; index++) {
        if (time < pacr->atime[index])
            break;
    }
    return index;
}
}
