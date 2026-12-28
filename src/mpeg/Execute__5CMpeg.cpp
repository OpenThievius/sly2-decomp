// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "alloc.h"
#include "cmpeg.h"
#include "cfilelocation.h"
#include "joy.h"
#include "memcard.h"
#include "stackframe.h"
struct CBinaryAsyncStream { char bytes[0x30]; };
extern "C" {
struct LOCATION;
int OpenSectorStreamRange(CBinaryAsyncStream *stream, LOCATION *location);
void CMpeg_Start(CMpeg *, CBinaryAsyncStream *);
void Close__18CBinaryAsyncStream(CBinaryAsyncStream *);
int FJoyButtonPressed(JOY *, int);
void *AllocateZeroedBackMemory(ALLOCREQ *);
void UpdateCd__Fv();
void UpdateJoy__FP3JOY(JOY *);
void UpdateSave__FP4SAVE(SAVE *);
CBinaryAsyncStream *__18CBinaryAsyncStreamPv(CBinaryAsyncStream *, int, void *);
void DestroyStreamReader(void *stream, s32 destructorFlags);
struct MPEGHANDLE;
s32 sceMpegIsEnd(MPEGHANDLE *handle);
extern JOY g_joy;
extern SAVE g_save;
extern int B_002F68F8;    /* set once RO_002A39A8 has played */
extern int D_002C0268;    /* set: every movie can be skipped */
extern MOVIE RO_002A3968;
extern MOVIE RO_002A39A8;
extern int g_2bd4c0;      /* the disc check's state */
}
#define STREAM_BUFFER_BYTES 0x80000
#define MOVIE_SKIP_BUTTONS 0x91F
#define DISC_READY 3
/* where the parts of the movie buffer (CMpeg::pbBuffer) are */
#define MOVIE_BUFFER_SIZE 0x41FC00

static inline int SameMovie(MOVIE *left, MOVIE *right)
{
    if (left == right) return 1;
    if (left == 0) return 0;
    if (right == 0) return 0;
    return (left->field_0x8 ^ left->field_0x38) == (right->field_0x8 ^ right->field_0x38);
}

/* Plays one movie to its end, or until the player skips it: the movies RO_002A3968 and RO_002A39A8 can be skipped from the second time
   on. The card and the controller are kept up to date meanwhile. */
extern "C" void Execute__5CMpeg(CMpeg *mpeg, MOVIE *movie)
{
    CSTACKFRAME frame;
    ALLOCREQ request;
    CBinaryAsyncStream stream;
    CFileLocation location;

    CStackFrame_Construct(&frame);
    ALLOCREQ *prequest = &request;
    prequest->cb = MOVIE_BUFFER_SIZE;
    prequest->cbAlign = 0x40;
    mpeg->pbBuffer = (u8 *)AllocateZeroedBackMemory(prequest);
    __18CBinaryAsyncStreamPv(&stream, STREAM_BUFFER_BYTES, mpeg->pbBuffer);
    CFileLocation *plocation = &location;
    plocation->kind = 2;
    plocation->Clear();
    int hasFile;
    if (movie == 0) {
        hasFile = 0;
    } else {
        int slotScrambled = movie->field_0x4;
        int slotKey = movie->field_0x3C;
        plocation->kind = 2;
        location.hash = (movie->field_0x0 ^ movie->field_0x34) + 0xCA0;
        location.slot = slotScrambled ^ slotKey;
        hasFile = slotScrambled != slotKey;
    }
    if (hasFile != 0 && OpenSectorStreamRange(&stream, (LOCATION *)&location) != 0) {
        CMpeg_Start(mpeg, &stream);
        while (sceMpegIsEnd((MPEGHANDLE *)mpeg->sdk) == 0) {
            MarkClockTick__FP5CLOCK(&g_2dded0, 1);
            UpdateJoy__FP3JOY(&g_joy);
            if (g_save.pslotCur == 0)
                UpdateSave__FP4SAVE(&g_save);
            int skippable = 0;
#ifdef VERSION_EU
            if (SameMovie(movie, &RO_002A39A8) != 0)
#else
            if (SameMovie(movie, &RO_002A3968) != 0 || SameMovie(movie, &RO_002A39A8) != 0)
#endif
                skippable = B_002F68F8 != 0;
            if (D_002C0268 != 0)
                skippable = 1;
            if (skippable != 0) {
                int pressed = 0;
                if (FJoyButtonPressed(&g_joy, MOVIE_SKIP_BUTTONS) != 0)
                    pressed = 1;
                if (pressed != 0) {
                    mpeg->fSkippable = 0;
                    break;
                }
            }
            if (location.kind == 2 && (UpdateCd__Fv(), g_2bd4c0 != DISC_READY))
                break;
            mpeg->Update();
        }
        if (SameMovie(movie, &RO_002A39A8) != 0)
            B_002F68F8 = 1;
        mpeg->Finish();
        Close__18CBinaryAsyncStream(&stream);
    }
    mpeg->pbBuffer = 0;
    DestroyStreamReader(&stream, 2);
    CStackFrame_Destructor(&frame, 2);
}
