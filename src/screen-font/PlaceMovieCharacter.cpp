#include "fbsprite.h"

extern "C" int IinstFindFreeSprite(void *);
extern "C" void PlaceSpriteInstance(void *, int, int, void *, RGBA *, RGBA *);
extern "C" void *func_001BEED8(int);
extern "C" ROGWINDOW *func_001BEB28(void *);

#define ROOT_SPRITE_LABEL 0x314 // the label that stands for the blot's root sprite

// MOVIECHAR::type
enum MovieCharacterKind {
    MOVIE_CHARACTER_SHAPE = 1,
    MOVIE_CHARACTER_TEXT = 3,
    MOVIE_CHARACTER_SPRITE = 4,
    MOVIE_CHARACTER_WINDOW = 6, // what a window's camera sees
    MOVIE_CHARACTER_BITMAP = 7
};

// Puts a character in a slot: a sprite starts an instance, a window looks up the object it shows.
extern "C" void PlaceMovieCharacter(MOVIECHAR *character, SLOT *slot, void *transform, RGBA *addColor, RGBA *mulColor)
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
            if (object) character->pwindow = func_001BEB28(object);
        }
        break;
    }
}
