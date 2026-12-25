// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"
extern "C" void snd_InitMovieSound(int, int, int, int, int);
extern "C" void CQueueOutputIop_Update(CQueueOutputIop *);

/* CMpegAudio::state */
enum {
    MOVIE_STREAM_FILLING = 2,
    MOVIE_STREAM_PLAYING = 3
};

#define AUDIO_FORMAT_CHANNEL_BLOCKS 0x10 /* the audio goes to the IOP in 1 KiB blocks of one channel */

/* Feeds the IOP from the data queue; the sound starts once the IOP's buffer is full. */
void CMpegAudio::Update()
{
    switch (state) {
    case MOVIE_STREAM_FILLING:
        qData.CbDrain(qIop.cbFree, (CQueueOutput *)&qIop);
        if (qIop.cbFree == 0) {
            if (qIop.wfmt == AUDIO_FORMAT_CHANNEL_BLOCKS)
                snd_InitMovieSound(qIop.pbIop, 0x1000, 0, qIop.rate, qIop.cChannel);
            else
                snd_InitMovieSound(qIop.pbIop, qIop.cbBuffer, qIop.pbIop, 0, 0);
            state = MOVIE_STREAM_PLAYING;
        }
        break;
    case MOVIE_STREAM_PLAYING: {
        CQueueOutputIop *queue = &qIop;
        CQueueOutputIop_Update(queue);
        qData.CbDrain(qIop.cbFree, (CQueueOutput *)queue);
        break;
    }
    }
}
