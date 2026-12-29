// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2A5140-0X2A5150, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "pmf.h"

extern "C" void ReparentEffectSpawnerToSource();

// data-ok: typed from StartEffectSpawner (a pointer to member function, non-virtual, ReparentEffectSpawnerToSource), retail's bytes at 0X2A5140
extern const PMF g_pmfReparentEffectSpawner = {0, -1, {ReparentEffectSpawnerToSource}};

// data-ok: typed from StartEffectSpawner, retail's bytes at 0X2A5148
extern const float D_002A5148 = 3.4028235e+38f;

// data-ok: typed from PauseEmitterIndefinite__, retail's bytes at 0X2A514C
extern const float D_002A514C = 3.4028235e+38f;
