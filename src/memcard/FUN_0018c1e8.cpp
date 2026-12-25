// SPDX-License-Identifier: GPL-3.0-or-later
#include "cfilelocation.h"
extern "C" int CFileLocation_Cb(CFileLocation *);

/* The size of the file a movie record names, 0 when it names none. */
extern "C" int FUN_0018c1e8(MOVIE *movie) {
    CFileLocation location;
    location.kind = 2;
    location.Clear();
    if (location.Set(movie) != 0) return CFileLocation_Cb(&location);
    return 0;
}
