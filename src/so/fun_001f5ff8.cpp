// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
extern "C" GLOBENTRY *func_001F5FF8(SO *pso, int oid)
{
    for (int iglob = 0; iglob < pso->globset.cglob; iglob++) {
        if (pso->globset.aglobi[iglob].oid == oid)
            return &pso->globset.aglobi[iglob];
    }
    return 0;
}
