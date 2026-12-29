// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "sw.h"
#include "savevars.h"

extern SW g_sw;

#define EPISODE_COUNT 9
#define FLAG_PERCENT_WEIGHT 26 // what each set flag of RO_002A78F0 counts
#define FLAG_COUNT 8
extern "C" {
extern int g_aweightEpisode[];
extern const char RO_002A78F0[];
int SymidFindSymtab(SYMTAB *symtab, const char *name);
}

static inline int NGetSaveValue(SAVEPATH *path, unsigned char *pb)
{
    return RefGetGameSaveValue(path, (SAVEDATA *)pb).m_tag.m_n;
}

static inline int NClamp(int n, int nMin, int nMax)
{
    if (n < nMin)
        return nMin;
    if (n > nMax)
        return nMax;
    return n;
}

extern "C" int NPercentCompleteSaveData(SAVEVARS *psavevars, unsigned char *pb)
{
    int total = 0;
    int possible = 0;
    for (int iepisode = 0; iepisode < EPISODE_COUNT; iepisode++) {
        SAVEPATH *path = g_sw.apsavepathEpisodePercent[iepisode];
        int weight = g_aweightEpisode[iepisode];
        possible += weight * 100;
        if (path != 0)
            total += NGetSaveValue(path, pb) * weight;
    }
    possible += FLAG_COUNT * FLAG_PERCENT_WEIGHT;
    int symid = SymidFindSymtab(&psavevars->symtab, RO_002A78F0);
    for (int irec = 0; irec < psavevars->crec; irec++) {
        SAVEVARREC *prec = &psavevars->arec[irec];
        if (prec->savek == SAVEK_Bool && prec->symid == symid) {
            unsigned char *pbBits = pb + prec->ib;
            if (prec->cElement != 0) {
                for (int ibit = 0; ibit < prec->cElement; ibit++) {
                    int bit = (1 << (ibit % 8)) & 0xFF;
                    if (pbBits[ibit / 8] & bit)
                        total += FLAG_PERCENT_WEIGHT;
                }
            } else if (*pbBits != 0) {
                total += FLAG_PERCENT_WEIGHT;
            }
        }
    }
    if (total == 0)
        return 0;
    if (total == possible)
        return 100;
    int percent = total * 100 / possible;
    return NClamp(percent, 1, 99);
}
