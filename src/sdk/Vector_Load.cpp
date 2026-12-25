#include "asmlabel.h"
#include "sly2.h"
#include "stackframe.h"
struct BufferedStream { int ReadS32() SLY2_ASM_LABEL("ReadBufferedS32"); };
#include "alloc.h"
struct VT { u8 unknown_0x0[0x10]; short d0; short i0; void (*fnClear)(void *); u8 unknown_0x18[0x8]; short d1; short i1; void (*fnRead)(void *, void *, BufferedStream *); short d2; short i2; void (*fnAdd)(void *, void *); };
struct VEC { u8 unknown_0x0[0xC]; VT *vt; char ary[1]; };
extern "C" void *PvAllocStackImpl__Fi(ALLOCREQ *);
extern "C" void CAry_Reserve(void *, int);
extern "C" void Vector_Load(VEC *pvec, BufferedStream *pbis)
{
    char frame[16];
    pvec->vt->fnClear((char *)pvec + pvec->vt->d0);
    CStackFrame_Construct(frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    preq->cb = 4;
    preq->cbAlign = 0x10;
    void *pelem = PvAllocStackImpl__Fi(preq);
    int count = pbis->ReadS32();
    CAry_Reserve(pvec->ary, count);
    if (count > 0) {
        for (; count != 0; count--) {
        memset(pelem, 0, 4);
        pvec->vt->fnRead((char *)pvec + pvec->vt->d1, pelem, pbis);
        pvec->vt->fnAdd((char *)pvec + pvec->vt->d2, pelem);
        }
    }
    CStackFrame_Destructor(frame, 2);
}
