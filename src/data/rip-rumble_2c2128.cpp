// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C2128-0X2C2260 (piece data/rip-rumble), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2C2128
unsigned int g_2c2128[2] = {0x3f400000, 0};

// data-ok: retail's bytes at 0X2C2130
float g_2c2130 = 0.0f;

// data-ok: retail's bytes at 0X2C2134
unsigned int g_2c2134 = 0;

// data-ok: retail's bytes at 0X2C2138
unsigned int g_2c2138[2] = {0x3f800000, 0};

// data-ok: retail's bytes at 0X2C2140
float g_2c2140 = 1.125e+04f;

// data-ok: retail's bytes at 0X2C2144
float g_2c2144 = 0.5f;

// data-ok: retail's bytes at 0X2C2148
float g_2c2148[2] = {0.25f, 0.0f};

// data-ok: retail's bytes at 0X2C2150
unsigned int D_002C2150[20] = {0xbf800000, 0, 0, 0, 0xbf34fdf4, 0, 0xbf34fdf4, 0, 0, 0, 0xbf800000, 0, 0x3f34fdf4, 0, 0xbf34fdf4, 0, 0x3f800000, 0, 0, 0};

// data-ok: retail's bytes at 0X2C21A0
unsigned int D_002C21A0[4] = {0x44bb8000, 0x43fa0000, 0x3dcccccd, 0};

// data-ok: retail's bytes at 0X2C21B0
unsigned int g_smpWheelSpinUp[4] = {0x41a00000, 0x40a00000, 0x3e4ccccd, 0};

// data-ok: retail's bytes at 0X2C21C0
unsigned int g_smpWheelSpinDown[3] = {0x40a00000, 0, 0x3e4ccccd};

// data-ok: retail's bytes at 0X2C21CC
float g_rWheelSpinRatio = 0.25f;

// data-ok: retail's bytes at 0X2C21D0
float g_lmVehicleHitSpeedXy[2] = {5e+01f, 1e+02f};

// data-ok: retail's bytes at 0X2C21D8
float g_lmVehicleHitSpeedZ[2] = {3e+02f, 4e+02f};

// data-ok: retail's bytes at 0X2C21E0
float D_002C21E0[2] = {2.0f, 5.0f};

// data-ok: retail's bytes at 0X2C21E8
float D_002C21E8[2] = {5e+01f, 1e+02f};

// data-ok: retail's bytes at 0X2C21F0
float D_002C21F0[2] = {5e+01f, 75.0f};

// data-ok: retail's bytes at 0X2C21F8
float D_002C21F8[2] = {2.5f, 3.0f};

// data-ok: retail's bytes at 0X2C2200
float D_002C2200[2] = {-0.5f, 0.5f};

// data-ok: retail's bytes at 0X2C2208
unsigned int g_aoidVehicleSmaGoal[4] = {115, 116, 117, 118};

// data-ok: retail's bytes at 0X2C2218
unsigned int D_002C2218[2] = {0xbfc8f5c3, 0x3fc8f5c3};

// data-ok: retail's bytes at 0X2C2220
unsigned int D_002C2220[4] = {0x437a0000, 0x451c4000, 0, 0};

// data-ok: retail's bytes at 0X2C2230
unsigned int D_002C2230[4] = {0x3f000000, 0x3a83126f, 0, 0};

// data-ok: retail's bytes at 0X2C2240
unsigned int D_002C2240[2] = {0x3f000000, 0x3fc00000};

// data-ok: retail's bytes at 0X2C2248
unsigned int g_aoidVehicleGunSmaGoal[6] = {119, 120, 121, 0, 0, 0};
