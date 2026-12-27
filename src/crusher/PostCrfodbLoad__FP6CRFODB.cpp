// SPDX-License-Identifier: GPL-3.0-or-later
#include "crfodb.h"
#include "sw.h"
extern "C" void func_00183F50();
extern "C" SW B_003DD490;
void PostCrfodbLoad__FP6CRFODB(CRFODB *pcrfodb)
{
    func_00183F50();
    pcrfodb->oid = B_003DD490.oidNext++;
}
