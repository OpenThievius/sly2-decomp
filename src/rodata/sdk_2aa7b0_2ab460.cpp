// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2AB460-0X2AB4CB, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: a message no code reads, retail's bytes at 0X2AB460
extern const char D_002AB460[] = "Libcdvd bind err CdSearchFile\n";

// data-ok: a message no code reads, retail's bytes at 0X2AB480
extern const char D_002AB480[] = "ee call cmd search %s\n";

// data-ok: a message no code reads, retail's bytes at 0X2AB498
extern const char D_002AB498[] = "search name %s\n";

// data-ok: a message no code reads, retail's bytes at 0X2AB4A8
extern const char D_002AB4A8[] = "search size %d\n";

// data-ok: a message no code reads, retail's bytes at 0X2AB4B8
extern const char D_002AB4B8[] = "search loc lbn %d\n";
