// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2CB588-0X2CB5A8 (piece data/ac_2cb588), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void ExplodeExploExplso__FP5EXPLOP6EXPLSO();
extern "C" void EvaluateAcgbl();

// data-ok: retail's bytes at 0X2CB588
void *g_vtableExplo[8] = {0, 0, 0, (void *)ExplodeExploExplso__FP5EXPLOP6EXPLSO, 0, (void *)EvaluateAcgbl, 0, 0};
