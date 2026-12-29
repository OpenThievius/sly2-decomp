// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmpeg.h"

struct HDR;
extern "C" int CQueueOutputIop_FInit(CQueueOutputIop *queue, HDR *hdr);

/* CMpegAudio::state */
enum {
    MOVIE_STREAM_CLOSED = 0,
    MOVIE_STREAM_HEADER = 1,
    MOVIE_STREAM_FILLING = 2
};

#define SUBSTREAM_HEADER_BYTES 4
#define STREAM_ID_UNKNOWN -1

/* Takes a chunk of audio: fills the stream's header first, then the data queue. Chunks of other tracks than the first one seen are
   skipped. Gives 0 when there is no room yet. */
int CMpegAudio::FAccept(int byteCount, unsigned char *data)
{
    if (state == MOVIE_STREAM_CLOSED)
        return 0;
    unsigned int trackId = data[3];
    if (idStream == STREAM_ID_UNKNOWN)
        idStream = trackId;
    if (idStream != (int)trackId)
        return 1;
    byteCount -= SUBSTREAM_HEADER_BYTES;
    data += SUBSTREAM_HEADER_BYTES;
    if (state == MOVIE_STREAM_HEADER) {
        int bytesTaken = qHeader.CbFill(byteCount, data);
        byteCount -= bytesTaken;
        data += bytesTaken;
        if (qHeader.cbFree > 0)
            return 1;
        if (CQueueOutputIop_FInit(&qIop, (HDR *)header) != 0)
            state = MOVIE_STREAM_FILLING;
        else
            state = MOVIE_STREAM_CLOSED;
    }
    if (qData.cbFree >= byteCount) {
        qData.CbFill(byteCount, data);
        return 1;
    }
    return 0;
}
