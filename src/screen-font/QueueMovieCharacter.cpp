#include "fbsprite.h"
// MOVIECHAR::type
enum MovieCharacterKind {
    MOVIE_CHARACTER_SHAPE = 1,
    MOVIE_CHARACTER_TEXT = 3,
    MOVIE_CHARACTER_SPRITE = 4,
    MOVIE_CHARACTER_WINDOW = 6, // what a window's camera sees
    MOVIE_CHARACTER_BITMAP = 7
};

extern "C" {
void PrependSlEntry(SL *, void *);
void func_002185F8(SPRITE *, int, int, MOVIECHAR *);

// Queues a slot to be drawn: a sprite queues its own slots, anything else goes on its blot's list.
void QueueMovieCharacter(MOVIECHAR *character, SLOT *slot, int flag) {
    switch (character->type) {
    case MOVIE_CHARACTER_SPRITE:
        func_002185F8(&((SPRITE *)character->pblot->asprite)[character->id], slot->iinst, slot->flag, character);
        return;
    case MOVIE_CHARACTER_SHAPE:
    case MOVIE_CHARACTER_TEXT:
    case MOVIE_CHARACTER_WINDOW:
    case MOVIE_CHARACTER_BITMAP:
        slot->flag = flag;
        PrependSlEntry(&character->pblot->sl, slot);
    default:
        return;
    }
}
}
