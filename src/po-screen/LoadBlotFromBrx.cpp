// SPDX-License-Identifier: GPL-3.0-or-later
#include "blot.h"
#include "alloc.h"

extern "C" void LoadLoFromBrx(LO *plo, BufferedStream *pbis);
extern "C" int ReadBufferedS8(BufferedStream *stream);
extern "C" float ReadBufferedFloat(BufferedStream *stream);
extern "C" u32 ReadBufferedU32(BufferedStream *stream);
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" int ReadBufferedBlock64(void *stream, void *destination);
extern "C" void AppendSlEntry(SL *psl, void *pv);
extern "C" void LoadMovieDictionary(void *, BufferedStream *, void *, void *, void *);
extern "C" void LoadMovieSprites(BLOT *blot, BufferedStream *stream, BLOT *movie);
extern "C" char g_arenaBlotStream[], g_sw_slStream[], g_arenaBlotMovie[];

extern "C" void LoadBlotFromBrx(BLOT *blot, BufferedStream *stream) {
    blot->labelVisible = 0x310;
    blot->labelAppear = 0x30F;
    blot->labelDisappear = 0x311;
    LoadLoFromBrx(blot, stream);
    int fStreamed = ReadBufferedS8(stream);
    blot->dwell = ReadBufferedFloat(stream);
    blot->height = ReadBufferedU32(stream);
    blot->width = ReadBufferedU32(stream);
    blot->field_0xBC = ReadBufferedU32(stream);
    if (fStreamed) {
        blot->blots = BLOT_STATE_RELEASED;
        ALLOCREQ request;
        request.cb = sizeof(BLOTSTREAM);
        request.cbAlign = 0x10;
        blot->palloc = g_arenaBlotStream;
        BLOTSTREAM *pstream = (BLOTSTREAM *)AllocateZeroedFrontMemory(&request);
        blot->pstream = pstream;
        pstream->pblot = blot;
        ReadBufferedBlock64(stream, blot->pstream);
        AppendSlEntry((SL *)g_sw_slStream, blot->pstream);
    } else {
        blot->blots = BLOT_STATE_HIDDEN;
        blot->palloc = g_arenaBlotMovie;
        LoadMovieDictionary(blot, stream, blot, &blot->field_0x50, &blot->achar);
        LoadMovieSprites(blot, stream, blot);
    }
    blot->cur = -1;
}
