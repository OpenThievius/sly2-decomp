// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BDDF0-0X2BDEB0 (piece data/new_258658), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BDDF0
unsigned int g_blipmkPayloadDefault[4] = {0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BDE00
float g_2bde00[4] = {1.0f, 0.0f, 0.0f, 0.0f};

// data-ok: retail's bytes at 0X2BDE10
unsigned int g_blipParamsDefault[16] = {0, 0, 0, 0, 0xffffffff, 0xffffffff, 0, 0, 0x41c80000, 0, 0, 0, 0, 0, 0, 0};

// data-ok: retail's bytes at 0X2BDE50
unsigned int g_ript2PayloadDefault[2] = {0xffffffff, 0x41200000};

// data-ok: retail's bytes at 0X2BDE58
unsigned int g_2bde58[2] = {0, 0};

// data-ok: retail's bytes at 0X2BDE60
unsigned int g_ript8PayloadDefault[2] = {0x41c80000, 0x3f4ccccd};

// data-ok: retail's bytes at 0X2BDE68
unsigned int g_2bde68[2] = {0x3f4ccccd, 0};

// data-ok: retail's bytes at 0X2BDE70
unsigned int g_ripParamsDefault[16] = {0xffffffff, 0, 0xffffffff, 0xffffffff, 0xffffffff, 0x41c80000, 0x3f800000, 0x3f800000, 0x3f800000, 0, 0, 0, 0, 0, 0, 0};
