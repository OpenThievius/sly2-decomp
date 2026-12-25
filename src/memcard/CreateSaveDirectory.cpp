// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

extern "C" int CreateMemoryCardDirectory(SAVE *, const char *);
extern "C" int CreateMemoryCardFile(SAVE *, const char *, const char *, int);
extern "C" int WriteMemoryCardSaveHeader(SAVE *, const char *, const char *);
extern "C" int WriteMemoryCardIcon(SAVE *, const char *);

/* Makes the save directory and what every save has in it: the file with the game's title, icon.sys and the icon. */
extern "C" int CreateSaveDirectory(SAVE *save)
{
    const char *directory = "/BASCUS-97316YAOTWTD!";
    int error = CreateMemoryCardDirectory(save, directory);
    if (error == 0) {
        const char *title = "Sly 2";
        error = CreateMemoryCardFile(save, "/BASCUS-97316YAOTWTD!/BASCUS-97316YAOTWTD!", title, 5);
        if (error == 0) {
            error = WriteMemoryCardSaveHeader(save, directory, title);
            if (error == 0)
                error = WriteMemoryCardIcon(save, directory);
        }
    }
    return error;
}
