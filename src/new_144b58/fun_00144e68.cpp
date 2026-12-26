#include "types.h"
#include "goals.h"
struct Src_144E68 : GOAL { int i30; float f34; int i38; float f3C; s128 v40; };
extern "C" {
void GoalGotoPos_SetPos(Src_144E68 *, s128);
void func_001EEF70();
GOALFOLLOWCRVVJOY *func_00205438(STEP *, int);
void func_00144E68(Src_144E68 *src) {
    func_001EEF70();
    GOALFOLLOWCRVVJOY *dst = func_00205438(src->pstep, 0xA8);
    dst->field_0x40 = src->i30;
    dst->field_0x64 = src->f34;
    dst->field_0xCC = src->i38;
    dst->field_0xD0 = src->f3C;
    GoalGotoPos_SetPos(src, src->v40);
    dst->Activate();
}
}
