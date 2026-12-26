/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "alloc.h"
#include "blot.h"
#include "stackframe.h"
#include "cfilelocation.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
struct COUNTERS { u8 unknown_0x0[0xC]; int limit; };
#ifdef __mips__
struct STREAM { char bytes[0x70]; };
#else
#include "bislayout.h" /* host: the stream is the real class (vptr first, pointer-wide fields), never a flat retail-size view */
typedef BufferedFileStream STREAM;
#endif
extern "C" {
void BufferedFileStream_Destructor(STREAM *, int);
void *BufferedStream_ConstructFromBuffer(STREAM *, int, void *, int);
int BufferedFileStream_FOpenLocation(STREAM *, CFileLocation *);
void *AllocateBackMemory(ALLOCREQ *);
void SetBlotState(BLOT *, int);
int ReadBufferedU16(STREAM *);
int ReadBufferedU8(STREAM *);
void EnableBufferedStreamUnpacking(STREAM *, int, int);
int func_00233470(const void *, const void *, int);
void LoadMovieDictionary(BLOT *, STREAM *, BLOT *, int *, int *);
void LoadMovieSprites(BLOT *, STREAM *, BLOT *);
#ifdef __mips__
extern BLOTSTREAM *B_003E106C;
#else
#define B_003E106C (*(BLOTSTREAM * *)&B_003DD490.slStream)
#endif
extern COUNTERS B_003E1C70;
extern int g_2be538;
}
/* Two passes over the movie-blot list: the newest end frame of the live blots is kept, blots starting at or after it are
 * reset, and it is stored to the arena's mark (B_003E1C70+0xC). Then the movie's BRX file is opened through a stack buffer,
 * its "ZRB." magic and version 6 checked, and the dictionary and sprites loaded between two arena marks.
 * Each early exit runs the stream and stack-frame destructors itself, as the scope exits of the original did; the
 * post-reload cross-jump merges them into the one shared tail retail shows. */
extern "C" void PrepareBlotMovie(BLOT *pblot)
{
    int latest = 0;
    BLOTSTREAM *node;
    BLOT *blot;
    for (node = B_003E106C; node != 0; node = node->pnext) {
        blot = node->pblot;
        if (blot->blots != 0 && (blot->blots != 1 || g_2be538 - blot->tagState < 2)) {
            int last = node->end;
            latest = latest < last ? last : latest;
        }
    }
    for (node = B_003E106C; node != 0; node = node->pnext) {
        blot = node->pblot;
        if (node->start >= latest && blot->blots != 0) SetBlotState(blot, 0);
    }
    B_003E1C70.limit = latest;
    char frame[0x10];
    CStackFrame_Construct(frame);
    void *buffer;
    {
        ALLOCREQ request;
        ALLOCREQ *req = &request;
        request.cb = 0x10000;
        req->cbAlign = 0x40;
        buffer = AllocateBackMemory(req);
    }
    STREAM stream;
    BufferedStream_ConstructFromBuffer(&stream, 0x10000, buffer, 0);
    CFileLocation location;
    CFileLocation *loc = &location;
    loc->kind = 2;
    loc->Clear();
    if (!location.Set(pblot->pstream)) {
        BufferedFileStream_Destructor(&stream, 2);
        CStackFrame_Destructor(frame, 2);
        return;
    }
    if (BufferedFileStream_FOpenLocation(&stream, &location) == 0) {
        BufferedFileStream_Destructor(&stream, 2);
        CStackFrame_Destructor(frame, 2);
        return;
    }
    EnableBufferedStreamUnpacking(&stream, 0x4000, 0x70000000);
    {
        char magic[4];
        magic[0] = ReadBufferedU8(&stream);
        magic[1] = ReadBufferedU8(&stream);
        magic[2] = ReadBufferedU8(&stream);
        magic[3] = ReadBufferedU8(&stream);
        int version = ReadBufferedU16(&stream);
        if (func_00233470(magic, "ZRB.", 4) != 0) {
            BufferedFileStream_Destructor(&stream, 2);
            CStackFrame_Destructor(frame, 2);
            return;
        }
        if (version != 6) {
            BufferedFileStream_Destructor(&stream, 2);
            CStackFrame_Destructor(frame, 2);
            return;
        }
    }
    pblot->pstream->start = B_003E1C70.limit;
    LoadMovieDictionary(pblot, &stream, pblot, &pblot->field_0x50, (int *)&pblot->achar);
    LoadMovieSprites(pblot, &stream, pblot);
    pblot->pstream->end = B_003E1C70.limit;
    BufferedFileStream_Destructor(&stream, 2);
    CStackFrame_Destructor(frame, 2);
}
