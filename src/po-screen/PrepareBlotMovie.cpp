/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "alloc.h"
#include "blot.h"
#include "stackframe.h"
#include "cfilelocation.h"
#ifndef __mips__
#include "sw.h"
extern SW g_sw;
#endif
/* a view of the arena at g_arenaBlotStream, for its word 0xC */
struct ARENAVIEW { u8 unknown_0x0[0xC]; int mark; };
#include "filestream.h"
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
extern BLOTSTREAM *g_sw_slStream;
#else
#define g_sw_slStream (*(BLOTSTREAM * *)&g_sw.slStream)
#endif
extern ARENAVIEW g_arenaBlotStream;
extern int g_2be538;
}
/* Takes the largest end mark of the movie blots still in use, resets the blots that start at or after it and stores it in the arena.
 * Then opens the blot's movie file through a stack buffer, checks the "ZRB." magic and version 6, and loads the dictionary and
 * the sprites; the stream's start and end are the arena's marks before and after. */
extern "C" void PrepareBlotMovie(BLOT *pblot)
{
    int markEnd = 0;
    BLOTSTREAM *node;
    BLOT *blot;
    for (node = g_sw_slStream; node != 0; node = node->pnext) {
        blot = node->pblot;
        if (blot->blots != BLOT_STATE_RELEASED && (blot->blots != BLOT_STATE_HIDDEN || g_2be538 - blot->tagState < 2)) {
            int end = node->end;
            markEnd = markEnd < end ? end : markEnd;
        }
    }
    for (node = g_sw_slStream; node != 0; node = node->pnext) {
        blot = node->pblot;
        if (node->start >= markEnd && blot->blots != BLOT_STATE_RELEASED) SetBlotState(blot, BLOT_STATE_RELEASED);
    }
    g_arenaBlotStream.mark = markEnd;
    char frame[0x10];
    CStackFrame_Construct(frame);
    void *buffer;
    {
        ALLOCREQ request;
        ALLOCREQ *prequest = &request;
        request.cb = 0x10000;
        prequest->cbAlign = 0x40;
        buffer = AllocateBackMemory(prequest);
    }
    STREAM stream;
    BufferedStream_ConstructFromBuffer(&stream, 0x10000, buffer, 0);
    CFileLocation location;
    CFileLocation *plocation = &location;
    plocation->kind = 2;
    plocation->Clear();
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
    pblot->pstream->start = g_arenaBlotStream.mark;
    LoadMovieDictionary(pblot, &stream, pblot, &pblot->field_0x50, (int *)&pblot->achar);
    LoadMovieSprites(pblot, &stream, pblot);
    pblot->pstream->end = g_arenaBlotStream.mark;
    BufferedFileStream_Destructor(&stream, 2);
    CStackFrame_Destructor(frame, 2);
}
