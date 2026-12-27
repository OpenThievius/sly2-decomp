#include "blot.h"
#include "sly2.h"
#include "fbsprite.h"
extern "C" void StopRootSprite(SPRITE *);
extern "C" void SetBlotModal(BLOT*, int);

// Stops the root sprite, leaves the modal list and forgets the label.
extern "C" void StopBlotLabel(BLOT* blot)
{
    StopRootSprite((SPRITE *)blot->asprite);
    if (blot->modal != 0)
        SetBlotModal(blot, BLOT_MODAL_NONE);
    blot->Slot21(0);
    blot->HandleSpliceEvent(6, 0, 0, 0, 0);
    blot->labelTime = 0;
    blot->cur = -1;
}
