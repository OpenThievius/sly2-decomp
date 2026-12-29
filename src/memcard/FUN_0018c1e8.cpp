// SPDX-License-Identifier: GPL-3.0-or-later
#ifdef VERSION_EU
#include "types.h"
/* PAL keeps the icon in the executable (.rodata), not in a file of the disc */
extern "C" const u8 g_memoryCardIcon[];
extern "C" const u8 g_memoryCardIconEnd[];

/* The size of the save icon. */
extern "C" int GetMemoryCardIconSize()
{
    return g_memoryCardIconEnd - g_memoryCardIcon;
}
#else
#include "cfilelocation.h"
extern "C" int CFileLocation_Cb(CFileLocation *);

/* The size of the file a movie record names, 0 when it names none. */
extern "C" int FUN_0018c1e8(const MOVIE *movie) {
    CFileLocation location;
    location.kind = 2;
    location.Clear();
    if (location.Set(movie) != 0) return CFileLocation_Cb(&location);
    return 0;
}
#endif
