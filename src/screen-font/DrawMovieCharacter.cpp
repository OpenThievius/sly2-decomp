#include "fbsprite.h"

// MOVIECHAR::type
enum MovieCharacterKind {
    MOVIE_CHARACTER_SHAPE = 1,
    MOVIE_CHARACTER_TEXT = 3,
    MOVIE_CHARACTER_SPRITE = 4,
    MOVIE_CHARACTER_WINDOW = 6, // what a window's camera sees
    MOVIE_CHARACTER_BITMAP = 7,
    MOVIE_CHARACTER_FONT = 8
};

extern "C" {
void DrawMovieBitmapCharacter(void *, void *, void *, void *);
void DrawMovieShapeCharacter(void *, void *, void *, void *);
void DrawMovieTextCharacter(void *, void *, void *, void *);

void DrawMovieCharacter(MOVIECHAR *character, void *transform, void *context, void *fades) {
    switch (character->type) {
    case MOVIE_CHARACTER_TEXT:
        DrawMovieTextCharacter(character, transform, context, fades);
        break;
    case MOVIE_CHARACTER_SHAPE:
        DrawMovieShapeCharacter(character, transform, context, fades);
        break;
    case MOVIE_CHARACTER_WINDOW:
    case MOVIE_CHARACTER_BITMAP:
        DrawMovieBitmapCharacter(character, transform, context, fades);
        break;
    case MOVIE_CHARACTER_FONT:
        break;
    }
}
}
