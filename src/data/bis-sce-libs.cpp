// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2CA5A0-0X2CA5C0 (piece data/bis-sce-libs), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void CloseBufferedStream();
extern "C" void RefillBufferedMemoryStream();

// data-ok: retail's bytes at 0X2CA5A0
void *g_vtableBufferedMemoryStream[8] = {0, 0, 0, (void *)RefillBufferedMemoryStream, 0, (void *)CloseBufferedStream, 0, 0};
