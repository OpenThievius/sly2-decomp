#include "sw.h"
#include "alloc.h"
#include "bis.h"
#include "shd.h"
#include "shdframes.h"
#include "sl.h"
extern SW B_003DD490;
extern "C" {
void func_001EAE40(BufferedStream *);
void LoadBitmapsFromBrx(BufferedStream *);
struct SAA *func_001ED7A8(struct SAA *, BufferedStream *);
void LoadShdFromBrx(BufferedStream *, SHD *);
void func_0020F640(void *, BufferedStream *);
void *PqwVifsBitmapUpload__Fi(void *, int);
void FillShaders__Fi();
void func_001EB678(SHD *, SHDFRAMES *);
void AppendSlEntry(SL *, void *);
void *AllocateZeroedBackMemory(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
}
extern int B_003DD000; /* the number of materials */
extern MAT **B_003DD004;
extern int B_003DCFE8; /* the number of shaders */
extern SHD *B_003DCFEC;
extern unsigned int B_003DCFA0;
extern void *B_003DCFA8[];
void LoadShadersFromBrx(void *gsb, void *zpr, BufferedStream *pbis) {
    ALLOCREQ request;
    func_001EAE40(pbis);
    LoadBitmapsFromBrx(pbis);
    B_003DD000 = pbis->ReadU16();
    request.cb = B_003DD000 * sizeof(MAT *);
    request.cbAlign = 0x10;
    B_003DD004 = (MAT **)AllocateZeroedBackMemory(&request);
    for (int imat = 0; imat < B_003DD000; imat++) {
        B_003DD004[imat] = (MAT *)func_001ED7A8(0, pbis);
    }
    B_003DCFE8 = pbis->ReadU16();
    request.cb = B_003DCFE8 * sizeof(SHD);
    request.cbAlign = 0x10;
    B_003DCFEC = (SHD *)AllocateZeroedBackMemory(&request);
    for (int ishd = 0; ishd < B_003DCFE8; ishd++) {
        LoadShdFromBrx(pbis, &B_003DCFEC[ishd]);
    }
    func_0020F640(gsb, pbis);
    void *upload = PqwVifsBitmapUpload__Fi(zpr, 3);
    if (upload != 0 && B_003DCFA0 < BITMAP_UPLOAD_MAX) {
        B_003DCFA8[B_003DCFA0++] = upload;
    }
    FillShaders__Fi();
    for (int ishd = 0; ishd < B_003DCFE8; ishd++) {
        SHD *pshd = &B_003DCFEC[ishd];
        if (pshd->grf & SHD_GRF_FRAMES) {
            request.cb = sizeof(SHDFRAMES);
            request.cbAlign = 0x10;
            SHDFRAMES *pframes = (SHDFRAMES *)AllocateZeroedFrontMemory(&request);
            func_001EB678(pshd, pframes);
            AppendSlEntry(&B_003DD490.slShdframes, pframes);
        }
    }
}
