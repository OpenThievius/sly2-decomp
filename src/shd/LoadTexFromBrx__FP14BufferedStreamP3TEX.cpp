#include "alloc.h"
#include "bis.h"
#include "shd.h"
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" BMP *B_003DCFF4;
extern "C" CLUT *B_003DCFFC;
void LoadTexFromBrx(BufferedStream *pbis, TEX *ptex)
{
    ALLOCREQ req;
    ReadBufferedStreamBytes(pbis, 8, ptex);
    int cbmp = ptex->cbmp;
    if (cbmp != 0) {
        req.cb = cbmp * sizeof(BMP *);
        req.cbAlign = 0x10;
        ptex->abmp = (BMP **)PvAllocSwImpl__Fi(&req);
        for (int ibmp = 0; ibmp < ptex->cbmp; ibmp++) {
            unsigned index = pbis->ReadU16();
            ptex->abmp[ibmp] = B_003DCFF4 + index;
        }
    }
    int cpal = ptex->cpal;
    if (cpal != 0) {
        req.cb = cpal * sizeof(CLUT *);
        req.cbAlign = 0x10;
        ptex->apal = (CLUT **)PvAllocSwImpl__Fi(&req);
        for (int ipal = 0; ipal < ptex->cpal; ipal++) {
            unsigned index = pbis->ReadU16();
            if (index == 0xFFFF)
                ptex->apal[ipal] = 0;
            else
                ptex->apal[ipal] = B_003DCFFC + index;
        }
    }
}
