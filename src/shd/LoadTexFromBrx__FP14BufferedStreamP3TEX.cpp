#include "alloc.h"
#include "bis.h"
#include "shd.h"
#include "bmp.h"
extern "C" void *PvAllocSwImpl__Fi(ALLOCREQ *);
extern "C" BMP *g_abmp;
extern "C" CLUT *g_apalette;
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
            ptex->abmp[ibmp] = g_abmp + index;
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
                ptex->apal[ipal] = g_apalette + index;
        }
    }
}
