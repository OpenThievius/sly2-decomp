// SPDX-License-Identifier: GPL-3.0-or-later
#include "crfodb.h"
extern "C" void AttachPt_Init(struct ATTACHPT *attach);

void InitCrfodb__FP6CRFODB(void *pv)
{
    AttachPt_Init((ATTACHPT *)pv);
    CRFODB *pcrfodb = (CRFODB *)pv;
    pcrfodb->idLootDefault = 0x2BC;
    pcrfodb->kind = -1;
    pcrfodb->field_0x18C = 15.0f;
}
