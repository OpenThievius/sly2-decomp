// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
extern "C" GLOBENTRY *func_001F5FF8(SO *so, int key)
{
    for (int index = 0; index < so->globset.cglob; index++) {
        if (so->globset.aglobi[index].oid == key)
            return &so->globset.aglobi[index];
    }
    return 0;
}
