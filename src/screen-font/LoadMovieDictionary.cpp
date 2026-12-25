#include "asmlabel.h"
#include "sly2.h"
struct SLOTHEAP;
struct BLOT { u8 unknown_0x0[0xC4]; SLOTHEAP *heap; };
struct BufferedStream { unsigned short ReadU16() SLY2_ASM_LABEL("ReadBufferedU16"); };
extern int D_002C40A4;
extern void *PvAllocSlotheapClearImpl__FP8SLOTHEAP(SLOTHEAP *, int, int);
extern "C" void LoadMovieCharacter(BLOT *, BufferedStream *, void *, int, void *);

void LoadMovieDictionary(BLOT *blot, BufferedStream *stream, void *owner, int *count, void **array)
{
    *count = stream->ReadU16();
    int tag = D_002C40A4 ? 0x13 : 0x11;
    *array = PvAllocSlotheapClearImpl__FP8SLOTHEAP(blot->heap, (*count + 1) << 6, tag);
    for (int index = 1; index <= *count; index++)
        LoadMovieCharacter(blot, stream, owner, *count, *array);
}
