// SPDX-License-Identifier: GPL-3.0-or-later
#include "prizespewer.h"
#include "soproperty.h"

extern "C" {
struct SO;
void PostSoLoad(SO *pso);
struct SO;
void SetSoProperties(SO *pso, int cproperty, const SOPROPERTY *aproperty);
void ReplaceSma(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, SMA **ppsma);
extern unsigned int g_asopropertyPrizeSpewer[12]; /* as src/data/new_1c0920.cpp defines it: SetSoProperties reads it as 4 SOPROPERTY records */

void PostPrizeSpewerLoad(PrizeSpewer *pspewer) {
    PostSoLoad(pspewer);
    SetSoProperties(pspewer, 4, (const SOPROPERTY *)g_asopropertyPrizeSpewer);
    ReplaceSma(pspewer->psm, (ALO *)pspewer, -1, 0, &pspewer->psma);
}

}
