#include "fbsprite.h"
extern "C" {
void PrependSlEntry(SL *, void *);
void func_002185F8(SPRITE *, int, int);

// Queues a slot to be drawn: a sprite queues its own slots, anything else goes on its blot's list.
void QueueMovieCharacter(MOVIECHAR *character, SLOT *slot, int fFade) {
    switch (character->type) {
    case MOVIE_CHARACTER_SPRITE:
        func_002185F8(&((SPRITE *)character->pblot->asprite)[character->id], slot->iinst, slot->flag);
        return;
    case MOVIE_CHARACTER_SHAPE:
    case MOVIE_CHARACTER_TEXT:
    case MOVIE_CHARACTER_WINDOW:
    case MOVIE_CHARACTER_BITMAP:
        slot->flag = fFade;
        PrependSlEntry(&character->pblot->sl, slot);
    default:
        return;
    }
}
}
