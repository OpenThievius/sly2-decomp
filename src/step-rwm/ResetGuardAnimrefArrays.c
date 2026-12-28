#include "m2c_macros.h"

struct STEPGUARD;
struct ANIMREF;
void ResetAnimrefArray(struct STEPGUARD *owner, struct ANIMREF *animrefs); /* extern */

void ResetGuardAnimrefArrays(s32 arg0) {
    ResetAnimrefArray((struct STEPGUARD *)arg0, (struct ANIMREF *)(arg0 + 0xC10));
    ResetAnimrefArray((struct STEPGUARD *)arg0, (struct ANIMREF *)(arg0 + 0x8D0));
    ResetAnimrefArray((struct STEPGUARD *)arg0, (struct ANIMREF *)(arg0 + 0xA70));
}
