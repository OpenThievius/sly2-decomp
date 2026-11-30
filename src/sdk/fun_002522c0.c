#include "types.h"
#include "ee.h"
typedef struct Unit {
    u8 unknown_0x0[0x828];
    int field828;
    u32 field82C;
    u8 unknown_0x830[0x18];
    int field848;
    int field84C;
} Unit;
extern s64 func_00251FC8(Unit *unit);
extern void func_00252358(void);
void func_002522C0(Unit *unit, u32 flags) {
    func_00252358();
    flags |= 0x40000000;
    EE_REGISTER(volatile u32, 0x10002000) = flags;
    flags &= 0xF0000000;
    unit->field82C = flags;
    if (flags == 0x20000000 || flags == 0x30000000 || flags == 0x40000000)
        unit->field828 = 0;
    else
        unit->field828 = 1;
    unit->field848 = (int)func_00251FC8(unit);
    unit->field84C = 0x20;
}
