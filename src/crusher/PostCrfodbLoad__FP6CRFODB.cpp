// SPDX-License-Identifier: GPL-3.0-or-later
#include "crfodb.h"
#include "sw.h"
extern "C" void AttachPt_PostLoad();
extern "C" SW g_sw;
void PostCrfodbLoad__FP6CRFODB(CRFODB *pcrfodb)
{
    AttachPt_PostLoad();
    pcrfodb->oid = g_sw.oidNext++;
}
