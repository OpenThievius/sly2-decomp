#include "sw.h"
#include "loot.h"
#include "clock.h"
extern SW B_003DD490;
/* UpdatePickLoot's view of the selected LOOTDEF: the flag that makes the loot drop from the thief once the clock passes a time (one reader) */
struct LOOTDEFTIMED { u8 unknown_0x0[0xC]; s32 timed; };
extern "C" void UpdateSo(LOOT *, float);
extern "C" void ReturnLootToGuard(LOOT *, int);
extern "C" void DropJtLoot(int);
void UpdatePickLoot(LOOT *loot, float dt)
{
    UpdateSo(loot, dt);
    int state = loot->state;
    if (state != 4) {
        if (state == 5) {
            if (5.0f <= g_2dded0.t - loot->tState)
                ReturnLootToGuard(loot, 0);
        }
    } else {
        if (((LOOTDEFTIMED *)loot->plootdefSel)->timed != 0 && g_2dded0.t >= ((float)B_003DD490.tEmit))
            DropJtLoot(loot->idThief);
    }
}
