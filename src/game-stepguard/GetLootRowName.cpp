#include "cref.h"
#include "shopmenu.h"
extern SHOPMENU B_003DA150;
#include "sw.h"
extern SW B_003DD490;
extern LOOTROW D_002C3288[];
extern "C" const char RO_002A79A0[];
extern "C" const char RO_002A79D0[];
extern "C" const char RO_002A79D8[];
extern "C" const char RO_002A7A30[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern "C" CRef func_001D8A38(const char *, const char *, const char *, int);
const char *PchzStringFromId(void *, int);

void GetLootRowName(char *pchz, int irow)
{
    int sid = -1;
    int cloot = 0;
    unsigned loot = B_003DA150.arow[B_003DA150.ifirst + irow].id;
    if (loot < CLOOTROW) {
        CRef ref;
        ref.m_tagk = TAGK_Nil;
        char achzIndex[0x20];
        sprintf(achzIndex, RO_002A79A0, loot);
        ref = func_001D8A38(RO_002A79D0, RO_002A79D8, achzIndex, 0);
        sid = D_002C3288[loot].sidName;
        cloot = ref.m_tag.m_n;
    }
    if (sid != -1) {
        strcpy(pchz, PchzStringFromId(&B_003DD490, sid));
        if (cloot > 1)
            sprintf(pchz, RO_002A7A30, pchz, cloot);
    } else {
        pchz[0] = 0;
    }
}
