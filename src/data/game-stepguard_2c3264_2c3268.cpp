// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2C3268-0X2C3288 (piece data/game-stepguard_2c3264), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" const char RO_002A7988[];
extern "C" const char RO_002A7990[];
extern "C" const char RO_002A7998[];

// data-ok: typed from GetGadgetMenuText (the slot labels: strings of 8 bytes in .rodata)
const char *g_apchzGadgetSlotLabel[3] = {RO_002A7988, RO_002A7990, RO_002A7998};

// data-ok: retail's bytes at 0X2C3274
unsigned int g_2c3274 = 0x443b8000;

// data-ok: retail's bytes at 0X2C3278
float g_2c3278 = 4e+01f;

// data-ok: retail's bytes at 0X2C327C
float g_2c327c = 2e+02f;

// data-ok: retail's bytes at 0X2C3280
float g_2c3280[2] = {1.0f, 0.0f};
