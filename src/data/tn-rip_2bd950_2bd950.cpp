// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BD950-0X2BDA64 (piece data/tn-rip_2bd950), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2BD950
unsigned int g_lmCplookPan[2] = {0xc1200000, 0x41200000};

// data-ok: retail's bytes at 0X2BD958
unsigned int g_lmCplookTilt[2] = {0xbf800000, 0x3f800000};

// data-ok: retail's bytes at 0X2BD960
unsigned int g_lmCplookTiltClamp[2] = {0xbfc00000, 0x3fc00000};

// data-ok: retail's bytes at 0X2BD968
unsigned int D_002BD968[2] = {0xbf800000, 0x3f800000};

// data-ok: retail's bytes at 0X2BD970
unsigned int D_002BD970[4] = {0xbf800000, 0x3f800000, 0, 0};

// data-ok: retail's bytes at 0X2BD980
float D_002BD980[4] = {2.0f, 0.0f, -1.0f, 0.0f};

// data-ok: retail's bytes at 0X2BD990
float D_002BD990 = 0.9f;

// data-ok: retail's bytes at 0X2BD994
float D_002BD994 = 0.8f;

// data-ok: retail's bytes at 0X2BD998
float g_dradCplookPanRate = 1e+01f;

// data-ok: retail's bytes at 0X2BD99C
float g_dradCplookTiltRate = 1e+01f;

// data-ok: retail's bytes at 0X2BD9A0
unsigned int g_smpCplookPan[4] = {0x3f800000, 0, 0x3e4ccccd, 0};

// data-ok: retail's bytes at 0X2BD9B0
float D_002BD9B0[2] = {0.0f, 1.3f};

// data-ok: retail's bytes at 0X2BD9B8
unsigned int D_002BD9B8[4] = {0x3f800000, 0x3ecccccd, 0x3fc00000, 0};

// data-ok: retail's bytes at 0X2BD9C8
unsigned int D_002BD9C8[4] = {0x43960000, 0x42c80000, 0x3f000000, 0};

// data-ok: retail's bytes at 0X2BD9D8
unsigned int D_002BD9D8[4] = {0x3f800000, 0x3f000000, 0x3f000000, 0};

// data-ok: retail's bytes at 0X2BD9E8
unsigned int D_002BD9E8[4] = {0x3f800000, 0x3ecccccd, 0x3fc00000, 0};

// data-ok: retail's bytes at 0X2BD9F8
unsigned int g_rampCpzApproach[6] = {0x42c80000, 0x42200000, 0x3fc00000, 0, 0, 0};

// data-ok: retail's bytes at 0X2BDA10
float D_002BDA10[4] = {0.0f, 1.1f, -0.3f, 0.0f};

// data-ok: retail's bytes at 0X2BDA20
float D_002BDA20[4] = {0.0f, 0.5f, 0.0f, 0.0f};

// data-ok: retail's bytes at 0X2BDA30
float D_002BDA30[4] = {0.0f, 0.5f, -0.1f, 0.0f};

// data-ok: retail's bytes at 0X2BDA40
float D_002BDA40[2] = {0.0f, 0.4f};

// data-ok: retail's bytes at 0X2BDA48
float D_002BDA48[2] = {-0.01f, 0.01f};

// data-ok: retail's bytes at 0X2BDA50
float D_002BDA50[2] = {-0.04f, 0.04f};

// data-ok: retail's bytes at 0X2BDA58
float D_002BDA58[2] = {1.5f, 2.0f};

// data-ok: retail's bytes at 0X2BDA60
unsigned int D_002BDA60 = 0x40a00000;
