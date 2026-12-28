#include "guard.h"
#include "stepguard.h"
extern "C" void ResetAnimref(struct ANIMREF *ref, struct STEPGUARD *pguard);
extern "C" void ResetAnimrefArray(STEPGUARD *owner, ANIMREF* animrefs) {
    for (int index = 0; index < 26; index++) {
        ResetAnimref(&animrefs[index], owner);
    }
}
