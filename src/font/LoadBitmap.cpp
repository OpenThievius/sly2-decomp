// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "bmp.h"
#include "new_13f888_api.h"
class BufferedStream;
extern "C" void ReadBufferedStreamBytes(BufferedStream *stream, int byteCount, void *destination);
extern "C" void SkipBufferedStreamBytes(void *, int);
extern "C" s32 *PidFindInIdTableA_1ed4e0(s32 id);
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);

#define BITMAP_HEADER_BYTES 0x18
#define BITMAP_ALIGNMENT 0x10

// BMP::bmpk
enum BitmapKind {
    BITMAP_KIND_NOT_LOADED = 0,
    BITMAP_KIND_NO_PIXELS = 1 // the stream holds none
};

// Reads a bitmap record and its pixels. One whose level list leaves the current level out is skipped; pixels already
// loaded under the same id are shared.
extern "C" void LoadBitmap(BufferedStream *stream, BMP *bitmap)
{
    ReadBufferedStreamBytes(stream, BITMAP_HEADER_BYTES, bitmap);
    int levelCount = bitmap->ccond;
    if (levelCount > 0) {
        short levelIds[0x80];
        ReadBufferedStreamBytes(stream, levelCount * sizeof(short), levelIds);
        int enabled = IsCurrentLevelListed(bitmap->ccond, levelIds);
        if (enabled == 0) {
            if (bitmap->bmpk != BITMAP_KIND_NO_PIXELS) {
                SkipBufferedStreamBytes(stream, bitmap->cbPixels);
                bitmap->pvPixels = 0;
            }
            bitmap->bmpk = BITMAP_KIND_NOT_LOADED;
            return;
        }
    }
    int byteCount;
    if (bitmap->bmpk == BITMAP_KIND_NO_PIXELS) {
        byteCount = bitmap->cbPixels;
    } else {
        BMP *shared = (BMP *)PidFindInIdTableA_1ed4e0(bitmap->oid);
        if (shared != 0) {
            bitmap->pvPixels = shared->pvPixels;
            SkipBufferedStreamBytes(stream, bitmap->cbPixels);
        } else {
            ALLOCREQ request;
            request.cb = bitmap->cbPixels;
            request.cbAlign = BITMAP_ALIGNMENT;
            void *pixels = PvAllocSwImpl__Fi(&request);
            bitmap->pvPixels = pixels;
            ReadBufferedStreamBytes(stream, bitmap->cbPixels, pixels);
        }
        byteCount = bitmap->cbPixels;
    }
    bitmap->cqw = ((unsigned)byteCount + 0xF) >> 4;
}
