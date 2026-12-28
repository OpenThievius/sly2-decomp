// SPDX-License-Identifier: GPL-3.0-or-later
#include "crfodb.h"
#include "sw.h"
extern "C" void func_00183F50();
extern "C" SW g_sw;
void PostCrfodbLoad__FP6CRFODB(CRFODB *pcrfodb)
{
    func_00183F50();
    pcrfodb->oid = g_sw.oidNext++;
}
