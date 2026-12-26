#include "acr.h"
extern "C" {
int func_0012C708(ACRAXIS *self, float value) {
    int index = 1;
    int limit = self->ckey - 1;
    while (index < limit) {
        if (value < self->atime[index]) break;
        index++;
    }
    return index;
}
}
