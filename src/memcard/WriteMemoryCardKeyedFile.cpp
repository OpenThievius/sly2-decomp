/* SPDX-License-Identifier: GPL-3.0-or-later */
/* US only: PAL writes the icon from the executable (WriteMemoryCardIcon) */
#ifndef VERSION_EU
#include "sly2.h"
#include "stackframe.h"
#include "alloc.h"
#include "cfilelocation.h"
#include "memcard.h"
#ifdef __mips__
struct STREAM { u8 unknown_0x0[0x70]; };
#else
#include "bislayout.h" /* host: the stream is the real class (vptr first, pointer-wide fields), never a flat retail-size view */
typedef BufferedFileStream STREAM;
#endif
extern "C" {
int sprintf(char *, const char *, ...);
int OpenMemoryCardFile(SAVE *, const char *, int, int *);
int WriteMemoryCardFile(SAVE *, int, void *, int, int *);
int CloseMemoryCardFile(SAVE *, int);
void *AllocateBackMemory(ALLOCREQ *);
void *BufferedStream_ConstructFromBuffer(STREAM *, int, void *, int);
int BufferedFileStream_FOpenLocation(STREAM *, CFileLocation *);
int ReadBufferedStreamData(STREAM *, int, void *);
void BufferedFileStream_Close(STREAM *);
void BufferedFileStream_Destructor(STREAM *, int);
extern const char RO_002A6CB8[];
}

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_SHORT_WRITE = 7,
    MEMORY_CARD_FILE_NOT_OPENED = 0x27
};

#define CARD_OPEN_CREATE_WRITE 0x202
#define STREAM_BUFFER_SIZE 0x403F
#define COPY_CHUNK_SIZE 0x1000

/* Copies what a movie source names on the disc into a directory of the card, a chunk at a time. */
extern "C" int WriteMemoryCardKeyedFile(SAVE *save, const char *directory, const MOVIE *source, const char *fileName)
{
    CSTACKFRAME frame;
    char path[SAVE_PATH_SIZE];
    CStackFrame_Construct(&frame);
    sprintf(path, RO_002A6CB8, directory, fileName);
    int cardFile = -1;
    int error = OpenMemoryCardFile(save, path, CARD_OPEN_CREATE_WRITE, &cardFile);
    if (error == MEMORY_CARD_OK) {
        CFileLocation location;
        CFileLocation *locationPointer = &location;
        locationPointer->kind = 2;
        locationPointer->Clear();
        ALLOCREQ request;
        ALLOCREQ *requestPointer = &request;
        requestPointer->cb = STREAM_BUFFER_SIZE;
        requestPointer->cbAlign = 0x10;
        void *buffer = AllocateBackMemory(requestPointer);
        STREAM stream;
        BufferedStream_ConstructFromBuffer(&stream, STREAM_BUFFER_SIZE, buffer, 0);
        char data[COPY_CHUNK_SIZE];
        int written;
        int count;
        if (!location.Set(source) || BufferedFileStream_FOpenLocation(&stream, &location) == 0) {
            error = MEMORY_CARD_FILE_NOT_OPENED;
        } else {
            while ((count = ReadBufferedStreamData(&stream, COPY_CHUNK_SIZE, data)) != 0) {
                error = WriteMemoryCardFile(save, cardFile, data, count, &written);
                if (error != MEMORY_CARD_OK)
                    goto done;
                if (written != count) {
                    error = MEMORY_CARD_SHORT_WRITE;
                    goto done;
                }
            }
            error = MEMORY_CARD_OK;
        }
    done:
        BufferedFileStream_Close(&stream);
        int closeError = CloseMemoryCardFile(save, cardFile);
        if (error == MEMORY_CARD_OK)
            error = closeError;
        BufferedFileStream_Destructor(&stream, 2);
    }
    CStackFrame_Destructor(&frame, 2);
    return error;
}
#endif
