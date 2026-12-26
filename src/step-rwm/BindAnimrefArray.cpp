#include "guard.h"
extern "C" void BindAnimref(ANIMREF* animref, void* owner);
extern "C" void BindAnimrefArray(void* owner, ANIMREF* animrefs) {
    for (int index = 0; index < 26; index++) {
        BindAnimref(&animrefs[index], owner);
    }
}
