#include "titlemenu.h"
#include "memcard.h"
#include "blot.h"
extern "C" {
void RumbleUnknown1__Fv();
#ifdef VERSION_EU
extern SAVE B_002E65E0;
extern s32 g_fTitleMenuStarted; /* 0x3E1D84: TitleMenu_Update sets it once no language is needed */
int func_001A2C98();

/* The language has to be chosen first: several are offered, none is chosen yet and no save says which. */
int FTitleMenuNeedsLanguage(TITLEMENU *menu) {
    if (!g_fTitleMenuStarted && func_001A2C98() >= 2 && B_002E65E0.pslotNewest == 0)
        return g_languageChosen == -1;
    return 0;
}

#endif
void func_001DD820(TITLEMENU *menu) {
#ifdef VERSION_EU
    menu->fNewGamePending = 0;
#endif
    if (menu->pblot) {
        menu->Slot10();
        menu->pblot->Select(-1);
#ifdef VERSION_EU
        if (FTitleMenuNeedsLanguage(menu))
            TitleMenu_OpenLanguageMenu(menu);
#else
        RumbleUnknown1__Fv();
#endif
    }
}
}
