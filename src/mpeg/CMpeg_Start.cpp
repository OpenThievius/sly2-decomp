/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "cmpeg.h"
#include "ee.h"
extern "C" {
extern int B_002E1E54; /* the language: its audio is the track of number B_002E1E54 + 1 */
extern int g_2dedbc;
int CMpeg_CbDemuxed(CMpeg *, int);
int sceMpegInit();
s32 sceMpegCreate(void *, void *, int);
void *sceMpegAddStrCallback(void *, int, int, void *, CMpeg *);
s32 sceMpegAddCallback(void *, int, void *, CMpeg *);
s32 FMpegAcceptVideo__FP7sceMpegP16sceMpegCbDataStrP5CMpeg();
void FMpegAcceptAudio__FP7sceMpegP16sceMpegCbDataStrP5CMpeg();
int FMpegDecodeVideo__FP7sceMpegP13sceMpegCbDataP5CMpeg();
int FMpegBackground();
s32 func_001B3508();
}

/* the program stream's streams, as sceMpegAddStrCallback numbers them, and the decoder's callbacks */
enum {
    STREAM_VIDEO = 0,
    STREAM_AUDIO = 2,
    STREAM_LANGUAGE_AUDIO = 3
};

enum {
    DECODER_ERROR = 0,
    DECODER_STALL = 1,             /* it waits for input */
    DECODER_COLOR_CONVERSION = 4   /* it converts a picture: time for something else */
};

/* g_2dedbc: what the vertical blank does to the display */
enum {
    DISPLAY_FIELD_MODE_OFF = 0
};

/* what CMpeg_CbDemuxed gives */
enum {
    MOVIE_FEED_TAKEN = 0
};

#define VIDEO_RING_BYTES 0x40000
#define DECODER_WORK_BYTES 0x1ADA60
/* where the parts of the movie buffer (CMpeg::pbBuffer) are */
#define MOVIE_BUFFER_DECODER_WORK 0x98000
#define MOVIE_BUFFER_VIDEO_RING 0x245A80

/* Sets a movie up from its open stream: the video ring, the audio, the decoder and its callbacks; then fills the rings. */
void CMpeg_Start(CMpeg *mpeg, CBinaryAsyncStream *stream)
{
    mpeg->pbas = stream;
    mpeg->tPicture = 0;
    void *decoder = mpeg->sdk;
    mpeg->qVideo.Init(VIDEO_RING_BYTES, (void *)EE_UNCACHED(mpeg->pbBuffer + MOVIE_BUFFER_VIDEO_RING));
    mpeg->audio.Init();
    sceMpegInit();
    sceMpegCreate(decoder, mpeg->pbBuffer + MOVIE_BUFFER_DECODER_WORK, DECODER_WORK_BYTES);
    sceMpegAddStrCallback(decoder, STREAM_VIDEO, 0, (void *)FMpegAcceptVideo__FP7sceMpegP16sceMpegCbDataStrP5CMpeg, mpeg);
    sceMpegAddStrCallback(decoder, STREAM_AUDIO, 0, (void *)FMpegAcceptAudio__FP7sceMpegP16sceMpegCbDataStrP5CMpeg, mpeg);
    sceMpegAddStrCallback(decoder, STREAM_LANGUAGE_AUDIO, 0, (void *)FMpegAcceptAudio__FP7sceMpegP16sceMpegCbDataStrP5CMpeg, mpeg);
    sceMpegAddStrCallback(decoder, STREAM_AUDIO, B_002E1E54 + 1, (void *)FMpegAcceptAudio__FP7sceMpegP16sceMpegCbDataStrP5CMpeg, mpeg);
    sceMpegAddStrCallback(decoder, STREAM_LANGUAGE_AUDIO, B_002E1E54 + 1, (void *)FMpegAcceptAudio__FP7sceMpegP16sceMpegCbDataStrP5CMpeg, mpeg);
    sceMpegAddCallback(decoder, DECODER_STALL, (void *)FMpegDecodeVideo__FP7sceMpegP13sceMpegCbDataP5CMpeg, mpeg);
    sceMpegAddCallback(decoder, DECODER_COLOR_CONVERSION, (void *)FMpegBackground, mpeg);
    sceMpegAddCallback(decoder, DECODER_ERROR, (void *)func_001B3508, mpeg);
    int feedResult;
    do {
        feedResult = CMpeg_CbDemuxed(mpeg, 1);
    } while (feedResult == MOVIE_FEED_TAKEN);
    g_2dedbc = DISPLAY_FIELD_MODE_OFF;
}
