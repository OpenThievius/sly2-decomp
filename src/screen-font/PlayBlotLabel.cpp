#include "blot.h"
#include "fbsprite.h"
extern "C" {
void PlayRootSpriteLabel(SPRITE *);
void SetBlotModal(void *, int);
void PlayBlotLabel(BLOT *self, int arg1) {
    PlayRootSpriteLabel((SPRITE *)self->asprite);
    self->Slot21(1);
    if (self->modal != 0) {
        SetBlotModal(self, 0);
    }
    self->cur = arg1;
}
}
