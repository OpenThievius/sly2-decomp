#include "types.h"
struct BLOT;
extern "C" {
s32 func_00213928(BLOT *, s32);
s32 func_00213B00(BLOT *, s32);

// Changes which label a caller has playing on the blot, -1 for none: stops the current one and plays the new one.
void SwitchBlotLabel(BLOT *blot, s32 label, s32 *currentLabel) {
    s32 previous = *currentLabel;

    if (label != previous) {
        if (previous != -1) {
            func_00213928(blot, previous);
        }
        *currentLabel = label;
        if (label != -1) {
            func_00213B00(blot, label);
        }
    }
}
}
