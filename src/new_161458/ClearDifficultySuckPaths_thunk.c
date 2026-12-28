/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

struct DIFFICULTY;

void func_00154A80(struct DIFFICULTY *pdifficulty);
extern struct DIFFICULTY g_difficulty;

void ClearDifficultySuckPaths_thunk(void *pdifficulty) {
    func_00154A80(&g_difficulty);
}
