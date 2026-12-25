#include "types.h"
struct BLOT;
extern "C" {
s32 StopBlotSpriteLabel(BLOT *, s32);
s32 PlayBlotSpriteLabel(BLOT *, s32);

// Changes which label a caller has playing on the blot, -1 for none: stops the current one and plays the new one.
void SwitchBlotSpriteLabel(BLOT *blot, s32 label, s32 *currentLabel) {
    s32 previous = *currentLabel;

    if (label != previous) {
        if (previous != -1) {
            StopBlotSpriteLabel(blot, previous);
        }
        *currentLabel = label;
        if (label != -1) {
            PlayBlotSpriteLabel(blot, label);
        }
    }
}
}
