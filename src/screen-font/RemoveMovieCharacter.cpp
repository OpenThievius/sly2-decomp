#include "fbsprite.h"
#include "sly2.h"
extern "C" void StopSpriteInstance(SPRITE*, int);
extern "C" void func_001BED18(void*);
extern "C" void ClearMovieSlot(SLOT*);

// MOVIECHAR::type
enum MovieCharacterKind {
    MOVIE_CHARACTER_SHAPE = 1,
    MOVIE_CHARACTER_TEXT = 3,
    MOVIE_CHARACTER_SPRITE = 4,
    MOVIE_CHARACTER_WINDOW = 6, // what a window's camera sees
    MOVIE_CHARACTER_BITMAP = 7
};

// Takes a character out of its slot and clears the slot.
extern "C" void RemoveMovieCharacter(MOVIECHAR* character, SLOT* slot)
{
    switch (character->type) {
    case MOVIE_CHARACTER_SPRITE:
        StopSpriteInstance(&((SPRITE *)character->pblot->asprite)[character->id], slot->iinst);
        break;
    case MOVIE_CHARACTER_WINDOW:
        if (character->pwindow != 0) {
            void* cameraObject = character->pwindow->pcamobj;
            if (cameraObject != 0)
                func_001BED18(cameraObject);
            character->pwindow = 0;
        }
        break;
    }
    ClearMovieSlot(slot);
}
