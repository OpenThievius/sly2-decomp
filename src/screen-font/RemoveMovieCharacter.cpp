#include "fbsprite.h"
#include "sly2.h"
struct RTALO;
extern "C" void RtAlo_Hide(RTALO *);
extern "C" void ClearMovieSlot(SLOT*);

// Takes a character out of its slot and clears the slot.
extern "C" void RemoveMovieCharacter(MOVIECHAR* character, SLOT* slot)
{
    switch (character->type) {
    case MOVIE_CHARACTER_SPRITE:
        StopSpriteInstance(&((SPRITE *)character->pblot->asprite)[character->id], slot->iinst);
        break;
    case MOVIE_CHARACTER_WINDOW:
        if (character->pwindow != 0) {
            void *cameraObject = character->pwindow->pcamobj;
            if (cameraObject != 0)
                RtAlo_Hide((RTALO *)cameraObject);
            character->pwindow = 0;
        }
        break;
    }
    ClearMovieSlot(slot);
}
