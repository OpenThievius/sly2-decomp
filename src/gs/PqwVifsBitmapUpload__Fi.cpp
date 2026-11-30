#include "sly2.h"
#include "bmp.h"
struct QWL { s64 lo; s64 hi; };
/* the GIFS is 0x30 bytes (a DMAS with the packet state: __4GIFS_file.cpp); the cursor is the DMAS's pbCur at 0xC */
struct GIFS { u8 unknown_0x0[0xC]; QWL *pbCur; u8 unknown_0x10[0x20]; };
struct VIFS { u8 unknown_0x0[0x30]; };
struct SFRAME { int a; QW *pqw; u8 unknown_0x8[8]; };
/* the ZPR (BlendDisplayOnBufferMismatch_file.cpp) as far as the upload reads it: its cursor at 4 (InitZpr, FlushZprPage) */
struct Ctl { u8 unknown_0x0[4]; int cur; int f8; };
extern "C" {
void __4GIFS(GIFS *);
void __4VIFS(VIFS *);
int CStackFrame_Construct(SFRAME *);
void CStackFrame_Destructor(SFRAME *, int);
void AllocStack__4DMASi(VIFS *, int);
void AddDmaCnt__4DMAS(VIFS *);
void AddVifFlush__4VIFS(VIFS *);
void Reset__4DMAS(GIFS *);
void AllocStatic__4DMASiP2QW(GIFS *, int, QW *);
int AllocZpr(Ctl *, int);
void BuildClutTex2__FP4CLUTi(CLUT *, int);
void BuildClutGifs__FP4CLUTiP4GIFS(CLUT *, int, GIFS *);
void BuildBmpTex0__FP3BMPi(BMP *, int);
void BuildBmpGifs__FP3BMPiP4GIFS(BMP *, int, GIFS *);
void Detach__4DMASPiPP2QW(GIFS *, int *, QW **);
void AddVifDirect__4VIFSiP2QWi(VIFS *, int, QW *, int);
void AddVifDirectRefs__4VIFSiP2QWi(VIFS *, int, QW *, int);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
void PackAD__4GIFSll(GIFS *, s64, s64);
void AddPrimEnd__4GIFS(GIFS *);
void EndDmaCnt__4DMAS(VIFS *);
void AddDmaRet__4DMAS(VIFS *);
void DMAS_DetachCopyPermanent(VIFS *, int, int, int *);
extern int B_003DCF98;
extern int B_003DCF9C;
extern int B_003DCFF0;
extern BMP *B_003DCFF4;
extern int B_003DCFF8;
extern CLUT *B_003DCFFC;
}
extern "C" int PqwVifsBitmapUpload__Fi(Ctl *pctl, int group)
{
    GIFS gifs;
    VIFS vifs;
    SFRAME frame;
    QW aqw[10];
    int cbDetach;
    QW *pqwDetach;
    int result;
    int cStart;
    int i;
    i = 0;
    __4GIFS(&gifs);
    result = 0;
    __4VIFS(&vifs);
    cStart = pctl->cur;
    CStackFrame_Construct(&frame);
    AllocStack__4DMASi(&vifs, (B_003DCF9C * 3 + B_003DCF98) * 10 + 4);
    AddDmaCnt__4DMAS(&vifs);
    AddVifFlush__4VIFS(&vifs);
    for (i = 0; i < B_003DCFF8; i++) {
        CLUT *pclut = &B_003DCFFC[i];
        if (pclut->group == group) {
            Reset__4DMAS(&gifs);
            AllocStatic__4DMASiP2QW(&gifs, 10, aqw);
            int zpr = AllocZpr(pctl, pclut->iblock);
            BuildClutTex2__FP4CLUTi(pclut, zpr);
            BuildClutGifs__FP4CLUTiP4GIFS(pclut, zpr, &gifs);
            { QWL *pqwl = gifs.pbCur - 1; pqwl->lo = pqwl->lo | 0x8000; }
            Detach__4DMASPiPP2QW(&gifs, &cbDetach, (QW **)&pqwDetach);
            AddVifDirect__4VIFSiP2QWi(&vifs, cbDetach, pqwDetach, 0);
            AddVifDirectRefs__4VIFSiP2QWi(&vifs, pclut->cb2, (QW *)pclut->pqw2, 0);
        }
    }
    for (i = 0; i < B_003DCFF0; i++) {
        BMP *pbmp = &B_003DCFF4[i];
        if (group == pbmp->bmpk) {
            Reset__4DMAS(&gifs);
            AllocStatic__4DMASiP2QW(&gifs, 10, aqw);
            int zpr = AllocZpr(pctl, pbmp->iblock);
            BuildBmpTex0__FP3BMPi(pbmp, zpr);
            BuildBmpGifs__FP3BMPiP4GIFS(pbmp, zpr, &gifs);
            { QWL *pqwl = gifs.pbCur - 1; pqwl->lo = pqwl->lo | 0x8000; }
            Detach__4DMASPiPP2QW(&gifs, &cbDetach, (QW **)&pqwDetach);
            AddVifDirect__4VIFSiP2QWi(&vifs, cbDetach, pqwDetach, 0);
            AddVifDirectRefs__4VIFSiP2QWi(&vifs, pbmp->cqw, (QW *)pbmp->pvPixels, 0);
        }
    }
    if (cStart < pctl->cur) {
        Reset__4DMAS(&gifs);
        AllocStatic__4DMASiP2QW(&gifs, 10, aqw);
        AddPrimPack__4GIFSiiUl(&gifs, 0, 1, 0xE);
        PackAD__4GIFSll(&gifs, 0x3F, 0);
        AddPrimEnd__4GIFS(&gifs);
        Detach__4DMASPiPP2QW(&gifs, &cbDetach, (QW **)&pqwDetach);
        AddVifDirect__4VIFSiP2QWi(&vifs, cbDetach, pqwDetach, 0);
        AddVifFlush__4VIFS(&vifs);
        EndDmaCnt__4DMAS(&vifs);
        AddDmaRet__4DMAS(&vifs);
        DMAS_DetachCopyPermanent(&vifs, 0, 0, &result);
    }
    int resultFinal = result;
    CStackFrame_Destructor(&frame, 2);
    return resultFinal;
}
