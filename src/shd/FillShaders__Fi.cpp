#include "shd.h"
#include "gsreg.h"
#ifndef __mips__
#define QW QW_CLASS /* host: types.h may already be in (a forced include) and hold the name for its typedef; the class takes another */
#endif
struct QW;

/* this file's own views of the builders: their QW is an opaque class */
class DMAS {
public:
    int w[12];
    void AllocStatic(int, QW *);
    void EndDmaCnt();
    void Clear();
};

class GIFS : public DMAS {
public:
    GIFS();
    void AddPrimBulk(int, int, int, unsigned long, QW **);
    void AddPrimPack(int, int, unsigned long);
    void PackAD(long, long);
    void PackRGBA(unsigned);
    void PackSTQ(float, float, float);
    void EndPrim(int);
};

struct DMAREF_1EB960 {
    int cqw;
    QW *aqw;
};

extern "C" {
extern int D_003DCFE8;
extern SHD *D_003DCFEC;
extern unsigned D_002DE18C;
void GIFS_AddPrimTag(GIFS *, int, int, int, int, int);
void PackTexGsRegisters(TEX *, int, GIFS *);
}

/* blends the source over the frame by its alpha, or adds it */
static inline void PackBlend(GIFS &gifs, SHD *pshd)
{
    unsigned long sel = (pshd->grf & SHD_GRF_ADDITIVE) ? 2 : 1;
    gifs.PackAD(GSREG_ALPHA_1, GS_ALPHA(0, sel, 0, 1, 0));
}

void FillShaders(int grfshd) {
    for (int ishd = 0; ishd < D_003DCFE8; ishd++) {
        SHD *pshd = &D_003DCFEC[ishd];
        DMAREF_1EB960 *pdmaref = (DMAREF_1EB960 *)pshd->apart;
        switch (pshd->kind) {
        case 0:
        case 4:
        case 5:
        case 6: {
            GIFS gifs;
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            gifs.AddPrimBulk(0x7C, 0, 4, 0x4F12, 0);
            gifs.AddPrimBulk(0x7D, 0, 4, 0x4F12, 0);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            PackTexGsRegisters(pshd->atex, 0, &gifs);
            if (pshd->grf & 0x20) {
                unsigned long test = (pshd->grf & 4) ? 0x13001 : 0x11001;
                test |= (pshd->kind != 0) ? 0x20000 : 0x60000;
                gifs.PackAD(GSREG_TEST_1, test);
                gifs.PackAD(GSREG_ALPHA_1, 0);
            } else if (pshd->grf & 0x10) {
                gifs.PackAD(GSREG_TEST_1, GS_TEST(1, (pshd->kind == 0) ? 5 : 0, 0x7E, (pshd->grf & 4) ? 3 : 1, 0, 0, 1,
                                                  (pshd->kind != 0) ? 1 : 3));
                {
                    unsigned long sel = (pshd->grf & SHD_GRF_ADDITIVE) ? 2 : 0;
                    gifs.PackAD(GSREG_ALPHA_1, GS_ALPHA(1, sel, 0, 0, 0));
                }
            } else if (pshd->grf & 0x80) {
                gifs.PackAD(GSREG_TEST_1, 0x77000);
                gifs.PackAD(GSREG_ALPHA_1, 0x54);
            } else {
                gifs.PackAD(GSREG_TEST_1, GS_TEST(1, (pshd->kind == 0) ? 5 : 0, 0x7E, (pshd->grf & 4) ? 3 : 1, 0, 0, 1,
                                                  (pshd->kind != 0) ? 1 : 3));
                PackBlend(gifs, pshd);
            }
            gifs.PackAD(GSREG_FOGCOL, D_002DE18C);
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            break;
        }
        case 3: {
            GIFS gifs;
            unsigned char rgba[4];
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            if (pshd->grf & 2) {
                gifs.AddPrimBulk(0x7C, 0, 4, 0x4F12, 0);
                gifs.AddPrimBulk(0x7D, 0, 4, 0x4F12, 0);
                gifs.AddPrimPack(0, 1, GIF_REG_AD);
                PackTexGsRegisters(pshd->atex, 0, &gifs);
                gifs.PackAD(GSREG_TEST_1, 0x71001);
                PackBlend(gifs, pshd);
                gifs.PackAD(GSREG_FOGCOL, D_002DE18C);
            } else {
                gifs.AddPrimBulk(0x4C, 0, 4, 0x4FFF, 0);
                gifs.AddPrimBulk(0x4D, 0, 4, 0x4FFF, 0);
                gifs.AddPrimPack(0, 1, GIF_REG_AD);
                gifs.PackAD(GSREG_TEST_1, 0x71001);
                gifs.PackAD(GSREG_ALPHA_1, 0x6A);
                gifs.PackAD(GSREG_RGBAQ, 0x100000020L);
            }
            gifs.EndPrim(1);
            pdmaref++;
            gifs.EndDmaCnt();
            gifs.Clear();
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            pdmaref++;
            gifs.AddPrimBulk(0x4C, 0, 4, 0x4FFF, 0);
            gifs.AddPrimBulk(0x4D, 0, 4, 0x4FFF, 0);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            gifs.PackAD(GSREG_TEST_1, 0x71001);
            gifs.PackAD(GSREG_ALPHA_1, 0x6A);
            gifs.PackAD(GSREG_RGBAQ, 0x180002000L);
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            gifs.Clear();
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            pdmaref++;
            gifs.AddPrimBulk(0x6C, 0, 4, 0x4FFF, 0);
            gifs.AddPrimBulk(0x6D, 0, 4, 0x4FFF, 0);
            gifs.AddPrimPack(0, 5, 0x12EEE);
            gifs.PackAD(GSREG_TEST_1, 0x75001);
            PackBlend(gifs, pshd);
            gifs.PackAD(GSREG_FOGCOL, D_002DE18C);
            gifs.PackSTQ(0.0f, 0.0f, 1.0f);
            rgba[0] = (pshd->rgbaC.r + 1) >> 1;
            rgba[1] = (pshd->rgbaC.g + 1) >> 1;
            rgba[2] = (pshd->rgbaC.b + 1) >> 1;
            rgba[3] = (pshd->rgbaC.a + 1) >> 1;
            gifs.PackRGBA(*(unsigned *)rgba);
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            gifs.Clear();
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            gifs.AddPrimBulk(0x4D, 0, 1, 4, 0);
            RGBA rgbaTex = pshd->rgbaTex;
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            {
                unsigned long sel = (pshd->grf & SHD_GRF_ADDITIVE) == 0 ? 1 : 2;
                gifs.PackAD(GSREG_ALPHA_1, GS_ALPHA(0, sel, 0, 1, 0));
            }
            {
                unsigned long rgb = (unsigned long)rgbaTex.r | ((unsigned long)rgbaTex.g << 8) | ((unsigned long)rgbaTex.b << 16);
                unsigned long rgbaq;
                if (pshd->grf & 2) {
                    rgbaq = rgb | ((unsigned long)rgbaTex.a << 24) | 0x100000000L;
                } else {
                    rgbaq = rgb | 0x100000000L;
                }
                gifs.PackAD(GSREG_RGBAQ, rgbaq);
            }
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            break;
        }
        case 2: {
            GIFS gifs;
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            GIFS_AddPrimTag(&gifs, 0x44, 0, 2, 0x41, 1);
            GIFS_AddPrimTag(&gifs, 0x45, 0, 2, 0x41, 1);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            if (pshd->grf & 8) {
                gifs.PackAD(GSREG_TEST_1, 0x71001);
            } else {
                gifs.PackAD(GSREG_TEST_1, 0x75001);
            }
            gifs.PackAD(GSREG_ALPHA_1, 0x8000000062L);
            pdmaref++;
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            gifs.Clear();
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            GIFS_AddPrimTag(&gifs, 0x44, 0, 2, 0x41, 1);
            GIFS_AddPrimTag(&gifs, 0x45, 0, 2, 0x41, 1);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            if (pshd->grf & 8) {
                gifs.PackAD(GSREG_TEST_1, 0x31001);
            } else {
                gifs.PackAD(GSREG_TEST_1, 0x35001);
            }
            gifs.PackAD(GSREG_ALPHA_1, 0x8000000068L);
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            break;
        }
        case 1: {
            GIFS gifs;
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            gifs.AddPrimBulk(0x7C, 0, 4, 0x4F12, 0);
            gifs.AddPrimBulk(0x7D, 0, 4, 0x4F12, 0);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            PackTexGsRegisters(pshd->atex, 1, &gifs);
            if (pshd->grf & 0x80) {
                gifs.PackAD(GSREG_TEST_1, 0x77000);
                gifs.PackAD(GSREG_ALPHA_1, 0x54);
            } else {
                gifs.PackAD(GSREG_TEST_1, (pshd->grf & 4) ? 0x737EB : 0x717EB);
                PackBlend(gifs, pshd);
            }
            gifs.PackAD(GSREG_FOGCOL, D_002DE18C);
            pdmaref++;
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            gifs.Clear();
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            gifs.AddPrimBulk(0x7C, 0, 4, 0x41F2, 0);
            gifs.AddPrimBulk(0x7D, 0, 4, 0x41F2, 0);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            PackTexGsRegisters(pshd->atex, 0, &gifs);
            if (pshd->grf & 0x80) {
                gifs.PackAD(GSREG_TEST_1, 0x57000);
                gifs.PackAD(GSREG_ALPHA_1, 0x58);
            } else {
                gifs.PackAD(GSREG_TEST_1, 0x51001);
                gifs.PackAD(GSREG_ALPHA_1, 0x48);
            }
            gifs.PackAD(GSREG_FOGCOL, 0);
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            break;
        }
        case 7: {
            GIFS gifs;
            if (!(pshd->grf & 0x20)) {
                gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
                pdmaref++;
                gifs.AddPrimBulk(0x7C, 0, 4, 0x41F2, 0);
                gifs.AddPrimBulk(0x7D, 0, 4, 0x41F2, 0);
                gifs.AddPrimPack(0, 1, GIF_REG_AD);
                PackTexGsRegisters(pshd->atex, 2, &gifs);
                gifs.PackAD(GSREG_TEST_1, 0x5000D);
                gifs.PackAD(GSREG_ALPHA_1, 0x40);
                gifs.PackAD(GSREG_FOGCOL, 0);
                gifs.EndPrim(1);
                gifs.EndDmaCnt();
                gifs.Clear();
            }
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            pdmaref++;
            gifs.AddPrimBulk(0x7C, 0, 4, 0x4F12, 0);
            gifs.AddPrimBulk(0x7D, 0, 4, 0x4F12, 0);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            PackTexGsRegisters(pshd->atex, 1, &gifs);
            gifs.PackAD(GSREG_TEST_1, 0x53001);
            PackBlend(gifs, pshd);
            gifs.PackAD(GSREG_FOGCOL, D_002DE18C);
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            gifs.Clear();
            gifs.AllocStatic(pdmaref->cqw, pdmaref->aqw);
            gifs.AddPrimBulk(0x7C, 0, 4, 0x41F2, 0);
            gifs.AddPrimBulk(0x7D, 0, 4, 0x41F2, 0);
            gifs.AddPrimPack(0, 1, GIF_REG_AD);
            PackTexGsRegisters(pshd->atex, 0, &gifs);
            gifs.PackAD(GSREG_TEST_1, 0x53001);
            gifs.PackAD(GSREG_ALPHA_1, 0x48);
            gifs.PackAD(GSREG_FOGCOL, 0);
            gifs.EndPrim(1);
            gifs.EndDmaCnt();
            break;
        }
        }
    }
}
