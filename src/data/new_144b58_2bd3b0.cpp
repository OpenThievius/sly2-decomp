// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BD3B0-0X2BD450 (piece data/new_144b58), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BD3B0
unsigned int g_aposWipeCorner[16] = {0xbf000000, 0x3f000000, 0, 0x3f800000, 0xbf000000, 0xbf000000, 0, 0x3f800000, 0x3f000000, 0x3f000000, 0, 0x3f800000, 0x3f000000, 0xbf000000, 0, 0x3f800000};

// data-ok: retail's bytes at 0X2BD3F0
float g_auvWipeCorner[8] = {0.0f, 0.0f, 0.0f, 0.21875f, 0.25f, 0.0f, 0.25f, 0.21875f};

// data-ok: retail's bytes at 0X2BD410
unsigned int g_matWipeClip[16] = {0x3f800000, 0, 0, 0, 0, 0xbf800000, 0, 0, 0, 0, 0x3f800000, 0xbf000000, 0, 0, 0, 0x3f800000};
