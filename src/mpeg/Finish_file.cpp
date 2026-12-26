// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X1B4140-0X1B4438: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The end of a movie (CMpeg::Finish) and the feeding of its rings (FeedMovieDecoder).
#include "splicesizes.h"
#include "sly2.h"
#include "types.h"
#include "cmpeg.h"

#define STATIC_INIT_PRIORITY 0xFFFF

extern "C" s32 func_0024B590(void *);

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
    func_0024B590(decoder);
    func_0024B530(decoder);
    while (pending != MOVIE_THREAD_IDLE) { }
    g_2dedbc = DISPLAY_FIELD_MODE_FLIP_IN_VBLANK;
}

/* the stream the movie is read from: its window is [ibCur, cbEnd) from pbBase */
struct CBinaryAsyncStream { u8 unknown_0x0[0x1C]; int cbEnd; int pbBase; int ibCur; int fMore; };

extern "C" void FlushCache(int);

extern "C" int SceMpegDemuxPss(void *, int, int);

extern "C" void PumpStreamReader(CBinaryAsyncStream *);

extern "C" void ConsumeStreamBytes(CBinaryAsyncStream *, int);

/* Hands what the stream has read to the demuxer, which fills the video and audio rings; with wait set, waits for the disc when there is
   nothing yet. */
int FeedMovieDecoder(CMpeg *mpeg, int wait)
{
    int available = mpeg->pbas->cbEnd - mpeg->pbas->ibCur;
    if (available == 0) {
        do {
            if (mpeg->pbas->fMore == 0)
                return MOVIE_FEED_END;
            PumpStreamReader(mpeg->pbas);
            available = mpeg->pbas->cbEnd - mpeg->pbas->ibCur;
            if (available != 0)
                goto demux;
        } while (wait != 0);
        return MOVIE_FEED_TAKEN;
    }
demux:
    FlushCache(0);
    int consumed = SceMpegDemuxPss(mpeg->sdk, mpeg->pbas->pbBase + mpeg->pbas->ibCur, available);
    ConsumeStreamBytes(mpeg->pbas, consumed);
    if (consumed != 0)
        return MOVIE_FEED_TAKEN;
    if (mpeg->qVideo.cbFree >= available) {
        if (mpeg->audio.qData.cbFree >= available)
            return MOVIE_FEED_END;
    }
    return MOVIE_FEED_RINGS_FULL;
}

extern "C" {
/* Whether a movie plays. */
s32 IsMoviePlaying(CMpeg *mpeg) {
    return mpeg->pbas != 0;
}
}

extern "C" {
s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);

extern s32 B_002DD2E0;

extern s32 B_002DD2E4;

extern s32 B_002DD2E8;

extern s32 B_002DD2EC;

extern s32 B_002DD2F0;

extern s32 B_002DD2F4;

extern s32 B_004520A8;

extern s32 B_004520D0;

extern s32 B_004520F8;

extern s32 B_00452120;

extern s32 B_00452148;

extern s32 B_00452170;

extern s32 D_002D4240;

extern s32 *g_2f68a0;

#ifdef VERSION_EU
/* PAL's own string table for the movies' subtitles: its entries, the list of ids they are and the buffer they are read into */
struct STRINGTABLE { s32 count; void *entries; s32 bufferSize; char *buffer; };

extern STRINGTABLE B_002FDAB0;
extern char B_002FDD08[];
extern char D_002C75C8[];

#define MOVIE_STRING_COUNT 8
#define MOVIE_STRING_BYTES 0x400
#endif

/* The static initializer: counts this file in as a user of each script node heap; the first user creates the heap. */
void StaticInitMpeg(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
#ifdef VERSION_EU
        B_002FDAB0.count = MOVIE_STRING_COUNT;
        B_002FDAB0.entries = D_002C75C8;
        B_002FDAB0.bufferSize = MOVIE_STRING_BYTES;
        B_002FDAB0.buffer = B_002FDD08;
#endif
        g_2f68a0 = &D_002D4240;
        if (++B_002DD2E0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++B_002DD2E4 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2E8 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        if (++B_002DD2EC == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        if (++B_002DD2F0 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++B_002DD2F4 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
}

extern "C" {

void GlobalCtorMpeg(void) {
    StaticInitMpeg(1, STATIC_INIT_PRIORITY);
}
}
