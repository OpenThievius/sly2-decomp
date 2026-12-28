#include "menu.h"
#include "joy.h"
#include "memcard.h"
#include "memcardmenu.h"
#include "pausemenu.h"
#include "sw.h"
extern SAVE B_002E65E0;
extern "C" {
void Menu_Update(MENU *);
int FJoyButtonPressed(JOY *, int);
int FJoyButtonPeek(JOY *, int);
void ClearPadPressedBits(JOY *, int);
void SetMemoryCardDisplayMode(MEMCARDMENU *, int);
void StartGameFromSave(SLOT *);
void StartNewGame(void *pmenu);
void OpenOptionsMenu(PAUSEITEM *caller);
int func_001A2C98();
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
void func_001A2C48(int *, int **);
void *memset(void *, int, unsigned);
void PauseMenu_Push(PAUSEMENU *, int, PAUSEITEM *, BLOT *, PAUSELABELS *);
void SelectLanguage(PAUSEITEM *);
extern MEMCARDMENU B_002E6550;
extern SW B_003DD490;
extern PAUSEMENU B_003D9ED0;
extern PAUSEITEM g_apauseitemLanguage[];
extern int D_002C35B8[];
extern PAUSELABELS D_002C35F0;
}

#ifdef VERSION_EU
#include "titlemenu.h"
extern "C" {
void MemcardMenu_SetState(MEMCARDMENU *, int);
extern s32 g_fTitleMenuStarted;
}
void RumbleUnknown1();

/* The language menu is TitleMenu_OpenLanguageMenu; a new game goes through the memory card menu when there are languages to choose from, and
   the four shoulder buttons held together ask for the demo. */
extern "C" void TitleMenu_Update(TITLEMENU *menu)
{
    Menu_Update(menu);
    if (menu->pblot == 0 || menu->fNewGamePending || B_002E65E0.state == 5)
        return;
    if (func_001A2C98() >= 2 && menu->pjoy && FJoyButtonPressed(menu->pjoy, JOYBTN_Triangle))
        TitleMenu_OpenLanguageMenu(menu);
    if (FTitleMenuNeedsLanguage(menu))
        return;
    g_fTitleMenuStarted = 1;
    RumbleUnknown1();
    if (menu->pjoy && FJoyButtonPressed(menu->pjoy, JOYBTN_Start)) {
        SLOT *slot = B_002E65E0.pslotNewest;
        B_002E65E0.pslotCur = slot;
        if (slot != 0) {
            SetMemoryCardDisplayMode(&B_002E6550, 1);
            StartGameFromSave(B_002E65E0.pslotCur);
        } else if (B_002E6550.phase == 0 && func_001A2C98() >= 2) {
            menu->fNewGamePending = 1;
            SetMemoryCardDisplayMode(&B_002E6550, 1);
        } else {
            StartNewGame(menu);
        }
        return;
    }
    if (menu->pjoy && FJoyButtonPeek(menu->pjoy, JOYBTN_Select) && (menu->pjoy->grfbtnLatest & (JOYBTN_Select | JOYBTN_R1)) == JOYBTN_Select) {
        ClearPadPressedBits(menu->pjoy, JOYBTN_Select);
        OpenOptionsMenu(0);
        return;
    }
    if (menu->pjoy && FJoyButtonPressed(menu->pjoy, JOYBTN_Shoulders) && (menu->pjoy->grfbtnLatest & JOYBTN_Shoulders) == JOYBTN_Shoulders) {
        SetMemoryCardDisplayMode(&B_002E6550, 3);
        MemcardMenu_SetState(&B_002E6550, 0x6D);
    }
}
#else
extern "C" void TitleMenu_Update(MENU *menu)
{
    Menu_Update(menu);
    if (menu->pblot == 0 || menu->pjoy == 0)
        return;
    if (FJoyButtonPressed(menu->pjoy, JOYBTN_Start)) {
        SLOT *slot = B_002E65E0.pslotNewest;
        B_002E65E0.pslotCur = slot;
        if (slot != 0) {
            SetMemoryCardDisplayMode(&B_002E6550, 1);
            StartGameFromSave(B_002E65E0.pslotCur);
        } else {
            StartNewGame(menu);
        }
        return;
    }
    if (FJoyButtonPeek(menu->pjoy, JOYBTN_Select) && (menu->pjoy->grfbtnLatest & (JOYBTN_Select | JOYBTN_R1)) == JOYBTN_Select) {
        ClearPadPressedBits(menu->pjoy, JOYBTN_Select);
        OpenOptionsMenu(0);
        return;
    }
    if (func_001A2C98() < 2)
        return;
    if (FJoyButtonPressed(menu->pjoy, JOYBTN_Triangle)) {
        void *blot = PloFindSwObject_thunk(&B_003DD490, 5, 0x5D6, 0);
        if (blot != 0) {
            int clanguage;
            int *ailanguage;
            func_001A2C48(&clanguage, &ailanguage);
            for (int ilanguage = 0; ilanguage < clanguage; ilanguage++) {
                int language = ailanguage[ilanguage];
                PAUSEITEM *item = &g_apauseitemLanguage[ilanguage];
                memset(item, 0, sizeof(PAUSEITEM));
                int kind = D_002C35B8[language];
                item->citemSub = language;
                item->pfnActivate = SelectLanguage;
                item->kind = kind;
            }
            PauseMenu_Push(&B_003D9ED0, clanguage, g_apauseitemLanguage, (BLOT *)blot, &D_002C35F0);
        }
    }
}
#endif
