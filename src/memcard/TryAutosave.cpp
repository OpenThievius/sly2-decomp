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

extern "C" SW B_003DD490;
extern "C" MEMCARDMENU B_002E6550;
extern "C" char B_002E65A0[]; /* the busy menu */
extern void *g_2deb4c;
extern "C" {
int FSwLoadBusy(struct SW *psw);
int IEpisodeCurrent(void);
struct SAVEPATH;
CRef RefGetGameSaveValue(SAVEPATH *path, SAVEDATA *data);
void CRef_Destruct(CRef *);
void MemcardMenu_SetState(MEMCARDMENU *menu, int state);
void func_001ABCE8(SAVE *save);
void BusyMenu_Show(void *);
}

/* Saves to the current slot when the world is not loading; the first time the player is told about autosaves instead. */
extern "C" void TryAutosave(SAVE *save, int force)
{
    if (save->pslotCur != 0) {
        if (FSwLoadBusy(&B_003DD490) == 0 && g_2deb4c == 0) {
            if (IEpisodeCurrent() != 0 || force != 0) {
                int warned = RefGetGameSaveValue(B_003DD490.psavepathAutosaveWarned, &B_003D4A60).m_tag.m_n;
                if (warned == 0) {
                    B_002E6550.mode = AFTER_SAVE_AUTOSAVE;
                    MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_AUTOSAVE_WARNING);
                } else {
                    func_001ABCE8(save);
                    BusyMenu_Show(B_002E65A0);
                }
            }
        }
    }
}
