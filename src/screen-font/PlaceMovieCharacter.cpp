#include "fbsprite.h"

struct RTALO;
extern "C" int IinstFindFreeSprite(SPRITE *);
extern "C" void PlaceSpriteInstance(SPRITE *, int, int, AFFINE2D *, RGBA *, RGBA *);
extern "C" void *func_001BEED8(int);
extern "C" ROGWINDOW *func_001BEB28(RTALO *);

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
            void *object = func_001BEED8(character->id);
            if (object) character->pwindow = func_001BEB28((RTALO *)object);
        }
        break;
    }
}
