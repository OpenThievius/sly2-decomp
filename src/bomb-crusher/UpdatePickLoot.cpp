#include "sw.h"
#include "loot.h"
#include "clock.h"
extern SW B_003DD490;
extern "C" void UpdateSo(LOOT *, float);
extern "C" void ReturnLootToGuard(LOOT *, int);
extern "C" void DropJtLoot(JT *);
/* A dropped loot returns to its guard after 5 seconds; a timed loot is taken from Jt when the clock reaches the world's tEmit. */
extern "C" void UpdatePickLoot(LOOT *ploot, float dt)
{
    UpdateSo(ploot, dt);
    int state = ploot->state;
    if (state != LOOTS_HELD) {
        if (state == LOOTS_DROPPED) {
            if (5.0f <= g_2dded0.t - ploot->tState)
                ReturnLootToGuard(ploot, 0);
        }
    } else {
        if (ploot->plootdefSel->timed != 0 && g_2dded0.t >= ((float)B_003DD490.tEmit))
            DropJtLoot(ploot->pjt);
    }
}
