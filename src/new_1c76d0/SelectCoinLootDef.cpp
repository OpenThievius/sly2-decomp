#include "sly2.h"
#include "coin.h"
struct SO;
extern "C" void func_001F6A68(SO *pso);
struct SO;
extern "C" void func_001F6978(SO *pso, int oid);
/* Selects the loot entry with the id, or the first entry if none has it, and updates the coin's meshes to match. */
extern "C" void SelectCoinLootDef(COIN *coin, int id)
{
    for (int iloot = 0;; iloot++) {
        if (!(iloot < coin->cloot)) {
            coin->cur = coin->aloot;
            break;
        }
        COINLOOTDEF *loot = &coin->aloot[iloot];
        if (id == loot->id) {
            coin->cur = loot;
            break;
        }
    }
    func_001F6A68(coin);
    for (int imesh = 0; imesh < coin->cur->cmesh; imesh++)
        func_001F6978(coin, coin->cur->ameshShown[imesh]);
}
