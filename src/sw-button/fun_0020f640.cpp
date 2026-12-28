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
extern "C" void func_001EA568(void *);
extern "C" void UploadBitmaps__FiP3GSB(GSB *gsb);
extern "C" void func_00170828(GSB *gsb);
extern "C" void func_0020F640(void *gsb, BufferedStream *pbis)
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
        func_001EA568(pv);
        UploadBitmaps__FiP3GSB((GSB *)gsb);
        CStackFrame_Destructor(&frame, 2);
    } else {
        SkipBufferedStreamBytes(pbis, B_003E1C30);
        func_00170828((GSB *)gsb);
    }
}
