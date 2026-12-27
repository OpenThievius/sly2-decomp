// SPDX-License-Identifier: GPL-3.0-or-later
#include "hbsk.h"
extern "C" {
struct SO;
void CSo_Clone(SO *pso, SO *psoBase);
void CloneHbsk__FP4HBSKT0(HBSK *phbsk, HBSK *phbskSource) {
    DLE dle = phbsk->dle;
    CSo_Clone(phbsk, phbskSource);
    phbsk->dle = dle;
}
}
