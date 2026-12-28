#include "titlemenu.h"
#include "blot.h"

extern "C" {
void TitleMenu_Hide(TITLEMENU *menu) {
#ifdef VERSION_EU
    menu->fNewGamePending = 0;
#endif
    if (menu->pblot != 0) {
        menu->Slot11();
        menu->pblot->Hide();
    }
}

}
