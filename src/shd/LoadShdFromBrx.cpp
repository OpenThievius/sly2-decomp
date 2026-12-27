#include "alloc.h"
#include "bis.h"
#include "shd.h"
struct RGBA;
extern "C" void FilterColorRgba8_1ed278(RGBA *prgba);
void LoadTexFromBrx(BufferedStream *, TEX *);
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern MAT **B_003DD004;
extern "C" void LoadShdFromBrx(BufferedStream *stream, SHD *shd) {
    ALLOCREQ request;
    ReadBufferedStreamBytes(stream, 0x18, shd);
    FilterColorRgba8_1ed278(&shd->rgba8);
    FilterColorRgba8_1ed278(&shd->rgbaC);
    FilterColorRgba8_1ed278(&shd->rgbaTex);
    int imat = stream->ReadS16();
    if (imat >= 0) {
        shd->pmat = B_003DD004[imat];
    }
    request.cbAlign = 0x10;
    request.cb = shd->ctex * sizeof(TEX);
    shd->atex = (TEX *)AllocateZeroedFrontMemory(&request);
    for (int itex = 0; itex < shd->ctex; itex++) {
        TEX *texture = &shd->atex[itex];
        LoadTexFromBrx(stream, texture);
        texture->owner = shd;
    }
    shd->cframe = shd->atex->cbmp;
    switch (shd->kind) {
    case 0:
    case 4:
    case 5:
    case 6:
        shd->cpart = 1;
        break;
    case 1:
    case 2:
        shd->cpart = 2;
        break;
    case 7:
        shd->cpart = (shd->grf & 0x20) ? 2 : 3;
        break;
    case 3:
        shd->cpart = 4;
        break;
    }
    request.cbAlign = 0x10;
    request.cb = shd->cpart * sizeof(SHDPART);
    SHDPART *apart = (SHDPART *)AllocateZeroedFrontMemory(&request);
    shd->apart = apart;
    SHDPART *cursor;
    switch (shd->kind) {
    case 0:
    case 4:
    case 5:
    case 6: {
        int cqw = shd->atex->owner->cframe + 8;
        apart[0].count = cqw;
        request.cb = cqw * sizeof(QW);
        request.cbAlign = 0x10;
        apart[0].memory = AllocateZeroedFrontMemory(&request);
        return;
    }
    case 3: {
        int extra;
        if (shd->grf & 2) {
            extra = shd->atex->owner->cframe + 2;
        } else {
            extra = 0;
        }
        int cqw = extra + 6;
        cursor = &apart[1];
        apart[0].count = cqw;
        request.cb = cqw * sizeof(QW);
        request.cbAlign = 0x10;
        apart[0].memory = AllocateZeroedFrontMemory(&request);
        apart[1].count = 6;
        request.cb = 6 * sizeof(QW);
        request.cbAlign = 0x10;
        cursor->memory = AllocateZeroedFrontMemory(&request);
        apart[2].count = 8;
        cursor = &apart[2];
        request.cb = 8 * sizeof(QW);
        request.cbAlign = 0x10;
        cursor->memory = AllocateZeroedFrontMemory(&request);
        apart[3].count = 4;
        cursor = &apart[3];
        request.cb = 4 * sizeof(QW);
        request.cbAlign = 0x10;
        cursor->memory = AllocateZeroedFrontMemory(&request);
        return;
    }
    case 2:
        apart[0].count = 5;
        cursor = &apart[1];
        request.cb = 5 * sizeof(QW);
        request.cbAlign = 0x10;
        apart[0].memory = AllocateZeroedFrontMemory(&request);
        apart[1].count = 5;
        request.cb = 5 * sizeof(QW);
        request.cbAlign = 0x10;
        cursor->memory = AllocateZeroedFrontMemory(&request);
        return;
    case 1: {
        cursor = &apart[1];
        int cqw = shd->atex->owner->cframe + 8;
        apart[0].count = cqw;
        request.cb = cqw * sizeof(QW);
        request.cbAlign = 0x10;
        apart[0].memory = AllocateZeroedFrontMemory(&request);
        apart[1].count = cqw;
        request.cb = cqw * sizeof(QW);
        request.cbAlign = 0x10;
        cursor->memory = AllocateZeroedFrontMemory(&request);
        return;
    }
    case 7: {
        cursor = &apart[1];
        int cqw = shd->atex->owner->cframe + 8;
        apart[0].count = cqw;
        int cb = cqw * sizeof(QW);
        request.cb = cb;
        request.cbAlign = 0x10;
        apart[0].memory = AllocateZeroedFrontMemory(&request);
        apart[1].count = cqw;
        request.cb = cb;
        request.cbAlign = 0x10;
        cursor->memory = AllocateZeroedFrontMemory(&request);
        cursor = &apart[2];
        if (!(shd->grf & 0x20)) {
            apart[2].count = cqw;
            request.cb = cb;
            request.cbAlign = 0x10;
            cursor->memory = AllocateZeroedFrontMemory(&request);
            return;
        }
        return;
    }
    default:
        return;
    }
}
