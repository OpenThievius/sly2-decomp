#include "sly2.h"
#include "bomb.h"
extern QW g_2a2dd0;
extern "C" void func_001A58D0(void *, void *, int);
extern "C" void func_001F4898(void *, QW);
extern "C" void func_001F4930(void *, QW);
extern "C" void SetSoCnstrForce(void *, int);
extern "C" void SetSoCnstrTorque(void *, int);
void func_0013B250(BOMB *b, LO *stick)
{
    b->field_0x1E8 = stick;
    func_001A58D0(b, stick->oid == 1 ? 0 : stick, 3);
    func_001F4898(b, g_2a2dd0);
    func_001F4930(b, g_2a2dd0);
    SetSoCnstrForce(b, 1);
    SetSoCnstrTorque(b, 1);
    b->HandleSpliceEvent(0x1B, 0, 0, 0, 0);
}
