// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "stackframe.h"
struct BufferedStream;
struct GSB;
struct CBIS;
extern "C" int B_003E1C54;
extern "C" int B_003E1C30;
extern "C" void AlignBufferedStreamPosition(BufferedStream *stream, int alignment);
extern "C" void *AllocateBackMemory(ALLOCREQ *);
extern "C" void ReadBufferedStreamBytes(BufferedStream *stream, int byteCount, void *destination);
extern "C" void SkipBufferedStreamBytes(void *stream, int byteCount);
extern "C" void RelocatePalettes(void *);
extern "C" void UploadBitmaps__FiP3GSB(GSB *gsb);
extern "C" void PlaceBitmaps(GSB *gsb);
extern "C" void LoadSharedBitmapsFromBrx(void *gsb, BufferedStream *pbis)
{
    AlignBufferedStreamPosition(pbis, 0x10);
    if (B_003E1C54) {
        CSTACKFRAME frame;
        CStackFrame_Construct(&frame);
        ALLOCREQ req;
        ALLOCREQ *preq = &req;
        req.cb = B_003E1C30;
        preq->cbAlign = 0x10;
        void *pv = AllocateBackMemory(preq);
        ReadBufferedStreamBytes(pbis, B_003E1C30, pv);
        RelocatePalettes(pv);
        UploadBitmaps__FiP3GSB((GSB *)gsb);
        CStackFrame_Destructor(&frame, 2);
    } else {
        SkipBufferedStreamBytes(pbis, B_003E1C30);
        PlaceBitmaps((GSB *)gsb);
    }
}
