#include "guard.h"
#include "stepguard.h"
extern "C" void BindAnimref(ANIMREF *animref, STEPGUARD *owner);
extern "C" void BindAnimrefArray(STEPGUARD *owner, ANIMREF* animrefs) {
    for (int index = 0; index < 26; index++) {
        BindAnimref(&animrefs[index], owner);
    }
}
