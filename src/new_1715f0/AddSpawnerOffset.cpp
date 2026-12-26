// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "guardspawner.h"

void AddSpawnerOffset(GUARDSPAWNER *spawner, QW offset)
{
    int index = spawner->offsetCount;
    if (index < 0x10) {
        QW *slot = (QW *)(index * sizeof(QW) + (uptr)spawner->offsets);
        spawner->offsetCount = index + 1;
        *slot = offset;
    }
}
