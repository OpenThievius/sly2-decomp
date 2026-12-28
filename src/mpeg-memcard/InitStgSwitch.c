/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
struct SO;
struct STGSWITCH;

void InitSo(struct SO *so);
void SetAloInteract(struct SO *alo, unsigned mask, unsigned value);

void InitStgSwitch(struct STGSWITCH *pstgswitch) {
    InitSo((struct SO *)pstgswitch);
    SetAloInteract((struct SO *)pstgswitch, 0x03FFFFFF, 8);
    SetAloInteract((struct SO *)pstgswitch, 0x80001, 0);
}
