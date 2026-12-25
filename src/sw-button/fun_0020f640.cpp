#include "alloc.h"
#include "stackframe.h"
struct CBIS;
extern "C" int B_003E1C54;
extern "C" int B_003E1C30;
extern "C" void AlignBufferedStreamPosition(CBIS *, int);
extern "C" void *PvAllocStackImpl__Fi(ALLOCREQ *);
extern "C" void ReadBufferedStreamBytes(CBIS *, int, void *);
extern "C" void SkipBufferedStreamBytes(CBIS *, int);
extern "C" void func_001EA568(void *);
extern "C" void UploadBitmaps__FiP3GSB(void *);
extern "C" void func_00170828(void *);
void func_0020F640(void *gsb, CBIS *bis)
{
    AlignBufferedStreamPosition(bis, 0x10);
    if (B_003E1C54) {
        char frame[16];
        CStackFrame_Construct(frame);
        ALLOCREQ req;
        ALLOCREQ *preq = &req;
        req.cb = B_003E1C30;
        preq->cbAlign = 0x10;
        void *p = PvAllocStackImpl__Fi(preq);
        ReadBufferedStreamBytes(bis, B_003E1C30, p);
        func_001EA568(p);
        UploadBitmaps__FiP3GSB(gsb);
        CStackFrame_Destructor(frame, 2);
    } else {
        SkipBufferedStreamBytes(bis, B_003E1C30);
        func_00170828(gsb);
    }
}
