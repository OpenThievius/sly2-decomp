#include "guard.h"
extern "C" void CloneAnimref(ANIMREF *);
extern "C" void CloneAnimrefArray(void *unused, ANIMREF *refs) {
    int remaining = 0x19;
    do {
        remaining -= 1;
        CloneAnimref(refs);
        refs += 1;
    } while (remaining >= 0);
}
