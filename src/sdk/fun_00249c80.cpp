#include "mathbits.h"
extern "C" {
int isnan(double x) {
    int hx, lx;
    EXTRACT_WORDS(hx, lx, x);
    hx &= 0x7fffffff;
    hx |= (unsigned int)(lx | (-lx)) >> 31;
    hx = 0x7ff00000 - hx;
    return ((unsigned int)(hx)) >> 31;
}
}
