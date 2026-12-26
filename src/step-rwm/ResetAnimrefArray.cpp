#include "guard.h"
extern "C" void ResetAnimref(ANIMREF* animref, void* owner);
extern "C" void ResetAnimrefArray(void* owner, ANIMREF* animrefs) {
    for (int index = 0; index < 26; index++) {
        ResetAnimref(&animrefs[index], owner);
    }
}
