#include "sly2.h"
extern char g_vtableJumper[];
struct A { int field_0x0; int field_0x4; int field_0x8; void* pvtable; int state; };
extern "C" A* InitJumper(A* pjumper)
{
    pjumper->pvtable=g_vtableJumper; pjumper->state=-1; pjumper->field_0x0=0; pjumper->field_0x4=0;
    return pjumper;
}
