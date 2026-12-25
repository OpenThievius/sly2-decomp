// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cmpeg.h"

#define MOVIE_QUEUE_LENGTH 4

/* Queues a movie, unless it has no file on the disc or the queue is full. */
extern "C" void QueueMovie(CMpeg *mpeg, const MOVIE *movie)
{
    if (movie != 0) {
        if (movie->field_0x4 != movie->field_0x3C) {
            unsigned count = mpeg->cmovie;
            if (count < MOVIE_QUEUE_LENGTH) {
                mpeg->amovie[count] = *movie;
                mpeg->cmovie = count + 1;
            }
        }
    }
}
