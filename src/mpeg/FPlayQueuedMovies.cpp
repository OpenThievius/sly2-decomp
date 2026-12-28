// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "cmpeg.h"
extern "C" unsigned int GetFreeHeapBytes(int);
extern "C" MOVIESUBTITLE *PsubtitleFromMovie(MOVIE *);

/* where the parts of the movie buffer (CMpeg::pbBuffer) are */
#define MOVIE_BUFFER_SIZE 0x41FC00

/* Plays the queued movies and empties the queue; without the memory for a movie they are dropped. */
extern "C" int FPlayQueuedMovies(CMpeg *mpeg)
{
    if (mpeg->cmovie <= 0)
        return 0;
    if (GetFreeHeapBytes(1) < MOVIE_BUFFER_SIZE + 0x40) {
        mpeg->cmovie = 0;
        return 0;
    }
    for (int index = 0; index < mpeg->cmovie; index++) {
        MOVIE *movie = &mpeg->amovie[index];
        mpeg->psubtitle = PsubtitleFromMovie(movie);
        do {
            mpeg->Execute(movie);
        } while (mpeg->fSkippable != 0);
        mpeg->psubtitle = 0;
    }
    mpeg->cmovie = 0;
    return 1;
}
