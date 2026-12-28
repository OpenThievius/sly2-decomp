#include "fbsprite.h"

struct RTALO;
extern "C" void PlaceSpriteInstance(SPRITE *, int, int, AFFINE2D *, RGBA *, RGBA *);
extern "C" void *PloFindMovieObject(int);
extern "C" ROGWINDOW *RtAlo_Show(RTALO *);

// Puts a character in a slot: a sprite starts an instance, a window looks up the object it shows.
extern "C" void PlaceMovieCharacter(MOVIECHAR *character, SLOT *slot, AFFINE2D *transform, RGBA *addColor, RGBA *mulColor)
{
    slot->pchar = character;
    switch (character->type) {
    case MOVIE_CHARACTER_SPRITE: {
        int instanceIndex = IinstFindFreeSprite(&((SPRITE *)character->pblot->asprite)[character->id]);
        slot->iinst = instanceIndex;
        RGBA add = *addColor;
        RGBA mul = *mulColor;
        PlaceSpriteInstance(&((SPRITE *)character->pblot->asprite)[character->id], ROOT_SPRITE_LABEL, instanceIndex, transform, &add, &mul);
        break;
    }
    case MOVIE_CHARACTER_WINDOW:
        if (character->id != -1) {
            void *object = PloFindMovieObject(character->id);
            if (object) character->pwindow = RtAlo_Show((RTALO *)object);
        }
        break;
    }
}
