// SPDX-License-Identifier: GPL-3.0-or-later
#include "bentley.h"
extern "C" void InitJt(JT *);
struct RUNBLEND;
struct ALO;
extern "C" void func_0020B840(RUNBLEND *, ALO *, int);
extern "C" void *g_2dd5bc;
extern "C" void InitBentley(BENTLEY *pbentley)
{
    InitJt(pbentley);
    pbentley->state = -1;
    pbentley->field_0x16B0 = -1;
    pbentley->field_0x1040 = 0;
    pbentley->aimState = -1;
    pbentley->field_0x1800 = -1;
    pbentley->field_0x103C = 45.0f;
    pbentley->field_0x1048 = 125.0f;
    func_0020B840((RUNBLEND *)pbentley->PvBlendState1(), (ALO *)pbentley, 0x73);
    func_0020B840((RUNBLEND *)pbentley->PvBlendState7(), (ALO *)pbentley, 0x73);
    pbentley->field_0x3D8 = -70.0f;
    pbentley->field_0x1098 = -100.0f;
    pbentley->field_0x109C = 100.0f;
    pbentley->field_0x10A0 = 50.0f;
    pbentley->field_0x10A4 = -10.0f;
    pbentley->field_0x10A8 = 250.0f;
    f32 *pfield = &pbentley->field_0x10A8;
    pfield[2] = 1.0f;
    *(s32 *)&pfield[1] = 0;
    pfield[3] = 4500.0f;
    pbentley->field_0x1000 = 2;
    pbentley->aslot[1].gadget = 7;
    pbentley->aslot[2].gadget = 9;
    pbentley->aslot[3].gadget = 0xB;
    pbentley->aslot[4].gadget = 0xD;
    pbentley->aslot[5].gadget = 4;
    pbentley->aslot[0].gadget = 5;
    pbentley->field_0x1870 = 5;
    g_2dd5bc = pbentley;
}
