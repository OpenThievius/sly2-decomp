// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bomb.h"
extern QW g_2a2dd0;
struct LO;
extern "C" void func_001A58D0(LO *plo, LO *ploParent, int grf);
struct SO;
extern "C" void func_001F4898(SO *pso, QW velocity);
struct SO;
extern "C" void func_001F4930(SO *pso, QW velocity);
struct SO;
extern "C" void SetSoCnstrForce(SO *pso, int cnstr);
struct SO;
extern "C" void SetSoCnstrTorque(SO *pso, int cnstr);
/* Sticks the bomb to an object. */
extern "C" void func_0013B250(BOMB *pbomb, LO *plo)
{
    pbomb->field_0x1E8 = plo;
    func_001A58D0(pbomb, plo->oid == 1 ? 0 : plo, 3);
    func_001F4898(pbomb, g_2a2dd0);
    func_001F4930(pbomb, g_2a2dd0);
    SetSoCnstrForce(pbomb, 1);
    SetSoCnstrTorque(pbomb, 1);
    pbomb->HandleSpliceEvent(0x1B, 0, 0, 0, 0);
}
