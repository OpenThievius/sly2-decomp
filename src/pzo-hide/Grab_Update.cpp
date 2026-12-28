#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "pzo_hide.h"
extern "C" {
struct SO;
struct LO;
void UpdateSo(SO *pso);
s128 PosLoWorld(LO *plo);
struct SOHIT;
s32 SoHit_FAnimDone(SOHIT *psohit);
void Grab_SetState(struct GRAB *grab, s32 state);
extern float g_2be880;
extern void *g_2dfb80;
}
extern "C" void Grab_Update(GRAB *pgrab)
{
    int stateBefore;
    UpdateSo(pgrab);
    do {
        stateBefore = pgrab->state;
        switch (stateBefore) {
        case 0:
            if (g_2dfb80) {
                QW posPlayer = PosLoWorld((LO *)g_2dfb80);
                QW posAnchor = PosLoWorld((LO *)pgrab->anchor);
                float distance = LaneX(SqrtX(SquaredLength(VectorSub(posPlayer, posAnchor))));
                int inRange = distance < g_2be880;
                if (inRange) {
                    pgrab->pmount = (MOUNT *)g_2dfb80;
                    Grab_SetState(pgrab, 1);
                }
            }
            break;
        case 1:
            if (SoHit_FAnimDone(pgrab))
                Grab_SetState(pgrab, 2);
            break;
        }
    } while (pgrab->state != stateBefore);
}
