// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "globset.h"
#include "so.h"
#include "alo.h"
#include "glob.h"
#include "alloc.h"
#include "sly2.h"
#include "new_13f888_api.h"
struct BIS_167320;
struct INFO_167320 { float f0; int pad4; int n8; };
extern "C" {
void *memset(void *, int, unsigned int);
int ReadBufferedS8(BufferedStream *stream);
int ReadBufferedU8(BufferedStream *stream);
int ReadBufferedS16(BufferedStream *stream);
u16 ReadBufferedU16(BufferedStream *stream);
int ReadBufferedS32(BufferedStream *stream);
u32 ReadBufferedU32(BufferedStream *stream);
float ReadBufferedFloat(BufferedStream *stream);
int ReadBufferedVector3(void *stream, void *destination);
void ReadBufferedStreamBytes(BufferedStream *stream, int byteCount, void *destination);
void SkipBufferedStreamBytes(void *stream, int byteCount);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
SAA *LoadSaaFromBrx(int, BIS_167320 *);
struct GLOBENTRYBITS;
struct GLOBRECBITS;
struct GLOBSETEXT;
void LoadGlobFromBrx(GLOBSETEXT *const pglobset, GLOBRECBITS *pglob, GLOBENTRYBITS *pglobi, GLOBLOADINFO *pload, SUBGLOB *psubglob, int cinstance, BufferedStream *pbis);
void LoadGlobSkinnedFromBrx(GLOBSETEXT *pglobset, GLOBREC *pglob, GLOBINFO *pglobi, GLOBLOADINFO *pload, SUBGLOB *psubglob, int cinstance, BufferedStream *pbis);
void LoadGlobStreamedFromBrx(GLOBSETEXT *pglobset, GLOBREC *pglob, GLOBINFO *pglobi, GLOBLOADINFO *pload, SUBGLOB *psubglob, int cinstance, BufferedStream *pbis);
void LoadGlobIndexedFromBrx(GLOBSETEXT *pglobset, GLOBREC *pglob, GLOBINFO *pglobi, GLOBLOADINFO *pload, SUBGLOB *psubglob, int cinstance, BufferedStream *pbis);
void LoadGlobsetBndTreeFromBrx(GLOBSET *pglobset, BufferedStream *pbis);
}

static inline void *PvAllocSwClear(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    req.cbAlign = 0x10;
    return AllocateZeroedFrontMemory(&req);
}

#define FLT_MAX_167320 3.40282347e+38f

extern "C" void LoadGlobsetFromBrx(GLOBSET *pglobset, ALO *palo, BIS_167320 *pbis)
{
    pglobset->palo = palo;
    int fNoSub = ReadBufferedS8((BufferedStream *)pbis);
    ReadBufferedVector3(pbis, (VECTOR *)pglobset->center);
    pglobset->radius = ReadBufferedFloat((BufferedStream *)pbis);
    pglobset->cpsaa = ReadBufferedU8((BufferedStream *)pbis);
    pglobset->apsaa = (SAA **)PvAllocSwClear(pglobset->cpsaa * 4);
    for (int i = 0; i < pglobset->cpsaa; i++)
        pglobset->apsaa[i] = LoadSaaFromBrx(1, pbis);
    pglobset->coid = ReadBufferedU8((BufferedStream *)pbis);
    pglobset->aoid = (int *)PvAllocSwClear(pglobset->coid * 4);
    pglobset->selected = 0;
    for (int i = 0; i < pglobset->coid; i++)
        pglobset->aoid[i] = ReadBufferedS32((BufferedStream *)pbis);
    pglobset->cglob = ReadBufferedS16((BufferedStream *)pbis);
    pglobset->aglob = (GLOBREC *)PvAllocSwClear(pglobset->cglob * sizeof(GLOBREC));
    pglobset->aglobi = (GLOBENTRY *)PvAllocSwClear(pglobset->cglob * sizeof(GLOBINFO));
    if (!fNoSub)
        pglobset->asubglob = (SUBGLOB *)PvAllocSwClear(pglobset->cglob * sizeof(SUBGLOB));
    for (int iglob = 0; iglob < pglobset->cglob; iglob++) {
        GLOBREC *pglob = &pglobset->aglob[iglob];
        GLOBINFO *pglobi = (GLOBINFO *)&pglobset->aglobi[iglob];
        SUBGLOB *psubglob = pglobset->asubglob ? &pglobset->asubglob[iglob] : 0;
        INFO_167320 info;
        memset(&info, 0, sizeof(info));
        short alevel[0x80];
        int clevel = ReadBufferedS8((BufferedStream *)pbis);
        if (clevel != 0) {
            ReadBufferedStreamBytes((BufferedStream *)pbis, clevel * 2, alevel);
            int cbSkip = ReadBufferedS32((BufferedStream *)pbis);
            if (!IsCurrentLevelListed(clevel, alevel)) {
                SkipBufferedStreamBytes(pbis, cbSkip);
                iglob--;
                pglobset->cglob--;
                continue;
            }
        }
        pglob->type = ReadBufferedS8((BufferedStream *)pbis);
        int count = ReadBufferedU16((BufferedStream *)pbis);
        pglobi->pxf = palo->PxfFromRef(ReadBufferedS16((BufferedStream *)pbis));
        pglob->c0 = ReadBufferedS8((BufferedStream *)pbis);
        float scale = ReadBufferedFloat((BufferedStream *)pbis);
        pglob->f4 = scale == FLT_MAX_167320 ? FLT_MAX_167320 : scale * __builtin_fabsf(scale);
        info.f0 = ReadBufferedFloat((BufferedStream *)pbis);
        pglobi->n0 = ReadBufferedS32((BufferedStream *)pbis);
        info.n8 = ReadBufferedS8((BufferedStream *)pbis);
        pglobi->fFlag = ReadBufferedS8((BufferedStream *)pbis);
        if (!fNoSub) {
            ReadBufferedVector3(pbis, (VECTOR *)psubglob->pos);
            psubglob->radius = ReadBufferedFloat((BufferedStream *)pbis);
            psubglob->field_0x14 = ReadBufferedU32((BufferedStream *)pbis);
            if ((psubglob->field_0x10 = ReadBufferedFloat((BufferedStream *)pbis)) == FLT_MAX_167320) {
                switch (pglob->type) {
                case 0:
                case 2:
                case 3:
                    psubglob->field_0x10 = 1e10f;
                    break;
                case 1:
                    psubglob->field_0x10 = 2000.0f;
                    break;
                }
            }
        }
        pglobi->type = pglob->type;
        pglobi->c = pglob->c0;
        if (pglob->f4 != FLT_MAX_167320)
            pglobi->fHasF = 1;
        switch (pglob->type) {
        case 0:
            LoadGlobFromBrx((GLOBSETEXT *const)pglobset, (GLOBRECBITS *)pglob, (GLOBENTRYBITS *)pglobi, (GLOBLOADINFO *)&info, psubglob, count, (BufferedStream *)pbis);
            break;
        case 1:
            LoadGlobSkinnedFromBrx((GLOBSETEXT *)pglobset, pglob, pglobi, (GLOBLOADINFO *)&info, psubglob, count, (BufferedStream *)pbis);
            break;
        case 2:
            LoadGlobStreamedFromBrx((GLOBSETEXT *)pglobset, pglob, pglobi, (GLOBLOADINFO *)&info, psubglob, count, (BufferedStream *)pbis);
            break;
        case 3:
            LoadGlobIndexedFromBrx((GLOBSETEXT *)pglobset, pglob, pglobi, (GLOBLOADINFO *)&info, psubglob, count, (BufferedStream *)pbis);
            break;
        }
        iglob += count;
    }
    LoadGlobsetBndTreeFromBrx(pglobset, (BufferedStream *)pbis);
}
