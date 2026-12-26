#include "titlemenu.h"
#include "blot.h"

extern "C" {
void func_001DD888(TITLEMENU *menu) {
#ifdef VERSION_EU
    menu->fNewGamePending = 0;
#endif
    if (menu->pblot != 0) {
        menu->Slot11();
        menu->pblot->Hide();
    }
}

}
