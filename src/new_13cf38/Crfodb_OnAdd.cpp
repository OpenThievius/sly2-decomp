// SPDX-License-Identifier: GPL-3.0-or-later
#include "crfodb.h"
#include "pmfarg.h"
#include "sw.h"
struct ATTACHPT;
extern "C" {
void AttachPt_OnAdd(struct ATTACHPT *attach);
void QueueSwCallbackOnce(void *psw, CRFODB *pcrfodb, PMFARG, s32 arg);
extern SW g_sw; /* the world */
extern PMFCONSTANT g_pmfCrfodbSpawnLoot;
void Crfodb_OnAdd(CRFODB *pcrfodb) {
    AttachPt_OnAdd((ATTACHPT *)pcrfodb);
    QueueSwCallbackOnce(&g_sw, pcrfodb, PMF_ARG(g_pmfCrfodbSpawnLoot, g_pmfCrfodbSpawnLoot.value), 0);
}
}
