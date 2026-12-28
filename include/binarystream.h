/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CBinaryAsyncStream (src/bas/), which src/mpeg/ reads a movie through. C++ only. */
#ifndef SLY2_BINARYSTREAM_H
#define SLY2_BINARYSTREAM_H
/* the buffered stream of the movie and sound files */
struct CBinaryAsyncStream {
    /* 0x00 */ int mode;                /* StreamMode */
    /* 0x04 */ int fd;                  /* -1 when closed */
    /* 0x08 */ int sector;              /* STREAM_MODE_SECTORS: the next sector to read */
    /* 0x0C */ int spoolingBytes;       /* the bytes being read right now; zero when nothing is */
    /* 0x10 */ char *spoolingData;      /* where they go */
    /* 0x14 */ int bufferSize;          /* the buffer's size, two halves */
    /* 0x18 */ char *buffer;            /* the buffer, 64-byte aligned */
    /* 0x1C */ int availableBytes;      /* the bytes the last read delivered */
    /* 0x20 */ char *availableData;     /* the start of them */
    /* 0x24 */ int consumedBytes;       /* how many the reader took */
    /* 0x28 */ int remainingBytes;      /* what the file still holds */
    /* 0x2C */ unsigned int totalBytes; /* the bytes the stream was opened with */
    int FOpenSector(unsigned int, unsigned int);
    int FSpooling();
    int FSpoolingComplete();
    void FinishSpooling();
    void StartSpooling();
};

#endif
