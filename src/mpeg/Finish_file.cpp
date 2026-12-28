// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X1B4140-0X1B4438: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The end of a movie (CMpeg::Finish) and the feeding of its rings (FeedMovieDecoder).
#include "slotheaps.h"
#include "splicesizes.h"
#include "sly2.h"
#include "types.h"
#include "stringtable.h"
#include "cmpeg.h"

#define STATIC_INIT_PRIORITY 0xFFFF

struct MPEGHANDLE;
extern "C" s32 func_0024B590(MPEGHANDLE *handle);

extern "C" int func_0024B530(void *);

extern int g_2dedbc;

/* g_2dedbc: what the vertical blank does to the display */
enum {
    DISPLAY_FIELD_MODE_FLIP_IN_VBLANK = 3
};

/* CMpeg::pending: the display thread's step */
enum {
    MOVIE_THREAD_IDLE = 0
};

/* what FeedMovieDecoder gives */
enum {
    MOVIE_FEED_TAKEN = 0,
    MOVIE_FEED_RINGS_FULL = 1,
    MOVIE_FEED_END = 2
};

/* Stops the sound and the decoder and waits until the display thread is idle. */
void CMpeg::Finish()
{
    pbas = 0;
    void *decoder = sdk;
    tPicture = 0;
    audio.Reset();
    audio.Close();
    func_0024B590((MPEGHANDLE *)decoder);
    func_0024B530(decoder);
    while (pending != MOVIE_THREAD_IDLE) { }
    g_2dedbc = DISPLAY_FIELD_MODE_FLIP_IN_VBLANK;
}

/* the stream the movie is read from: its window is [ibCur, cbEnd) from pbBase */
struct CBinaryAsyncStream { u8 unknown_0x0[0x1C]; int cbEnd; int pbBase; int ibCur; int fMore; };

extern "C" void FlushCache(int);

extern "C" int sceMpegDemuxPss(void *, int, int);

extern "C" void PumpStreamReader(CBinaryAsyncStream *);

extern "C" void ConsumeStreamBytes(CBinaryAsyncStream *, int);

/* Hands what the stream has read to the demuxer, which fills the video and audio rings; with wait set, waits for the disc when there is
   nothing yet. */
int FeedMovieDecoder(CMpeg *mpeg, int wait)
{
    int available = mpeg->pbas->cbEnd - mpeg->pbas->ibCur;
    while (available == 0) {
        if (mpeg->pbas->fMore == 0)
            return MOVIE_FEED_END;
        PumpStreamReader(mpeg->pbas);
        available = mpeg->pbas->cbEnd - mpeg->pbas->ibCur;
        if (available == 0 && wait == 0)
            return MOVIE_FEED_TAKEN;
    }
    FlushCache(0);
    int consumed = sceMpegDemuxPss(mpeg->sdk, mpeg->pbas->pbBase + mpeg->pbas->ibCur, available);
    ConsumeStreamBytes(mpeg->pbas, consumed);
    if (consumed != 0)
        return MOVIE_FEED_TAKEN;
    if (mpeg->qVideo.cbFree >= available && mpeg->audio.qData.cbFree >= available)
        return MOVIE_FEED_END;
    return MOVIE_FEED_RINGS_FULL;
}

extern "C" {
/* Whether a movie plays. */
s32 IsMoviePlaying(CMpeg *mpeg) {
    return mpeg->pbas != 0;
}
}

extern "C" {
extern s32 g_cinitSlotheapPair;

extern s32 g_cinitSlotheapVarb;

extern s32 g_cinitSlotheapFrame;

extern s32 g_cinitSlotheapProc;

extern s32 g_cinitSlotheapSidebag;

extern s32 g_cinitSlotheapMethod;

extern s32 D_002D4240;

extern s32 *g_2f68a0;

#ifdef VERSION_EU

extern STRINGTABLE B_002FDAB0;
extern char B_002FDD08[];
struct STRINGENTRY;
extern STRINGENTRY D_002C75C8;

#define MOVIE_STRING_COUNT 8
#define MOVIE_STRING_BYTES 0x400
#endif

/* The static initializer: counts this file in as a user of each script node heap; the first user creates the heap. */
void StaticInitMpeg(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
#ifdef VERSION_EU
        B_002FDAB0.count = MOVIE_STRING_COUNT;
        B_002FDAB0.entries = &D_002C75C8;
        B_002FDAB0.bufferSize = MOVIE_STRING_BYTES;
        B_002FDAB0.buffer = B_002FDD08;
#endif
        g_2f68a0 = &D_002D4240;
        if (++g_cinitSlotheapPair == 1) {
            CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++g_cinitSlotheapVarb == 1) {
            CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, 0x10);
        }
        if (++g_cinitSlotheapFrame == 1) {
            CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, 0x10);
        }
        if (++g_cinitSlotheapProc == 1) {
            CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, 0x10);
        }
        if (++g_cinitSlotheapSidebag == 1) {
            CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++g_cinitSlotheapMethod == 1) {
            CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {

void GlobalCtorMpeg(void) {
    StaticInitMpeg(1, STATIC_INIT_PRIORITY);
}
}
