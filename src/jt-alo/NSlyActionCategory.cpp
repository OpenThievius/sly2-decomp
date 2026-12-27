#include "sly.h"
extern "C" {
int func_00143C78(JT *, void *);
int NSlyActionCategory(SLY *psly) {
    if (psly->field_0x204 != 0)
        return 0;
    switch (psly->jts) {
    case 13:
    case 14:
        return 1;
    case 24:
        return 0xF;
    case 3:
    case 8:
    case 21:
    case 22:
        return 0;
    default:
        return func_00143C78(psly, psly);
    }
}
}
