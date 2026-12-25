// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2AB630-0X2AB67B, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: a message no code reads, retail's bytes at 0X2AB630
extern const char D_002AB630[] = "sceCdChgSys: Illegal_function_call\n";

// data-ok: a message no code reads, retail's bytes at 0X2AB658
extern const char D_002AB658[] = "libpad: tPadDma Structure Invalid\n";
