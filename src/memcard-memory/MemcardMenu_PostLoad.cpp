#include "memcardmenu.h"
#include "blot.h"

extern "C" {
void MemcardMenu_SetState(MEMCARDMENU *pmenu, s32 state);
#ifdef __mips__
void Menu_PostLoad();
#else
void Menu_PostLoad(MENU *);
#endif

void MemcardMenu_PostLoad(MEMCARDMENU *pmenu) {
    s32 state;
    BLOT *pblot;

#ifdef __mips__
    Menu_PostLoad(); /* retail leaves its argument in $a0 */
#else
    Menu_PostLoad(pmenu);
#endif
    pblot = pmenu->pblot;
    if (pblot != 0) {
        pblot->fSlowsClock = 1;
        state = pmenu->state;
        if (state != -1) {
            MemcardMenu_SetState(pmenu, state);
        }
    }
}
}
