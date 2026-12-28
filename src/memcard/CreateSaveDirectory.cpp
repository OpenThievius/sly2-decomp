// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

extern "C" int CreateMemoryCardDirectory(SAVE *, const char *);
extern "C" int CreateMemoryCardFile(SAVE *, const char *, const char *, int);
extern "C" int WriteMemoryCardSaveHeader(SAVE *, const char *, const char *);
extern "C" int WriteMemoryCardIcon(SAVE *, const char *);

#ifdef VERSION_EU
extern "C" int CreateMissingSaveSlot(SAVE *, SAVESLOT *);

/* Makes the save directory and what every save has in it: the file with the game's title, icon.sys, the icon and the slots' files that are
   missing. */
extern "C" int CreateSaveDirectory(SAVE *save)
{
    const char *directory = "/" SAVE_DIRECTORY_NAME;
    int error = CreateMemoryCardDirectory(save, directory);
    if (error != 0)
        return error;
    const char *title = "Sly 2";
    error = CreateMemoryCardFile(save, "/" SAVE_DIRECTORY_NAME "/" SAVE_DIRECTORY_NAME, title, sizeof("Sly 2") - 1);
    if (error != 0)
        return error;
    error = WriteMemoryCardSaveHeader(save, directory, title);
    if (error != 0)
        return error;
    error = WriteMemoryCardIcon(save, directory);
    if (error != 0)
        return error;
    for (int index = 0; index < SAVE_SLOT_COUNT; index++) {
        error = CreateMissingSaveSlot(save, &save->aslot[index]);
        if (error != 0)
            return error;
    }
    return 0;
}
#else
/* Makes the save directory and what every save has in it: the file with the game's title, icon.sys and the icon. */
extern "C" int CreateSaveDirectory(SAVE *save)
{
    const char *directory = "/" SAVE_DIRECTORY_NAME;
    int error = CreateMemoryCardDirectory(save, directory);
    if (error == 0) {
        const char *title = "Sly 2";
        error = CreateMemoryCardFile(save, "/" SAVE_DIRECTORY_NAME "/" SAVE_DIRECTORY_NAME, title, sizeof("Sly 2") - 1);
        if (error == 0) {
            error = WriteMemoryCardSaveHeader(save, directory, title);
            if (error == 0)
                error = WriteMemoryCardIcon(save, directory);
        }
    }
    return error;
}
#endif
