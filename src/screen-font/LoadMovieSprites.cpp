#include "sly2.h"
#include "fbsprite.h"
struct SLOTHEAP;
struct Bis;
struct B4 { char b[4]; };
struct M3 { QW r[3]; };
extern "C" {
unsigned short ReadBufferedU16(Bis *);
unsigned char ReadBufferedU8(Bis *);
short ReadBufferedS16(Bis *);
unsigned ReadBufferedU32(Bis *);
int ReadBufferedS32(Bis *);
float ReadBufferedFloat(Bis *);
void ReadBufferedRotation3(Bis *, M3 *);
void InitDepthSlot(SLOT *);
void *PvAllocSlotheapClearImpl__FP8SLOTHEAP(SLOTHEAP *, int, int);
}
void LoadMovieSprites(BLOT *pblot, Bis *pbis, BLOT *pmovie)
{
    pmovie->csprite = ReadBufferedU16(pbis);
    pmovie->asprite = (sptr)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, pmovie->csprite * 0x30, 0x12);
    for (int isprite = 0; isprite < pmovie->csprite; isprite++) {
        SPRITE *psprite = (SPRITE *)pmovie->asprite + isprite;
        psprite->fRoot = isprite == 0;
        psprite->pmovie = (SPRITEMOVIE *)pmovie;
        psprite->cinstance = ReadBufferedU16(pbis);
        psprite->insts = (SPRITEINST *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, psprite->cinstance * 0x18, 0x12);
        int cslot = ReadBufferedU16(pbis);
        for (int iinst = 0; iinst < psprite->cinstance; iinst++) {
            SPRITEINST *pinst = psprite->insts + iinst;
            pinst->t = 0.0f;
            pinst->ilabel = -1;
            pinst->ikeyNext = 0;
            pinst->fPaused = 0;
            pinst->cslot = cslot;
            pinst->aslot = (SLOT *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, cslot * 0x70, 0x10);
            for (int islot = 0; islot < pinst->cslot; islot++)
                InitDepthSlot(pinst->aslot + islot);
        }
        psprite->clabel = ReadBufferedU16(pbis);
        psprite->labels = (SPRITELABEL *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, psprite->clabel * 0x18, 0x12);
        psprite->ilabelPending = -1;
        for (int ilabel = 0; ilabel < psprite->clabel; ilabel++) {
            SPRITELABEL *plabel = psprite->labels + ilabel;
            plabel->pblot = pmovie;
            plabel->psprite = psprite;
            plabel->dt = ReadBufferedFloat(pbis);
            plabel->id = ReadBufferedS32(pbis);
            plabel->ckey = ReadBufferedU16(pbis);
            plabel->akey = (SPRITEKEY *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, plabel->ckey << 5, 0x12);
            for (int ikey = 0; ikey < plabel->ckey; ikey++) {
                SPRITEKEY *pkey = plabel->akey + ikey;
                pkey->t = ReadBufferedFloat(pbis);
                pkey->cplace = ReadBufferedU8(pbis);
                pkey->aplace = (SPRITEPLACE *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, pkey->cplace << 6, 0x12);
                for (int iplace = 0; iplace < pkey->cplace; iplace++) {
                    SPRITEPLACE *pplace = pkey->aplace + iplace;
                    pplace->idChar = ReadBufferedU16(pbis);
                    pplace->islot = ReadBufferedU16(pbis);
                    pplace->cmask = ReadBufferedU16(pbis);
                    pplace->icolor = ReadBufferedS16(pbis);
                    pplace->fTween = ReadBufferedU8(pbis);
                    pplace->flag = ReadBufferedU8(pbis);
                    pplace->idDepth = ReadBufferedS32(pbis);
                    M3 mat;
                    ReadBufferedRotation3(pbis, &mat);
                    M3 mat2 = mat;
                    float *pf = &pplace->xf.a;
                    pf[0] = ((float *)&mat2)[0];
                    pf[1] = ((float *)&mat2)[1];
                    pf[2] = ((float *)&mat2)[4];
                    pf[3] = ((float *)&mat2)[5];
                    pf[4] = ((float *)&mat2)[8];
                    pf[5] = ((float *)&mat2)[9];
                }
                pkey->cpair = ReadBufferedU8(pbis);
                pkey->apair = (SPRITEPAIR *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, pkey->cpair << 3, 0x12);
                for (int ipair = 0; ipair < pkey->cpair; ipair++) {
                    SPRITEPAIR *ppair = pkey->apair + ipair;
                    B4 first, second;
                    *(unsigned *)&first = ReadBufferedU32(pbis);
                    *(unsigned *)&second = ReadBufferedU32(pbis);
                    *(B4 *)&ppair->add = first;
                    *(B4 *)&ppair->mul = second;
                }
                pkey->cclear = ReadBufferedU8(pbis);
                pkey->aclear = (u16 *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, pkey->cclear << 1, 0x12);
                for (int ihalf = 0; ihalf < pkey->cclear; ihalf++)
                {
                    unsigned short *phalf = pkey->aclear + ihalf;
                    *phalf = ReadBufferedU16(pbis);
                }
                pkey->caction = ReadBufferedU8(pbis);
                pkey->aaction = (u8 *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, pkey->caction, 0x12);
                for (int ibyte = 0; ibyte < pkey->caction; ibyte++)
                    pkey->aaction[ibyte] = ReadBufferedU8(pbis);
                pkey->cactionRec = ReadBufferedU8(pbis);
                pkey->aactionRec = (SPRITEACTION *)PvAllocSlotheapClearImpl__FP8SLOTHEAP((SLOTHEAP *)pblot->palloc, pkey->cactionRec << 3, 0x12);
                for (int iaction = 0; iaction < pkey->cactionRec; iaction++) {
                    pkey->aactionRec[iaction].kind = ReadBufferedU8(pbis);
                    if ((u32)pkey->aactionRec[iaction].kind < 2)
                        pkey->aactionRec[iaction].arg = ReadBufferedS32(pbis);
                    else
                        pkey->aactionRec[iaction].arg = ReadBufferedS32(pbis);
                }
            }
        }
    }
}
