#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct GRAB { char pad[0x1C0]; int state; int field1C4; void *pgrabbed; void *planchor; };
extern "C" {
void UpdateSo(GRAB *);
QW PosLoWorld(void *);
int func_0017F550(GRAB *);
void func_001815E8(GRAB *, int);
extern float g_2be880;
extern void *g_2dfb80;
}
extern "C" void func_00181478(GRAB *pgrab)
{
    int stateBefore;
    UpdateSo(pgrab);
    do {
        stateBefore = pgrab->state;
        switch (stateBefore) {
        case 0:
            if (g_2dfb80) {
                QW posPlayer = PosLoWorld(g_2dfb80);
                QW posAnchor = PosLoWorld(pgrab->planchor);
                float distance = LaneX(SqrtX(SquaredLength(VectorSub(posPlayer, posAnchor))));
                int inRange = distance < g_2be880;
                if (inRange) {
                    pgrab->pgrabbed = g_2dfb80;
                    func_001815E8(pgrab, 1);
                }
            }
            break;
        case 1:
            if (func_0017F550(pgrab))
                func_001815E8(pgrab, 2);
            break;
        }
    } while (pgrab->state != stateBefore);
}
