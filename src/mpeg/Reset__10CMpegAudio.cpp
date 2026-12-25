// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"

/* CMpegAudio::state */
enum {
    MOVIE_STREAM_CLOSED = 0,
    MOVIE_STREAM_HEADER = 1
};

extern "C" void snd_ResetMovieSound();

void CMpegAudio::Reset()
{
    if (state != MOVIE_STREAM_CLOSED) {
        snd_ResetMovieSound();
        state = MOVIE_STREAM_HEADER;
        idStream = -1;
        qHeader.Reset();
        qData.Reset();
        qIop.Reset();
    }
}
