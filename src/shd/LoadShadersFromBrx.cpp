#include "sw.h"
#include "alloc.h"
#include "bis.h"
#include "shd.h"
#include "shdframes.h"
#include "sl.h"
struct ZPR;
struct SAA;
extern SW g_sw;
extern "C" {
void LoadPalettesFromBrx(BufferedStream *pbis);
void LoadBitmapsFromBrx(BufferedStream *pbis);
SAA *LoadSaaFromBrx(SAA *owner, BufferedStream *stream);
void LoadShdFromBrx(BufferedStream *, SHD *);
void LoadSharedBitmapsFromBrx(void *, BufferedStream *);
int PqwVifsBitmapUpload__Fi(ZPR *zpr, int group);
void FillShaders__Fi();
void InitShdframes(SHD *, SHDFRAMES *);
void AppendSlEntry(SL *, void *);
void *AllocateZeroedBackMemory(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
}
extern int g_cpmat; /* the number of materials */
extern MAT **g_apmat;
extern int g_cshd; /* the number of shaders */
extern SHD *g_ashd;
extern unsigned int g_cbitmapUpload;
extern void *g_apbitmapUpload[];
extern "C" void LoadShadersFromBrx(void *gsb, void *zpr, BufferedStream *pbis) {
    ALLOCREQ request;
    LoadPalettesFromBrx(pbis);
    LoadBitmapsFromBrx(pbis);
    g_cpmat = pbis->ReadU16();
    request.cb = g_cpmat * sizeof(MAT *);
    request.cbAlign = 0x10;
    g_apmat = (MAT **)AllocateZeroedBackMemory(&request);
    for (int imat = 0; imat < g_cpmat; imat++) {
        g_apmat[imat] = (MAT *)LoadSaaFromBrx(0, pbis);
    }
    g_cshd = pbis->ReadU16();
    request.cb = g_cshd * sizeof(SHD);
    request.cbAlign = 0x10;
    g_ashd = (SHD *)AllocateZeroedBackMemory(&request);
    for (int ishd = 0; ishd < g_cshd; ishd++) {
        LoadShdFromBrx(pbis, &g_ashd[ishd]);
    }
    LoadSharedBitmapsFromBrx(gsb, pbis);
    void *upload = (void *)PqwVifsBitmapUpload__Fi((ZPR *)zpr, 3);
    if (upload != 0 && g_cbitmapUpload < BITMAP_UPLOAD_MAX) {
        g_apbitmapUpload[g_cbitmapUpload++] = upload;
    }
    FillShaders__Fi();
    for (int ishd = 0; ishd < g_cshd; ishd++) {
        SHD *pshd = &g_ashd[ishd];
        if (pshd->grf & SHD_GRF_FRAMES) {
            request.cb = sizeof(SHDFRAMES);
            request.cbAlign = 0x10;
            SHDFRAMES *pframes = (SHDFRAMES *)AllocateZeroedFrontMemory(&request);
            InitShdframes(pshd, pframes);
            AppendSlEntry(&g_sw.slShdframes, pframes);
        }
    }
}
