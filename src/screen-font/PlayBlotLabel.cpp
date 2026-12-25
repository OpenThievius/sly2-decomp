#include "blot.h"
#include "fbsprite.h"
extern "C" {
void PlayRootSpriteLabel(SPRITE *);
void SetBlotModal(void *, int);

// Starts the root sprite on a label and, for a modal blot, joins the modal list.
void PlayBlotLabel(BLOT *blot, int label) {
    PlayRootSpriteLabel((SPRITE *)blot->asprite);
    blot->Slot21(1);
    if (blot->modal != 0) {
        SetBlotModal(blot, 0);
    }
    blot->cur = label;
}
}
