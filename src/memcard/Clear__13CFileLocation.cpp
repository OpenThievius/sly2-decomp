// SPDX-License-Identifier: GPL-3.0-or-later
#include "cfilelocation.h"

extern "C" void *memset(void *, int, unsigned int);

void CFileLocation::Clear()
{
    memset(this, 0, 8); /* hash and slot */
    path[0] = 0;
    kind = -1;
}
