// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "cmpeg.h"

extern "C" int sceMpegGetPicture(void *, void *, int);
extern "C" void UploadMovieFrame(CMpeg *);
extern "C" void DrawMpegFrame(CMpeg *);
extern "C" void FlushCache(int);
extern "C" void SignalSema(int);

/* CMpeg::pending: the display thread's step */
enum {
    MOVIE_THREAD_IDLE = 0,
    MOVIE_THREAD_UPLOADING = 1
};

/* where the parts of the movie buffer (CMpeg::pbBuffer) are */
#define MOVIE_BUFFER_PICTURE 0x285A80
#define MACROBLOCKS_MAX 0x5CD

/* Decodes the next picture once the display thread has sent the last one, builds the packets that show it and wakes the thread; feeds
   the rings while it waits. */
void CMpeg::Update()
{
    while (pending == MOVIE_THREAD_UPLOADING)
        FeedMovieDecoder(this, 0);
    int result = sceMpegGetPicture(sdk, pbBuffer + MOVIE_BUFFER_PICTURE, MACROBLOCKS_MAX);
    if (result >= 0) {
        if (skipDraw == 0) {
            tPicture = g_2dded0.tReal;
            UploadMovieFrame(this);
            DrawMpegFrame(this);
            FlushCache(0);
        }
        while (pending != MOVIE_THREAD_IDLE)
            FeedMovieDecoder(this, 0);
        SignalSema(sema);
        audio.Update();
    }
}
