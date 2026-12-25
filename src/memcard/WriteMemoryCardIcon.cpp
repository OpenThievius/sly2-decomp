// SPDX-License-Identifier: GPL-3.0-or-later
struct SAVE;
extern unsigned RO_002A38E8[]; /* where the icon is on the disc: a movie record */
extern char RO_002A6CA0[];     /* "memcard_icon.ico" */
int WriteMemoryCardKeyedFile(SAVE *save, const char *directory, const unsigned *source, const char *file);
int WriteMemoryCardIcon(SAVE *save, const char *directory)
{
    return WriteMemoryCardKeyedFile(save, directory, RO_002A38E8, RO_002A6CA0);
}
