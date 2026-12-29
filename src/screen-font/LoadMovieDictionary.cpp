#include "asmlabel.h"
#include "sly2.h"
#include "bislayout.h"
#include "blot.h"
#include "fbsprite.h"
struct SLOTHEAP;

#define SLOTHEAP_TAG_MOVIE 0x11
#define SLOTHEAP_TAG_FONT 0x13

extern int g_fLoadingFontDictionary; // a font's own dictionary is being read
extern void *PvAllocSlotheapClearImpl__FP8SLOTHEAP(SLOTHEAP *, int, int);
extern "C" void LoadMovieCharacter(BLOT *blot, BufferedStream *stream, void *owner, int characterCount, char *characters);

// Reads a dictionary of movie characters; their numbers start at 1.
extern "C" void LoadMovieDictionary(BLOT *blot, BufferedStream *stream, void *owner, int *count, void **characters)
{
    *count = stream->ReadU16();
    int tag = g_fLoadingFontDictionary ? SLOTHEAP_TAG_FONT : SLOTHEAP_TAG_MOVIE;
    *characters = PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)blot->palloc, (*count + 1) * MOVIE_CHARACTER_BYTES, tag);
    for (int index = 1; index <= *count; index++)
        LoadMovieCharacter(blot, stream, owner, *count, (char *)*characters);
}
