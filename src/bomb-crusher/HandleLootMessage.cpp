#include "loot.h"
extern "C" void HandleLoMessage(LO *plo, int msgid, void *pv);
extern "C" void SetLootState(LOOT *, int);
extern "C" void HandleLootMessage(LOOT *ploot, int msgid, void *pv)
{
    HandleLoMessage(ploot, msgid, pv);
    switch (msgid) {
    case 4:
        if (ploot->state == LOOTS_DROPPED)
            SetLootState(ploot, LOOTS_GONE);
        break;
    case 8:
        if (pv == ploot->psender) {
            switch (ploot->state) {
            case LOOTS_TO_JT: SetLootState(ploot, LOOTS_HELD); break;
            case LOOTS_TO_GUARD: SetLootState(ploot, LOOTS_CARRIED); break;
            }
        }
        break;
    }
}
