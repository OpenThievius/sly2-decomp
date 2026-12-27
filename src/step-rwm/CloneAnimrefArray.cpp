#include "guard.h"
extern "C" void CloneAnimref(ANIMREF *);
extern "C" void CloneAnimrefArray(void *unused, ANIMREF *refs) {
    for (int index = 0; index < 26; index++) {
        CloneAnimref(&refs[index]);
    }
}
