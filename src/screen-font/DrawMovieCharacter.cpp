#include "fbsprite.h"
#include "shapecharacter.h"

extern "C" {
void DrawMovieBitmapCharacter(void *, AFFINE2D *, SHAPEPARAM *);
void DrawMovieShapeCharacter(SHAPECHARACTER *pcharacter, AFFINE2D *pmatrix, SHAPEPARAM *pparam, int fFade);
void DrawMovieTextCharacter(void *, AFFINE2D *, SHAPEPARAM *);

void DrawMovieCharacter(MOVIECHAR *character, AFFINE2D *transform, SHAPEPARAM *param, int fFade) {
    switch (character->type) {
    case MOVIE_CHARACTER_TEXT:
        DrawMovieTextCharacter(character, transform, param);
        break;
    case MOVIE_CHARACTER_SHAPE:
        DrawMovieShapeCharacter((SHAPECHARACTER *)character, transform, param, fFade);
        break;
    case MOVIE_CHARACTER_WINDOW:
    case MOVIE_CHARACTER_BITMAP:
        DrawMovieBitmapCharacter(character, transform, param);
        break;
    case MOVIE_CHARACTER_FONT:
        break;
    }
}
}
