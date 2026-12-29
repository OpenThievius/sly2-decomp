// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "guardspawner.h"

extern "C" void AddSpawnerOffset(GUARDSPAWNER *spawner, QW offset)
{
    int ioffset = spawner->offsetCount;
    if (ioffset < 16) {
        QW *pposOffset = (QW *)(ioffset * sizeof(QW) + (uptr)spawner->offsets);
        spawner->offsetCount = ioffset + 1;
        *pposOffset = offset;
    }
}
