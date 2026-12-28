#include "ee.h"
typedef unsigned int u32;
typedef struct Unit {
    char unknown_0x0[0xE8];
    int fieldE8;
    char unknown_0xEC[0x174 - 0xEC];
    int field174;
    int field178;
    int field17C;
    int field180;
    int field184;
    int field188;
    int field18C;
    int field190;
    int field194;
    int field198;
} Unit;
extern "C" unsigned GetIpuBits(Unit *unit, unsigned count);
#define HW_REGISTER (EE_REGISTER(u32, 0x10002010))
#define HW_VOLATILE (EE_REGISTER(volatile u32, 0x10002010))
extern "C" void _pictureCodingExtension(Unit *unit) {
    unit->field174 = GetIpuBits(unit, 4);
    unit->field178 = GetIpuBits(unit, 4);
    unit->field17C = GetIpuBits(unit, 4);
    unit->field180 = GetIpuBits(unit, 4);
    HW_REGISTER = (HW_REGISTER & 0xFFFCFFFF) | (GetIpuBits(unit, 2) << 16);
    int value = GetIpuBits(unit, 2);
    unit->field184 = value;
    if (unit->fieldE8 == 0)
        unit->fieldE8 = value;
    unit->field188 = GetIpuBits(unit, 1);
    unit->field18C = GetIpuBits(unit, 1);
    unit->field190 = GetIpuBits(unit, 1);
    HW_VOLATILE = (HW_VOLATILE & 0xFFBFFFFF) | (GetIpuBits(unit, 1) << 22);
    HW_VOLATILE = (HW_VOLATILE & 0xFFDFFFFF) | (GetIpuBits(unit, 1) << 21);
    HW_VOLATILE = (HW_VOLATILE & 0xFFEFFFFF) | (GetIpuBits(unit, 1) << 20);
    unit->field194 = GetIpuBits(unit, 1);
    GetIpuBits(unit, 1);
    unit->field198 = GetIpuBits(unit, 1);
    if (GetIpuBits(unit, 1) != 0) {
        GetIpuBits(unit, 1);
        GetIpuBits(unit, 3);
        GetIpuBits(unit, 1);
        GetIpuBits(unit, 7);
        GetIpuBits(unit, 8);
    }
}
