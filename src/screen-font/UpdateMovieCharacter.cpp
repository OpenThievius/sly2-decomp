#include "fbsprite.h"

#define MOVIE_CHARACTER_SPRITE 4 // MOVIECHAR::type

extern "C" void UpdateSpriteInstance(float, SPRITE *, int, AFFINE2D *, RGBA *, RGBA *);

// Advances the character in a slot; only a sprite moves.
extern "C" void UpdateMovieCharacter(MOVIECHAR *character, SLOT *slot, float dt, AFFINE2D *transform, RGBA *addColor, RGBA *mulColor)
{
    if (character->type == MOVIE_CHARACTER_SPRITE) {
        RGBA add = *addColor;
        RGBA mul = *mulColor;
        SPRITE *sprites = (SPRITE *)character->pblot->asprite;
        UpdateSpriteInstance(dt, &sprites[character->id], slot->iinst, transform, &add, &mul);
    }
}
