// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

struct MOVIE;
struct MEMCARDMENU;

extern "C" {
int sceMcGetEntSpace(int, int, const char *);
int FinishMemoryCardCall(void *, int, int, int *);
#ifdef VERSION_EU
int GetMemoryCardIconSize();
#define SAVE_ICON_SIZE GetMemoryCardIconSize()
#else
int FUN_0018c1e8(const MOVIE *);
#define SAVE_ICON_SIZE FUN_0018c1e8(&RO_002A38E8)
#endif
int CreateSaveDirectory(SAVE *);
int InitAndWriteSaveSlot(SAVE *, SLOT *);
void BuildSlotFilePath(SAVE *, SLOT *, char *);
s32 DeleteMemcardFile(SAVE *, const char *);
void SetMemoryCardDisplayMode(MEMCARDMENU *, int);
extern MEMCARDMENU B_002E6550;
extern const MOVIE RO_002A38E8;    /* where the icon is on the disc */
extern const char RO_002A6BB0[];   /* the save directory */
extern const char RO_002A6BC8[];   /* the title file in it */
}

/* the card library's calls, by the number MapMemoryCardErrorCode reads a result with */
enum {
    MEMORY_CARD_CALL_FREE_ENTRIES = 18
};

/* SAVE's state and cardState: what the last look at the card found */
enum {
    MEMORY_CARD_STATE_SLOTS_READ = 5
};

/* the card menu's phase (SetMemoryCardDisplayMode) */
enum {
    CARD_MENU_PHASE_FAILED = 3
};

/* the game's card result codes (MapMemoryCardErrorCode) */
enum {
    MEMORY_CARD_OK = 0,
    MEMORY_CARD_NO_SPACE = 1
};

#define CARD_BLOCK_SIZE 0x400
/* The blocks a save needs besides its icon and the directory's own entry: the directory's files, and 0x16 for each slot. */
#define SAVE_FILE_BLOCKS 5
#define SAVE_SLOTS_BLOCKS (3 * 0x16)

/* The job that makes the whole save on a formatted card, when there is room for it. A failure takes back every file it made and
   puts the card menu in its failed phase. */
extern "C" int CreateMemoryCardSaveFiles(SAVE *save)
{
    int freeEntries;
    char path[0x50];
    int blocksNeeded = 1;
    int error = FinishMemoryCardCall(&save->mc, sceMcGetEntSpace(save->port, save->slot, "/"), MEMORY_CARD_CALL_FREE_ENTRIES, &freeEntries);
    if (error == MEMORY_CARD_OK) {
        if (freeEntries == 0)
            blocksNeeded = 2;
        blocksNeeded += SAVE_FILE_BLOCKS;
        blocksNeeded += (SAVE_ICON_SIZE + CARD_BLOCK_SIZE - 1) / CARD_BLOCK_SIZE;
        blocksNeeded += SAVE_SLOTS_BLOCKS;
        if (save->cFree < blocksNeeded) {
            error = MEMORY_CARD_NO_SPACE;
        } else {
            error = CreateSaveDirectory(save);
            if (error == MEMORY_CARD_OK) {
                int index = 0;
                do {
                    error = InitAndWriteSaveSlot(save, &save->aslot[index]);
                    if (error != MEMORY_CARD_OK)
                        break;
                    index++;
                } while (index < 3);
                if (error == MEMORY_CARD_OK) {
                    if (save->cardState < MEMORY_CARD_STATE_SLOTS_READ)
                        save->cardState = MEMORY_CARD_STATE_SLOTS_READ;
                    goto done;
                }
            }
            SLOT *slot = save->aslot;
            int slotsLeft = 2;
            do {
                BuildSlotFilePath(save, slot, path);
                slot++;
                DeleteMemcardFile(save, path);
                slotsLeft--;
            } while (slotsLeft >= 0);
            DeleteMemcardFile(save, "/" SAVE_DIRECTORY_NAME "/icon.sys");
            DeleteMemcardFile(save, "/" SAVE_DIRECTORY_NAME "/memcard_icon.ico");
            DeleteMemcardFile(save, RO_002A6BC8);
            DeleteMemcardFile(save, RO_002A6BB0);
        }
    }
    if (error != MEMORY_CARD_OK)
        SetMemoryCardDisplayMode(&B_002E6550, CARD_MENU_PHASE_FAILED);
done:
    return error;
}
