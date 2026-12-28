#include "cref.h"
#include "shopmenu.h"
extern SHOPMENU g_shopmenu;
#include "sw.h"
extern SW g_sw;
extern LOOTROW g_alootrow[];
extern "C" const char RO_002A79A0[];
extern "C" const char RO_002A79D0[];
extern "C" const char RO_002A79D8[];
extern "C" const char RO_002A7A30[];
extern "C" int sprintf(char *, const char *, ...);
extern "C" char *strcpy(char *, const char *);
extern "C" CRef GetSaveValueByName(const char *first, ...);
extern "C" const char *PchzStringFromId(void *, int);

extern "C" void GetLootRowName(char *pchz, int irow)
{
    int sid = -1;
    int cloot = 0;
    unsigned loot = g_shopmenu.arow[g_shopmenu.ifirst + irow].id;
    if (loot < CLOOTROW) {
        CRef ref;
        ref.m_tagk = TAGK_Nil;
        char achzIndex[0x20];
        sprintf(achzIndex, RO_002A79A0, loot);
        ref = GetSaveValueByName(RO_002A79D0, RO_002A79D8, achzIndex, 0);
        sid = g_alootrow[loot].sidName;
        cloot = ref.m_tag.m_n;
    }
    if (sid != -1) {
        strcpy(pchz, PchzStringFromId(&g_sw, sid));
        if (cloot > 1)
            sprintf(pchz, RO_002A7A30, pchz, cloot);
    } else {
        pchz[0] = 0;
    }
}
