#include "asmlabel.h"
#include "sly2.h"
struct SLOTHEAP;
struct BLOT { u8 unknown_0x0[0xC4]; SLOTHEAP *heap; };
struct BufferedStream { unsigned short ReadU16() SLY2_ASM_LABEL("ReadBufferedU16"); };

#define MOVIE_CHARACTER_BYTES 0x40
#define SLOTHEAP_TAG_MOVIE 0x11
#define SLOTHEAP_TAG_FONT 0x13

extern int D_002C40A4; // a font's own dictionary is being read
extern void *PvAllocSlotheapClearImpl__FP8SLOTHEAP(SLOTHEAP *, int, int);
extern "C" void LoadMovieCharacter(BLOT *, BufferedStream *, void *, int, void *);

// Reads a dictionary of movie characters; their numbers start at 1.
void LoadMovieDictionary(BLOT *blot, BufferedStream *stream, void *owner, int *count, void **characters)
{
    *count = stream->ReadU16();
    int tag = D_002C40A4 ? SLOTHEAP_TAG_FONT : SLOTHEAP_TAG_MOVIE;
    *characters = PvAllocSlotheapClearImpl__FP8SLOTHEAP(blot->heap, (*count + 1) * MOVIE_CHARACTER_BYTES, tag);
    for (int index = 1; index <= *count; index++)
        LoadMovieCharacter(blot, stream, owner, *count, *characters);
}
