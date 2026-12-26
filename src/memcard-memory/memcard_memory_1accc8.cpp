// SPDX-License-Identifier: GPL-3.0-or-later
// Retail 0X1ACCC8-0X1AE150: one source file, its end from the constructor list (config/us/whole_files.tsv).
// The memory card menu: what its prompts do, the slot pages' items and texts, and the busy menu shown while the card works.
#include "clock.h"
#include "splicesizes.h"
#include "sly2.h"
#include "gamesave.h"
#include "types.h"
#include "cref.h"
#include "memcardmenu.h"
#include "memcard.h"
#include "pausemenu.h"
#include "titlemenu.h"
#include "sw.h"
#include "joy.h"
#include "menu.h"
#include "blot.h"

#ifndef __mips__
#include "sw.h"
extern "C" SW B_003DD490;
#endif

#define STATIC_INIT_PRIORITY 0xFFFF

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_READY = 6
};

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_REPORT = 1,
    CARD_MENU_PHASE_DISMISSED = 2
};

/* the card menu's state: the prompt it shows, by the id of its text */
enum {
    CARD_PROMPT_NO_CARD = 17,
    CARD_PROMPT_UNFORMATTED = 18,
    CARD_PROMPT_FORMATTING = 19,
    CARD_PROMPT_FORMAT_FAILED = 20,
    CARD_PROMPT_NO_SAVE_FILES = 21,
    CARD_PROMPT_CREATING_FILES = 22,
    CARD_PROMPT_CREATE_FAILED = 23,
    CARD_PROMPT_CARD_FULL = 24,
    CARD_PROMPT_SAVING = 26,
    CARD_PROMPT_CONFIRM_OVERWRITE = 28,
    CARD_PROMPT_SAVE_FAILED = 29,
    CARD_PROMPT_CONFIRM_ERASE = 32,
    CARD_PROMPT_ERASING = 33,
    CARD_PROMPT_AUTOSAVE_WARNING = 34,
    CARD_PROMPT_AUTOSAVE_FAILED = 35,
    CARD_PROMPT_CARD_REMOVED = 36,
#ifdef VERSION_EU
    CARD_PROMPT_LOAD_NEEDS_CARD = 46,
    CARD_PROMPT_TITLE = 109 /* TitleMenu_Update shows it on the title screen */
#else
    CARD_PROMPT_LOAD_NEEDS_CARD = 46
#endif
};

/* MEMCARDMENU::mode: what follows a save */
enum {
    AFTER_SAVE_RESTART_BOOT_QUEUE = 1,
    AFTER_SAVE_CLOSE_PAUSE_MENU = 2,
    AFTER_SAVE_AUTOSAVE = 3
};

/* MemcardMenu_KindOfState: a message to dismiss, or a yes or no question */
enum {
    PROMPT_KIND_MESSAGE = 1,
    PROMPT_KIND_QUESTION = 2
};

/* the kind of slot page the pause menu shows (func_001B0078), by the id of its title */
enum {
    SLOT_PAGE_SAVE = 0x19,
    SLOT_PAGE_NEW_GAME = 0x1E,
    SLOT_PAGE_LOAD = 0x1F
};

#define BUTTON_CONFIRM 0x80
#define BUTTON_CANCEL 0x10
#define SLOT_COUNT 3
#define BLOTS_SHOWN 2

/* a pointer to member function: the job of the card's thread */
struct CallbackConstant { s64 v; } __attribute__((packed));

struct MEMCARD;

extern "C" void StartBackgroundJob_1ACCC8(MEMCARD *, MCPMFARG);

extern "C" int FJoyButtonPressed(JOY *, int);

extern "C" int FMemcardThreadValid__FP7MEMCARD_1ACCC8(void *);

extern "C" int FSwLoadBusy(void *);

extern "C" void MemcardMenu_ClearState(MEMCARDMENU *);

extern "C" int MemcardMenu_KindOfState(MEMCARDMENU *);

extern "C" void MemcardMenu_SetState(MEMCARDMENU *, int);

extern "C" void PauseMenu_Close(void *);

extern "C" void RestartBootQueue(void);

extern "C" void func_001ACFE0(MEMCARDMENU *);

extern "C" void func_001AD168_1ACCC8(MEMCARDMENU *);

extern "C" SAVE B_002E65E0;

extern "C" char B_002F633C[];

extern "C" PAUSEMENU B_003D9ED0;

extern "C" SW B_003DD490;

extern "C" const CallbackConstant D_002A6D88;

#ifdef VERSION_EU
extern "C" TITLEMENU B_003DA530;

extern "C" void SetMemoryCardDisplayMode(MEMCARDMENU *, int);

extern "C" void StartGameFromSave(void *);
#endif

/* Once the prompt has been up for a moment: takes the player's answer, or moves on when the card's thread is done. */
extern "C" void MemcardMenu_Update(MEMCARDMENU *menu)
{
    BLOT *blot = menu->pblot;
    if (blot == 0 || blot->blots != BLOTS_SHOWN || blot->field_0x64 != BLOTS_SHOWN || FSwLoadBusy(&B_003DD490) != 0)
        return;
    if (g_2dded0.tReal - menu->pblot->time <= 0.1f)
        return;
    {
        int promptKind = MemcardMenu_KindOfState(menu);
        if (promptKind != PROMPT_KIND_MESSAGE) {
            if (promptKind == PROMPT_KIND_QUESTION && menu->pjoy != 0) {
                if (FJoyButtonPressed(menu->pjoy, BUTTON_CONFIRM) != 0) {
                    func_001AD168_1ACCC8(menu);
                    return;
                }
                if (menu->pjoy != 0 && FJoyButtonPressed(menu->pjoy, BUTTON_CANCEL) != 0) {
                    func_001ACFE0(menu);
                    return;
                }
            }
        } else if (menu->pjoy != 0 && FJoyButtonPressed(menu->pjoy, BUTTON_CONFIRM) != 0) {
            func_001ACFE0(menu);
            return;
        }
        switch (menu->state) {
        case CARD_PROMPT_CONFIRM_ERASE:
        case CARD_PROMPT_AUTOSAVE_WARNING:
            if (menu->phase != CARD_MENU_PHASE_REPORT)
                MemcardMenu_ClearState(menu);
            break;
        case CARD_PROMPT_NO_CARD:
        case CARD_PROMPT_UNFORMATTED:
        case CARD_PROMPT_NO_SAVE_FILES:
        case CARD_PROMPT_CARD_FULL:
        case CARD_PROMPT_LOAD_NEEDS_CARD:
            if (B_002E65E0.state == MEMORY_CARD_STATE_READY)
                MemcardMenu_ClearState(menu);
            break;
        case CARD_PROMPT_FORMATTING:
            if (FMemcardThreadValid__FP7MEMCARD_1ACCC8(B_002F633C) == 0) {
                if (B_002E65E0.mc.busy == 0) {
                    StartBackgroundJob_1ACCC8((MEMCARD *)B_002F633C, MCPMF_ARG(D_002A6D88));
                    MemcardMenu_SetState(menu, CARD_PROMPT_CREATING_FILES);
                } else {
                    MemcardMenu_SetState(menu, CARD_PROMPT_FORMAT_FAILED);
                }
            }
            break;
        case CARD_PROMPT_CREATING_FILES:
            if (FMemcardThreadValid__FP7MEMCARD_1ACCC8(B_002F633C) == 0) {
#ifdef VERSION_EU
                if (B_002E65E0.mc.busy == 0) {
                    if (B_003DA530.fNewGamePending != 0) {
                        if (B_002E65E0.state == MEMORY_CARD_STATE_READY) {
                            MemcardMenu_ClearState(menu);
                            SetMemoryCardDisplayMode(menu, CARD_MENU_PHASE_REPORT);
                            B_002E65E0.pslotCur = B_002E65E0.pslotNewest;
                            StartGameFromSave(B_002E65E0.pslotCur);
                        }
                    } else {
                        MemcardMenu_ClearState(menu);
                    }
                } else {
                    MemcardMenu_SetState(menu, CARD_PROMPT_CREATE_FAILED);
                }
#else
                if (B_002E65E0.mc.busy != 0)
                    MemcardMenu_SetState(menu, CARD_PROMPT_CREATE_FAILED);
                else
                    MemcardMenu_ClearState(menu);
#endif
            }
            break;
        case CARD_PROMPT_SAVING:
            if (FMemcardThreadValid__FP7MEMCARD_1ACCC8(B_002F633C) == 0) {
                if (B_002E65E0.mc.busy == 0) {
                    MemcardMenu_ClearState(menu);
                    int afterSave = menu->mode;
                    switch (afterSave) {
                    case AFTER_SAVE_RESTART_BOOT_QUEUE:
                        RestartBootQueue();
                        break;
                    case AFTER_SAVE_CLOSE_PAUSE_MENU:
                        PauseMenu_Close(&B_003D9ED0);
                        break;
                    }
                } else if (menu->mode == AFTER_SAVE_AUTOSAVE) {
                    MemcardMenu_SetState(menu, CARD_PROMPT_AUTOSAVE_FAILED);
                } else {
                    MemcardMenu_SetState(menu, CARD_PROMPT_SAVE_FAILED);
                }
            }
            break;
        case CARD_PROMPT_ERASING:
            if (FMemcardThreadValid__FP7MEMCARD_1ACCC8(B_002F633C) == 0) {
                B_002E65E0.pslotInit = 0;
                if (B_002E65E0.mc.busy == 0)
                    MemcardMenu_ClearState(menu);
                else
                    MemcardMenu_SetState(menu, CARD_PROMPT_SAVE_FAILED);
            }
            break;
        }
    }
}

#ifndef VERSION_EU
extern "C" TITLEMENU B_003DA530;
#endif

extern "C" int CGc_FFindScreen(void *);

extern "C" int func_001B0160(PAUSEMENU *);

extern "C" int func_001B0108(PAUSEMENU *);

extern "C" void SetMemoryCardDisplayMode(MEMCARDMENU *, int);

extern "C" void PauseMenu_Pop(PAUSEMENU *);

extern "C" void StartNewGame(void *);

extern "C" void func_001ABD40(void *);

/* The card menu's answer to a confirmed prompt, by state: leave the menu (and start a new game when the title asked), clear the
   state, or (the autosave warning) note in the save that the player was warned and go on to the save. */
extern "C" void func_001ACFE0(MEMCARDMENU *menu)
{
    switch (menu->state) {
    case CARD_PROMPT_NO_CARD:
    case CARD_PROMPT_UNFORMATTED:
    case CARD_PROMPT_NO_SAVE_FILES:
    case CARD_PROMPT_CARD_FULL:
        if (CGc_FFindScreen(&B_003DA530) != 0) {
            if (func_001B0160(&B_003D9ED0) != 0) {
                MemcardMenu_ClearState(menu);
                SetMemoryCardDisplayMode(menu, CARD_MENU_PHASE_DISMISSED);
                PauseMenu_Close(&B_003D9ED0);
                StartNewGame(&B_003DA530);
                return;
            }
        }
#ifdef VERSION_EU
        if (B_003DA530.fNewGamePending != 0) {
            MemcardMenu_ClearState(menu);
            SetMemoryCardDisplayMode(menu, CARD_MENU_PHASE_DISMISSED);
            StartNewGame(&B_003DA530);
            return;
        }
#endif
    case CARD_PROMPT_FORMAT_FAILED:
    case CARD_PROMPT_CREATE_FAILED:
    case CARD_PROMPT_SAVE_FAILED:
    case CARD_PROMPT_AUTOSAVE_FAILED:
    case CARD_PROMPT_CARD_REMOVED:
    case CARD_PROMPT_LOAD_NEEDS_CARD:
        MemcardMenu_ClearState(menu);
        SetMemoryCardDisplayMode(menu, CARD_MENU_PHASE_DISMISSED);
        if (func_001B0108(&B_003D9ED0) != 0)
            PauseMenu_Pop(&B_003D9ED0);
        break;
    case 0x1B:
    case CARD_PROMPT_CONFIRM_OVERWRITE:
    case CARD_PROMPT_CONFIRM_ERASE:
        MemcardMenu_ClearState(menu);
        break;
    case CARD_PROMPT_AUTOSAVE_WARNING:
        B_003D4A60.SetBool(B_003DD490.psavepathAutosaveWarned, 1);
        if (menu->mode <= AFTER_SAVE_AUTOSAVE) {
            if (menu->mode > 0) {
                MemcardMenu_SetState(menu, CARD_PROMPT_SAVING);
                func_001ABD40(&B_002E65E0);
            }
        }
        break;
#ifdef VERSION_EU
    case CARD_PROMPT_TITLE:
        B_003DA530.fLaunchDemo = 1;
        break;
#endif
    }
}

extern "C" void StartBackgroundJob(MEMCARD *, MCPMFARG);

extern "C" void func_001AD3E0();

extern "C" const CallbackConstant D_002A6E88;

extern "C" const CallbackConstant D_002A6E90;

extern char B_002F633C[];

/* The answer yes to a question, by state: save over the slot, format the card, create the save files or erase them. */
extern "C" void func_001AD168(MEMCARDMENU *menu)
{
    switch (menu->state) {
    case CARD_PROMPT_CONFIRM_OVERWRITE:
        func_001AD3E0();
        break;
    case CARD_PROMPT_UNFORMATTED:
        StartBackgroundJob((MEMCARD *)B_002F633C, MCPMF_ARG(D_002A6E88));
        MemcardMenu_SetState(menu, CARD_PROMPT_FORMATTING);
        break;
    case CARD_PROMPT_NO_SAVE_FILES:
        StartBackgroundJob((MEMCARD *)B_002F633C, MCPMF_ARG(D_002A6D88));
        MemcardMenu_SetState(menu, CARD_PROMPT_CREATING_FILES);
        break;
    case CARD_PROMPT_CONFIRM_ERASE:
        StartBackgroundJob((MEMCARD *)B_002F633C, MCPMF_ARG(D_002A6E90));
        MemcardMenu_SetState(menu, CARD_PROMPT_ERASING);
        break;
    }
}

#ifdef __mips__
extern "C" void *B_003E0FAC;
#else
#define B_003E0FAC (*(void * *)&(*(SW *)&B_003DD490).psavepathDt)
#endif

// The menu item of a save slot: the slot index and the flags word func_001AD250, SlotItem_Load and func_001AD480 read.
struct SLOTITEM { u8 unknown_0x0[8]; int slot; u8 unknown_0xC[0x10]; unsigned flags; };

extern "C" CRef RefGetGameSaveValue(void *, void *);

extern "C" void ResetSaveKeepingOptions(void *, int);

extern "C" void StartGameFromSave(void *);

extern "C" void *NewEmitter(int);

extern "C" void SetEmitterUnpositioned(void *, void *);

/* A slot of the new game page: starts a game in an empty one; a slot in use only makes emitter 0x36. */
extern "C" void func_001AD250(SLOTITEM *item)
{
    SLOT *slot = &B_002E65E0.aslot[item->slot];
    float playTime = RefGetGameSaveValue(B_003E0FAC, slot).m_tag.m_g;
    if (playTime == 0.0f) {
        B_002E65E0.pslotCur = slot;
        ResetSaveKeepingOptions(slot, 1);
        StartGameFromSave(B_002E65E0.pslotCur);
    } else {
        void *emitter = NewEmitter(0x36);
        SetEmitterUnpositioned(emitter, 0);
        if (item != 0)
            item->flags |= 2;
    }
}

/* A slot of the load page: loads its game, or starts one when it is empty. */
void SlotItem_Load(SLOTITEM *item)
{
    SLOT *slot = &B_002E65E0.aslot[item->slot];
    float playTime = RefGetGameSaveValue(B_003E0FAC, slot).m_tag.m_g;
    B_002E65E0.pslotCur = slot;
    if (playTime == 0.0f) {
        ResetSaveKeepingOptions(slot, 1);
        StartGameFromSave(B_002E65E0.pslotCur);
    } else {
        StartGameFromSave(slot);
        if (item != 0)
            item->flags |= 2;
    }
}

extern SAVE B_002E65E0;

extern MEMCARDMENU B_002E6550;

#ifdef __mips__
extern void *B_003E0FE4;
#else
#define B_003E0FE4 (*(void * *)&(*(SW *)&B_003DD490).psavepathAutosaveWarned)
#endif

/* Saves to the slot chosen, after the autosave warning when the player has not seen it. */
void func_001AD3E0()
{
    B_002E65E0.pslotCur = B_002E65E0.pslotInit;
    B_002E6550.mode = AFTER_SAVE_CLOSE_PAUSE_MENU;
    int warned = RefGetGameSaveValue(B_003E0FE4, &B_003D4A60).m_tag.m_n;
    if (warned == 0) {
        MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_AUTOSAVE_WARNING);
    } else {
        MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_SAVING);
        func_001ABD40(&B_002E65E0);
    }
}

/* A slot of the save page: saves, after a question when the slot is in use. */
extern "C" void func_001AD480(SLOTITEM *item)
{
    SLOT *slot = &B_002E65E0.aslot[item->slot];
    float playTime = RefGetGameSaveValue(B_003E0FAC, slot).m_tag.m_g;
    B_002E65E0.pslotInit = slot;
    if (playTime == 0.0f)
        func_001AD3E0();
    else
        MemcardMenu_SetState(&B_002E6550, CARD_PROMPT_CONFIRM_OVERWRITE);
    if (item != 0)
        item->flags |= 2;
}

extern "C" SW B_003DD490_1AD538;

extern "C" MEMCARDMENU B_002E6550_1AD538;

extern "C" SAVE B_002E65E0_1AD538;

extern "C" PAUSEMENU B_003D9ED0_1AD538;

extern "C" void SetMemoryCardDisplayMode_1AD538(MEMCARDMENU *, int);

extern "C" CRef RefGetGameSaveValue_1AD538(void *, void *);

extern "C" int func_001B0078_1AD538(PAUSEMENU *);

/* the save variable "dt" of one slot: zero for an empty one */
static inline float SaveValue(int index)
{
    SLOT *slot = &B_002E65E0_1AD538.aslot[index];
    return RefGetGameSaveValue_1AD538(B_003DD490_1AD538.psavepathDt, slot).m_tag.m_g;
}

/* Opens a slot page: puts its cursor on the first empty slot (new game), the first in use (load) or the current one (save). */
extern "C" void func_001AD538(void)
{
    float playTimes[SLOT_COUNT];
    SetMemoryCardDisplayMode_1AD538(&B_002E6550_1AD538, CARD_MENU_PHASE_REPORT);
    if (B_003D9ED0_1AD538.depth > 0) {
        PAUSEPAGE *page = &B_003D9ED0_1AD538.apage[B_003D9ED0_1AD538.depth - 1];
        for (int index = 0; index < SLOT_COUNT; index++) {
            playTimes[index] = SaveValue(index);
        }
        switch (func_001B0078_1AD538(&B_003D9ED0_1AD538)) {
        case SLOT_PAGE_NEW_GAME:
            for (int index = 0; index < SLOT_COUNT; index++) {
                if (playTimes[index] == 0.0f) {
                    page->iitemCur = index;
                    break;
                }
            }
            break;
        case SLOT_PAGE_LOAD:
            for (int index = 0; index < SLOT_COUNT; index++) {
                if (playTimes[index] != 0.0f) {
                    page->iitemCur = index;
                    break;
                }
            }
            break;
        case SLOT_PAGE_SAVE:
            if (B_002E65E0_1AD538.pslotCur != 0)
                page->iitemCur = (int)(B_002E65E0_1AD538.pslotCur - B_002E65E0_1AD538.aslot);
            break;
        }
    }
}

/* a slot page's item, as far as func_001AD740 reads it (its name is part of the function's symbol) */
struct ITEM_1AD740 { u8 unknown_0x0[8]; int slotIndex; };

/* the labels of the page's blot, one per slot */
#define LABEL_SLOT 0x5C5
#define LABEL_SLOT_SELECTED 0x5C8

extern "C" void PlayBlotSpriteLabel(void *, int);

/* Each frame of a slot item: leaves the page when the card is gone, else plays the slot's label. */
void func_001AD740(ITEM_1AD740 *item)
{
    if (B_002E6550.phase != CARD_MENU_PHASE_REPORT) {
        PauseMenu_Pop(&B_003D9ED0);
        return;
    }
    if (func_001B0108(&B_003D9ED0) != 0) {
        int slotIndex = item->slotIndex;
        PAUSEPAGE *page = &B_003D9ED0.apage[B_003D9ED0.depth - 1];
        if (page->iitemCur == slotIndex)
            PlayBlotSpriteLabel(page->pblot, slotIndex + LABEL_SLOT_SELECTED);
        else
            PlayBlotSpriteLabel(page->pblot, slotIndex + LABEL_SLOT);
    }
}

extern "C" {
const char *PchzStringFromId(SW *, s32);

char *strcpy(char *, const char *);

/* The prompt's text. */
void FormatDialogText(char *text) {
    strcpy(text, PchzStringFromId(&B_003DD490, B_002E6550.state));
}
}

/* the start of the buttons' texts, copied whole */
struct Text8 { char b[8]; };

struct Text9 { char b[9]; };

extern "C" const char *PchzStringFromId_1AD820(void *, int);

extern "C" char *strcat(char *, const char *);

extern "C" MEMCARDMENU B_002E6550_1AD820;

extern "C" char B_003DD490_1AD820[];

extern "C" const Text8 RO_STR_002A6E98;

extern "C" const Text9 RO_STR_002A6EA0;

extern "C" char RO_STR_002A6EB0[];

extern "C" char RO_002A6EB8[];

/* The prompt's buttons: one to go on, or yes and no. */
extern "C" void FormatDialogButtons(char *text)
{
    int promptKind = MemcardMenu_KindOfState(&B_002E6550_1AD820);
    switch (promptKind) {
    case PROMPT_KIND_MESSAGE:
        *(Text8 *)text = RO_STR_002A6E98;
        strcat(text, PchzStringFromId_1AD820(B_003DD490_1AD820, 0x38));
        break;
    case PROMPT_KIND_QUESTION:
        *(Text9 *)text = RO_STR_002A6EA0;
        strcat(text, PchzStringFromId_1AD820(B_003DD490_1AD820, 0x36));
        strcat(text, RO_STR_002A6EB0);
        strcat(text, PchzStringFromId_1AD820(B_003DD490_1AD820, 0x37));
        strcat(text, RO_002A6EB8);
        break;
    }
}

extern "C" {
int func_001B0078(PAUSEMENU *);

/* The slot page's title. */
void func_001AD928(char *text) {
    strcpy(text, PchzStringFromId(&B_003DD490, func_001B0078(&B_003D9ED0)));
}
}

extern "C" char B_003DD490_1AD980[];

extern "C" char RO_002A6EC8[];

extern "C" int NEpisodeBest();

extern "C" int SidEpisodeName(int);

extern "C" char *PchzStringFromId_1AD980(char *, int);

extern "C" int NPercentCompleteSaveData(char *, SAVEDATA *);

extern "C" int sprintf(char *, const char *, ...);

/* The current game's episode and percentage; nothing on the title screen. */
void FormatCompletion(char *text)
{
    if (CGc_FFindScreen(&B_003DA530) == 0)
        sprintf(text, RO_002A6EC8, PchzStringFromId_1AD980(B_003DD490_1AD980, SidEpisodeName(NEpisodeBest())),
                NPercentCompleteSaveData(B_003DD490_1AD980 + 0x3A18, &B_003D4A60));
}

extern "C" char RO_STR_002A6ED8[];

extern "C" int func_001B0078(PAUSEMENU *);

extern "C" char *strcpy(char *, const char *);

const char *PchzStringFromId(SW *, int);

/* the save variable "dt" of one slot: zero for an empty one */
static inline float SaveValue_1ADA20(int index)
{
    SLOT *slot = &B_002E65E0.aslot[index];
    return RefGetGameSaveValue(B_003DD490.psavepathDt, slot).m_tag.m_g;
}

/* The prompt for the slot the menu's top page points at: one text per page kind, chosen by whether the slot holds a game */
void func_001ADA20(char *text)
{
    if (func_001B0108(&B_003D9ED0) == 0)
        return;
    PAUSEPAGE *page = &B_003D9ED0.apage[B_003D9ED0.depth - 1];
    float playTime = SaveValue_1ADA20(page->iitemCur);
    switch (func_001B0078(&B_003D9ED0)) {
    case SLOT_PAGE_NEW_GAME:
        if (playTime != 0.0f)
            strcpy(text, PchzStringFromId(&B_003DD490, 0x25));
        else
            strcpy(text, PchzStringFromId(&B_003DD490, 0x26));
        break;
    case SLOT_PAGE_LOAD:
        if (playTime != 0.0f)
            strcpy(text, PchzStringFromId(&B_003DD490, 0x27));
        else
            strcpy(text, PchzStringFromId(&B_003DD490, 0x26));
        break;
    case SLOT_PAGE_SAVE:
        strcpy(text, PchzStringFromId(&B_003DD490, 0x29));
        if (playTime != 0.0f) {
            strcat(text, RO_STR_002A6ED8);
            strcat(text, PchzStringFromId(&B_003DD490, 0x25));
        }
        break;
    }
}

struct SW;

extern SW B_003DD490_1ADBB8;

extern char B_003D9ED0_1ADBB8;

extern char RO_002A6EB8_1ADBB8;

int func_001B0078_1ADBB8(char *);

char *PchzStringFromId_1ADBB8(SW *, int);

extern "C" char *strcpy_1ADBB8(char *, const char *);

/* Text 0x40 and an end string, on a slot page only. */
void func_001ADBB8(char *text)
{
    int pageKind = func_001B0078_1ADBB8(&B_003D9ED0_1ADBB8);
    if (pageKind != SLOT_PAGE_SAVE) {
        if (pageKind < SLOT_PAGE_SAVE) return;
        if (pageKind > SLOT_PAGE_LOAD) return;
        if (pageKind < SLOT_PAGE_NEW_GAME) return;
    }
    strcpy_1ADBB8(text, PchzStringFromId_1ADBB8(&B_003DD490_1ADBB8, 0x40));
    strcat(text, &RO_002A6EB8_1ADBB8);
}

SAVEPATH *PsavepathNewStack(const char *first, ...);

/* the stack allocator's mark: its constructor (0x1AE478) and its destructor (0x1AE4A0) are out of line */
class CStackFrame {
public:
    CStackFrame();
    ~CStackFrame();
};

/* a number save variable of a slot */
static inline float GSaveValue(SAVEPATH *path, SLOT *slot)
{
    return RefGetGameSaveValue(path, slot).m_tag.m_g;
}

/* a whole-number save variable of a slot */
static inline int NSaveValue(SAVEPATH *path, SLOT *slot)
{
    return RefGetGameSaveValue(path, slot).m_tag.m_n;
}

/* The label of a save slot: the episode it reached and its percentage, or for an empty slot the text of the menu page */
extern "C" void func_001ADC40(char *text, int slotIndex)
{
    SLOT *slot = &B_002E65E0.aslot[slotIndex];
    float playTime = GSaveValue(B_003DD490.psavepathDt, slot);
    if (playTime != 0.0f) {
        CStackFrame frame;
        SAVEPATH *path = PsavepathNewStack("episodeBest", 0);
        int episode;
        if (path)
            episode = NSaveValue(path, slot);
        else
            episode = NSaveValue(B_003DD490.psavepathEpisodeCurrent, slot);
        sprintf(text, RO_002A6EC8, PchzStringFromId(&B_003DD490, SidEpisodeName(episode)),
                NPercentCompleteSaveData((char *)&B_003DD490.savevars, &slot->data));
    } else {
        switch (func_001B0078(&B_003D9ED0)) {
        case SLOT_PAGE_NEW_GAME:
        case SLOT_PAGE_LOAD:
            strcpy(text, PchzStringFromId(&B_003DD490, 0x44));
            break;
        case SLOT_PAGE_SAVE:
            strcpy(text, PchzStringFromId(&B_003DD490, 0x45));
            break;
        }
    }
}

#ifdef __mips__
extern "C" s32 Menu_Construct();

extern "C" void Menu_ResetState(MENUVIEW *);

extern "C" char D_002D36D0[];

extern "C" MENUVIEW *BusyMenu_Construct(MENUVIEW *menu) {
    Menu_Construct();
    menu->oid = 0x5D4;
    menu->vtable = D_002D36D0;
    Menu_ResetState(menu);
    return menu;
}
#else
#include <new> /* host: placement new */
#include "menuhost.h"
/* On a host the busy menu is a real class (menuhost.h): the compiler emits its vtable, and each slot calls the function retail's table (D_002D36D0,
   src/data/memcard-memory.cpp) holds at that index. */
extern "C" {
void Menu_PostLoad(MENU *);
void BusyMenu_SetDir(MENU *, s32);
void Menu_Reset(MENU *);
void Menu_ResetState(MENU *);
MENU *Menu_Construct(MENU *);
}
void BusyMenu_Update(MENU *);

struct BUSYMENU : MENU {
    HOST_MENU_SHARED_SLOTS
    virtual void Slot7() { BusyMenu_Update(this); }
    virtual void Slot12() { Menu_PostLoad(this); }
    virtual void Slot13() { Menu_Reset(this); }
    virtual void Slot14(s32 selector) { BusyMenu_SetDir(this, selector); }
};

extern "C" MENU *BusyMenu_Construct(MENU *menu) {
    BUSYMENU *busyMenu = new (menu) BUSYMENU;
    Menu_Construct(busyMenu);
    busyMenu->oid = 0x5D4;
    Menu_ResetState(busyMenu);
    return busyMenu;
}
#endif

void BusyMenu_Show(MENU *menu)
{
    if (menu->pblot)
        menu->pblot->Select(-1);
}

void BusyMenu_Hide(MENU *menu)
{
    if (menu->pblot)
        menu->pblot->Hide();
}

extern "C" int BusyMenu_FShowing(MENU *menu) {
    BLOT *blot = menu->pblot;
    if (blot == 0) return 0;
    int result = 1;
    if (blot->blots < 2) {
        result = 1;
        if (blot->field_0x64 < 2) return 0;
    }
    return result;
}

extern "C" MEMCARD B_002F633C_1ADEE8;

extern "C" void Menu_Update(MENU *);

extern "C" void BusyMenu_Hide_1ADEE8(MENU *);

int FMemcardThreadValid(MEMCARD *);

/* Hides the menu once the card's thread is done, but not before it has shown for a second. */
void BusyMenu_Update(MENU *menu)
{
    Menu_Update(menu);
    BLOT *blot = menu->pblot;
    if (blot != 0 && blot->blots == BLOTS_SHOWN && blot->field_0x64 == BLOTS_SHOWN && 1.0f < g_2dded0.tReal - blot->time
        && FMemcardThreadValid(&B_002F633C_1ADEE8) == 0)
        BusyMenu_Hide_1ADEE8(menu);
}

extern "C" {

void BusyMenu_SetDir(MENU *menu, s32 dir) {
    if (dir != menu->direction) {
        menu->direction = dir;
        menu->tDirection = (f32) g_2dded0.tReal;
    }
}
}

extern "C" {
void BASIC_Destruct(s32 *, s32);

s32 BusyMenu_Construct_1ADF98(s32 *);

s32 CreateSlotheapSwAlign(s32 *, s32, s32, s32);

s32 MemcardMenu_Construct(s32 *);

extern s32 B_002DD2E0;

extern s32 B_002DD2E4;

extern s32 B_002DD2E8;

extern s32 B_002DD2EC;

extern s32 B_002DD2F0;

extern s32 B_002DD2F4;

extern s32 B_002E6550_1ADF98;

extern s32 B_002E65A0;

extern s32 B_004520A8;

extern s32 B_004520D0;

extern s32 B_004520F8;

extern s32 B_00452120;

extern s32 B_00452148;

extern s32 B_00452170;

/* The static initializer: counts this file in as a user of each script node heap; the first user creates the heap. */
void StaticInitMenus_1adf98(s32 initialize, s32 priority) {
    if (priority == STATIC_INIT_PRIORITY) {
        if (initialize != 0) {
            MemcardMenu_Construct(&B_002E6550_1ADF98);
            BusyMenu_Construct_1ADF98(&B_002E65A0);
            if (++B_002DD2E0 == 1) {
                CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
            }
            if (++B_002DD2E4 == 1) {
                CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
            }
            if (++B_002DD2E8 == 1) {
                CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
            }
            if (++B_002DD2EC == 1) {
                CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
            }
            if (++B_002DD2F0 == 1) {
                CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
            }
            if (++B_002DD2F4 == 1) {
                CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
            }
        } else {
            BASIC_Destruct(&B_002E65A0, 2);
            BASIC_Destruct(&B_002E6550_1ADF98, 2);
        }
    }
}
}

extern "C" {
s32 StaticInitMenus_1adf98_1AE110(s32, s32);

void func_001AE110(void) {
    StaticInitMenus_1adf98_1AE110(1, STATIC_INIT_PRIORITY);
}
}

extern "C" {
s32 StaticInitMenus_1adf98_1AE130(s32, s32);

void func_001AE130(void) {
    StaticInitMenus_1adf98_1AE130(0, STATIC_INIT_PRIORITY);
}
}
