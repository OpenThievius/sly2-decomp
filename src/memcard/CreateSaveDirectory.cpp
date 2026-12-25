// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "memcard.h"

extern "C" int MakeMemcardDirectory(SAVE *, const char *);
extern "C" int WriteMemcardFile(SAVE *, const char *, const char *, int);
extern "C" int WriteIconSys(SAVE *, const char *, const char *);
extern "C" int load_sly_icon_from_disc(SAVE *, const char *);

/* Makes the save directory and what every save has in it: the file with the game's title, icon.sys and the icon. */
extern "C" int CreateSaveDirectory(SAVE *save)
{
    const char *directory = "/BASCUS-97316YAOTWTD!";
    int error = MakeMemcardDirectory(save, directory);
    if (error == 0) {
        const char *title = "Sly 2";
        error = WriteMemcardFile(save, "/BASCUS-97316YAOTWTD!/BASCUS-97316YAOTWTD!", title, 5);
        if (error == 0) {
            error = WriteIconSys(save, directory, title);
            if (error == 0)
                error = load_sly_icon_from_disc(save, directory);
        }
    }
    return error;
}
