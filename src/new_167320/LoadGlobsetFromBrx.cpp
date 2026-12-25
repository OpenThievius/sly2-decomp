#include "types.h"
#include "globset.h"
#include "so.h"
#include "alo.h"
struct BIS_167320;
struct REQ_167320 { int size; int align; };
struct GLOBREC { char c0; u8 unknown_0x1[2]; char type; float f4; u8 unknown_0x8[0x14 - 8]; };
struct GLOBINFO {
    int n0;
    void *pxf;
    u8 unknown_0x8[4];
    unsigned type : 3;
    unsigned c : 5;
    unsigned pad8b : 2;
    unsigned fHasF : 1;
    unsigned fFlag : 1;
    u8 unknown_0x10[0x28 - 0x10];
};
struct VEC_167320 { float x, y, z; };
struct INFO_167320 { float f0; int pad4; int n8; };
extern "C" {
void *memset(void *, int, unsigned int);
int ReadBufferedS8(BIS_167320 *);
unsigned ReadBufferedU8(BIS_167320 *);
int ReadBufferedS16(BIS_167320 *);
int ReadBufferedU16(BIS_167320 *);
int ReadBufferedS32(BIS_167320 *);
unsigned ReadBufferedU32(BIS_167320 *);
float ReadBufferedFloat(BIS_167320 *);
void ReadBufferedVector3(BIS_167320 *, VEC_167320 *);
void ReadBufferedStreamBytes(BIS_167320 *, int, void *);
void SkipBufferedStreamBytes(BIS_167320 *, int);
void *AllocateZeroedFrontMemory(REQ_167320 *);
SAA *func_001ED7A8(int, BIS_167320 *);
int IsCurrentLevelListed(int, short *);
void LoadGlobFromBrx(GLOBSET *, GLOBREC *, GLOBINFO *, INFO_167320 *, SUBGLOB *, int, BIS_167320 *);
void LoadGlobSkinnedFromBrx(GLOBSET *, GLOBREC *, GLOBINFO *, INFO_167320 *, SUBGLOB *, int, BIS_167320 *);
void LoadGlobStreamedFromBrx(GLOBSET *, GLOBREC *, GLOBINFO *, INFO_167320 *, SUBGLOB *, int, BIS_167320 *);
void LoadGlobIndexedFromBrx(GLOBSET *, GLOBREC *, GLOBINFO *, INFO_167320 *, SUBGLOB *, int, BIS_167320 *);
void LoadGlobsetBndTreeFromBrx(GLOBSET *, BIS_167320 *);
}

static inline void *PvAllocSwClear(int cb)
{
    REQ_167320 req;
    req.size = cb;
    req.align = 0x10;
    return AllocateZeroedFrontMemory(&req);
}

#define FLT_MAX_167320 3.40282347e+38f

extern "C" void LoadGlobsetFromBrx(GLOBSET *pglobset, ALO *palo, BIS_167320 *pbis)
{
    pglobset->palo = palo;
    int fNoSub = ReadBufferedS8(pbis);
    ReadBufferedVector3(pbis, (VEC_167320 *)pglobset->center);
    pglobset->radius = ReadBufferedFloat(pbis);
    pglobset->cpsaa = ReadBufferedU8(pbis);
    pglobset->apsaa = (SAA **)PvAllocSwClear(pglobset->cpsaa * 4);
    for (int i = 0; i < pglobset->cpsaa; i++)
        pglobset->apsaa[i] = func_001ED7A8(1, pbis);
    pglobset->coid = ReadBufferedU8(pbis);
    pglobset->aoid = (int *)PvAllocSwClear(pglobset->coid * 4);
    pglobset->selected = 0;
    for (int i = 0; i < pglobset->coid; i++)
        pglobset->aoid[i] = ReadBufferedS32(pbis);
    pglobset->cglob = ReadBufferedS16(pbis);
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
        short ashort[0x80];
        int cshort = ReadBufferedS8(pbis);
        if (cshort != 0) {
            ReadBufferedStreamBytes(pbis, cshort * 2, ashort);
            int cbSkip = ReadBufferedS32(pbis);
            if (!IsCurrentLevelListed(cshort, ashort)) {
                SkipBufferedStreamBytes(pbis, cbSkip);
                iglob--;
                pglobset->cglob--;
                continue;
            }
        }
        pglob->type = ReadBufferedS8(pbis);
        int count = ReadBufferedU16(pbis);
        pglobi->pxf = palo->PxfFromRef(ReadBufferedS16(pbis));
        pglob->c0 = ReadBufferedS8(pbis);
        float scale = ReadBufferedFloat(pbis);
        pglob->f4 = scale == FLT_MAX_167320 ? FLT_MAX_167320 : scale * __builtin_fabsf(scale);
        info.f0 = ReadBufferedFloat(pbis);
        pglobi->n0 = ReadBufferedS32(pbis);
        info.n8 = ReadBufferedS8(pbis);
        pglobi->fFlag = ReadBufferedS8(pbis);
        if (!fNoSub) {
            ReadBufferedVector3(pbis, (VEC_167320 *)psubglob->pos);
            psubglob->radius = ReadBufferedFloat(pbis);
            psubglob->field_0x14 = ReadBufferedU32(pbis);
            if ((psubglob->field_0x10 = ReadBufferedFloat(pbis)) == FLT_MAX_167320) {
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
            LoadGlobFromBrx(pglobset, pglob, pglobi, &info, psubglob, count, pbis);
            break;
        case 1:
            LoadGlobSkinnedFromBrx(pglobset, pglob, pglobi, &info, psubglob, count, pbis);
            break;
        case 2:
            LoadGlobStreamedFromBrx(pglobset, pglob, pglobi, &info, psubglob, count, pbis);
            break;
        case 3:
            LoadGlobIndexedFromBrx(pglobset, pglob, pglobi, &info, psubglob, count, pbis);
            break;
        }
        iglob += count;
    }
    LoadGlobsetBndTreeFromBrx(pglobset, pbis);
}
