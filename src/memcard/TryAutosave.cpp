// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "sw.h"
#include "memcard.h"
#include "memcardmenu.h"

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_AUTOSAVE_WARNING = 34
};

/* MEMCARDMENU::mode: what follows a save */
enum {
    AFTER_SAVE_AUTOSAVE = 3
};

extern "C" SW g_sw;
extern "C" MEMCARDMENU g_memcardmenu;
extern "C" MENU g_busymenu; /* the busy menu */
extern void *g_2deb4c;
extern "C" {
int FSwLoadBusy(struct SW *psw);
int IEpisodeCurrent(void);
struct SAVEPATH;
void CRef_Destruct(CRef *);
void MemcardMenu_SetState(MEMCARDMENU *menu, int state);
void func_001ABCE8(SAVE *save);
void BusyMenu_Show(MENU *menu);
}

/* Saves to the current slot when the world is not loading; the first time the player is told about autosaves instead. */
extern "C" void TryAutosave(SAVE *save, int force)
{
    if (save->pslotCur != 0) {
        if (FSwLoadBusy(&g_sw) == 0 && g_2deb4c == 0) {
            if (IEpisodeCurrent() != 0 || force != 0) {
                int warned = RefGetGameSaveValue(g_sw.psavepathAutosaveWarned, &g_savedata).m_tag.m_n;
                if (warned == 0) {
                    g_memcardmenu.mode = AFTER_SAVE_AUTOSAVE;
                    MemcardMenu_SetState(&g_memcardmenu, CARD_PROMPT_AUTOSAVE_WARNING);
                } else {
                    func_001ABCE8(save);
                    BusyMenu_Show(&g_busymenu);
                }
            }
        }
    }
}
