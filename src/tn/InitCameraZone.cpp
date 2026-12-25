// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "tn.h"
#include "sw.h"

#define OBJECT_FLAG_SET 2
#define NO_OVERRIDE (-1)

struct EightBytes { char bytes[8]; };
extern "C" {
extern const QW D_002C41C0;
extern const EightBytes D_002C41D0;
void InitXfm(void *);
void func_001A6CA8(void *, int);
void InitCameraZone(TN *ptn)
{
    InitXfm(ptn);
    const QW *initialValue = &D_002C41C0;
    ptn->field_0x178 = 2.0f;
    ptn->field_0x170 = 2.0f;
    ptn->field_0x17C = 1.0f;
    ptn->field_0x174 = 1.0f;
    ptn->field_0x180 = -1;
    ptn->field_0x1A0 = *initialValue;
    *(EightBytes *)ptn->field_0x1B0 = D_002C41D0;
    ptn->tnsOverride = NO_OVERRIDE;
    ptn->flags = 7;
    func_001A6CA8(ptn, 1);
    if (!(ptn->grfSw & 1))
        ptn->pgrfentry->grf |= OBJECT_FLAG_SET;
    else
        ptn->grfSw |= OBJECT_FLAG_SET;
}
}
