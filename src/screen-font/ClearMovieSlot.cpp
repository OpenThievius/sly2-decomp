#include "types.h"
#include "fbsprite.h"

#define NEUTRAL_ADD 0x7F7F7F7F // adds nothing: 0x7F is the zero of each byte
#define NEUTRAL_MUL 0xFFFFFFFF // leaves the color as it is
#define COLOR_WORD(color) (*(u32 *)&(color))

extern "C" {
extern AFFINE2D RO_002A3A10; // the identity
void ClearSle(void *);

// Empties a slot: no character, no mask and neutral colors.
void ClearMovieSlot(SLOT *slot) {
    slot->pchar = 0;
    slot->pxfTo = 0;
    slot->pxfFrom = &RO_002A3A10;
    COLOR_WORD(slot->rgbaAdd) = NEUTRAL_ADD;
    COLOR_WORD(slot->rgbaMul) = NEUTRAL_MUL;
    COLOR_WORD(slot->rgbaAddFrom) = NEUTRAL_ADD;
    COLOR_WORD(slot->rgbaMulFrom) = NEUTRAL_MUL;
    COLOR_WORD(slot->rgbaAddTo) = NEUTRAL_ADD;
    slot->iinst = 0;
    COLOR_WORD(slot->rgbaMulTo) = NEUTRAL_MUL;
    slot->idDepth = -1;
    slot->maskMode = 0;
    slot->tUpdated = 0;
    slot->tFrom = 0;
    slot->tTo = 0;
    ClearSle(&slot->pslNext);
}
}
