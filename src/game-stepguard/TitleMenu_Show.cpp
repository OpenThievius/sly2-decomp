#include "titlemenu.h"
#include "memcard.h"
#include "blot.h"
extern "C" {
void RumbleUnknown1__Fv();
#ifdef VERSION_EU
extern SAVE g_save;
extern s32 g_fTitleMenuStarted; /* TitleMenu_Update sets it once no language is needed */
int GetLanguageCount();

/* The language has to be chosen first: several are offered, none is chosen yet and no save says which. */
int FTitleMenuNeedsLanguage(TITLEMENU *menu) {
    if (!g_fTitleMenuStarted && GetLanguageCount() >= 2 && g_save.pslotNewest == 0)
        return g_languageChosen == -1;
    return 0;
}

#endif
void TitleMenu_Show(TITLEMENU *menu) {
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
