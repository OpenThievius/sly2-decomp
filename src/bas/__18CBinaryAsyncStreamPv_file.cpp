// SPDX-License-Identifier: GPL-3.0-or-later
// CBinaryAsyncStream: reads a file ahead of its consumer into the two halves of one buffer, from the disc or the IOP file system.
// Retail 0X132570-0X132B00: one source file, its end from the constructor list (config/us/whole_files.tsv).
#include "splicesizes.h"
#include "types.h"
#include "sly2.h"
#include "include_asm.h"

#define STATIC_INIT_PRIORITY 0xFFFF // the priority g++ gives static constructors without one
#define DISC_SECTOR_BYTES 0x800
#define STREAM_BUFFER_ALIGN 0x40
#define FILE_LOCATION_SECTORS 2       // LOCATION::kind: a run of disc sectors
#define SPOOL_STATE_REQUEST 1         // the sceIoctl request that gives a file's read state (0: done)
#define DESTRUCTOR_DELETES 1          // the destructor's flag: free the object too

enum StreamMode {
    STREAM_MODE_CLOSED = -1,
    STREAM_MODE_FILE = 0,    /* the file is read through the IOP's file system (fd) */
    STREAM_MODE_SECTORS = 1  /* sectors straight off the disc (sector) */
};

/* the buffered stream of the movie and sound files, one layout for every function of this file (each used to keep its own view).
   Readers of the fields: the constructor (bufferSize, buffer, zeroes the rest), FOpenSector, StartSpooling, FSpoolingComplete,
   FinishSpooling, Skip, Close; CMpeg_CbDemuxed (src/mpeg/Finish_file.cpp) reads availableBytes, availableData, consumedBytes and
   remainingBytes under other names, func_001449C8 (src/new_13f888) reads remainingBytes. */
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
    /* 0x2C */ unsigned int totalBytes; /* the bytes the stream was opened with: the constructor zeroes it, FOpenSector sets it */
    int FOpenSector(unsigned int, unsigned int);
    int FSpooling();
    int FSpoolingComplete();
    void FinishSpooling();
    void StartSpooling();
};

CBinaryAsyncStream *__18CBinaryAsyncStreamPv(CBinaryAsyncStream *stream, s32 bufferSize, void *buffer) {
    stream->buffer = (char *)(((sptr)buffer + (STREAM_BUFFER_ALIGN - 1)) & ~(STREAM_BUFFER_ALIGN - 1));
    stream->fd = -1;
    stream->sector = 0;
    stream->spoolingData = 0;
    stream->availableData = 0;
    stream->bufferSize = bufferSize;
    stream->totalBytes = 0;
    stream->remainingBytes = 0;
    stream->spoolingBytes = 0;
    stream->consumedBytes = 0;
    stream->availableBytes = 0;
    return stream;
}

extern "C" {
void Close__18CBinaryAsyncStream(void *);
void __builtin_delete(void *);

// The destructor.
void func_001325B8(void *stream, s32 destructorFlags) {
    Close__18CBinaryAsyncStream(stream);
    if (destructorFlags & DESTRUCTOR_DELETES) {
        __builtin_delete(stream);
    }
}
}

/* where a file is on the disc */
struct LOCATION { unsigned int sector; unsigned int byteCount; int kind; };

extern "C" int CBinaryAsyncStream_FOpenLocation(CBinaryAsyncStream *stream, LOCATION *location)
{
    int opened = 0;
    if (location->kind == FILE_LOCATION_SECTORS)
        opened = stream->FOpenSector(location->sector, location->byteCount);
    return opened;
}

INCLUDE_ASM(0X132638);

extern "C" void StartSpooling__18CBinaryAsyncStream(CBinaryAsyncStream *);

// Opens byteCount bytes of the disc from sector on and starts the first read.
extern "C" int FOpenSector__18CBinaryAsyncStreamUiUi(CBinaryAsyncStream *self, unsigned int sector, unsigned int byteCount) {
    self->sector = sector;
    self->totalBytes = byteCount;
    self->remainingBytes = byteCount;
    self->mode = STREAM_MODE_SECTORS;
    self->availableData = self->buffer;
    self->availableBytes = 0;
    self->consumedBytes = 0;
    StartSpooling__18CBinaryAsyncStream(self);
    return 1;
}

s32 FSpooling__18CBinaryAsyncStream_132688(CBinaryAsyncStream *);

void FinishSpooling__18CBinaryAsyncStream(CBinaryAsyncStream *);

s32 sceCdSync(s32);

s32 sceClose(s32);

void Close__18CBinaryAsyncStream(CBinaryAsyncStream *stream) {
    s32 file;

    switch (stream->mode) {
    case STREAM_MODE_FILE:
        file = stream->fd;
        if (file >= 0) {
            sceClose(file);
        }
        stream->fd = -1;
        break;
    case STREAM_MODE_SECTORS:
        if (FSpooling__18CBinaryAsyncStream_132688(stream) != 0) {
            sceCdSync(0);
            FinishSpooling__18CBinaryAsyncStream(stream);
        }
        stream->sector = 0;
        break;
    }
    stream->mode = STREAM_MODE_CLOSED;
}

extern "C" int sceRead(int, void *, int);

extern "C" void ReadCdDirect__FUiUiPv(unsigned, unsigned, void *, int);

// Starts reading the next half buffer, into the half the consumer is not on; does nothing while a read is under way.
void CBinaryAsyncStream::StartSpooling()
{
    int halfSize = bufferSize / 2;
    if (FSpooling() != 0)
        return;
    int remaining = remainingBytes;
    if (remaining == 0)
        return;
    char *destination = buffer;
    int readBytes = remaining < halfSize ? remaining : halfSize;
    if (availableData == destination)
        destination += halfSize;
    spoolingBytes = readBytes;
    spoolingData = destination;
    switch (mode) {
    case STREAM_MODE_FILE:
        sceRead(fd, destination, readBytes);
        break;
    case STREAM_MODE_SECTORS:
        ReadCdDirect__FUiUiPv(sector, (unsigned)(readBytes + DISC_SECTOR_BYTES - 1) / DISC_SECTOR_BYTES, destination, 1);
        break;
    }
}

s32 FSpooling__18CBinaryAsyncStream(CBinaryAsyncStream *stream) {
    return stream->spoolingBytes != 0;
}

extern "C" int sceIoctl(int, int, int *);

extern "C" int sceCdSync_1327E0(int);

extern "C" int sceCdGetError();

// Whether the read under way has finished and the consumer has taken all of the last one. An error drops the read.
int CBinaryAsyncStream::FSpoolingComplete()
{
    int complete = 0;
    int error = 0;
    if (availableBytes == consumedBytes && FSpooling() != 0) {
        switch (mode) {
        case STREAM_MODE_FILE: {
            int state[4];
            error = sceIoctl(fd, SPOOL_STATE_REQUEST, state);
            complete = state[0] == 0;
            break;
        }
        case STREAM_MODE_SECTORS: {
            int busy = sceCdSync_1327E0(1);
            complete = busy == 0;
            if (complete != 0)
                error = sceCdGetError();
            break;
        }
        }
    }
    if (error != 0) {
        spoolingBytes = 0;
        spoolingData = 0;
        complete = 0;
    }
    return complete;
}

// Hands a finished read over to the consumer.
void CBinaryAsyncStream::FinishSpooling()
{
    if (FSpoolingComplete() == 0)
        return;
    if (mode == STREAM_MODE_SECTORS)
        sector += spoolingBytes / DISC_SECTOR_BYTES;
    remainingBytes -= spoolingBytes;
    availableBytes = spoolingBytes;
    availableData = spoolingData;
    spoolingBytes = 0;
    spoolingData = 0;
    consumedBytes = 0;
}

void FinishSpooling__18CBinaryAsyncStream_132930(s32 *);

s32 StartSpooling__18CBinaryAsyncStream_132930(s32 *);

// Keeps the stream reading ahead. The stream's first word is its mode.
void Spool__18CBinaryAsyncStream(s32 *stream) {
    s32 mode = *stream;

    switch (mode) {
    case STREAM_MODE_FILE:
        StartSpooling__18CBinaryAsyncStream_132930(stream);
        FinishSpooling__18CBinaryAsyncStream_132930(stream);
        return;
    case STREAM_MODE_SECTORS:
        FinishSpooling__18CBinaryAsyncStream_132930(stream);
        StartSpooling__18CBinaryAsyncStream_132930(stream);
        return;
    }
}

// Counts bytes the consumer has taken.
void Skip__18CBinaryAsyncStreami(CBinaryAsyncStream *stream, s32 count) {
    stream->consumedBytes = stream->consumedBytes + count;
}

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

// The static initializer: counts this module in as a user of each script node heap; the first user creates the heap.
void StaticInitSlotheaps_1329a8(s32 initialize, s32 priority) {
    if ((priority == STATIC_INIT_PRIORITY) && (initialize != 0)) {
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

s32 StaticInitSlotheaps_1329a8_132AE0(s32, s32);

void StaticInitSlotheaps_1329a8_thunk(void) {
    StaticInitSlotheaps_1329a8_132AE0(1, STATIC_INIT_PRIORITY);
}
