// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2C41C0-0X2C42E0 (piece data/tn_220dd8_2c41c0), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: retail's bytes at 0X2C41C0
unsigned int D_002C41C0[4] = {0, 0x3f000000, 0, 0};

// data-ok: retail's bytes at 0X2C41D0
unsigned int g_lmCameraZoneLookDefault[2] = {0, 0x7f7fffff};

// data-ok: retail's bytes at 0X2C41D8
float g_dtCameraCutSettle = 0.75f;

// data-ok: retail's bytes at 0X2C41DC
float g_dtCameraManualHold = 1e+01f;

// data-ok: retail's bytes at 0X2C41E0
float g_dpanAutoMax = 2.5f;

// data-ok: retail's bytes at 0X2C41E4
float g_rCameraPanStick = 2.5f;

// data-ok: retail's bytes at 0X2C41E8
float g_rCameraTiltStick = 1.0f;

// data-ok: retail's bytes at 0X2C41EC
float g_ddCameraMax = 15.0f;

// data-ok: retail's bytes at 0X2C41F0
float g_clqCameraPanAuto[4] = {1.0f, -2.0f, -2.0f, 0.0f};

// data-ok: retail's bytes at 0X2C4200
float g_lmCameraPanAuto[2] = {1.0f, 2.0f};

// data-ok: retail's bytes at 0X2C4208
float g_smpCameraFacingBase[6] = {0.5f, 0.0f, 0.5f, 0.0f, 0.0f, 0.0f};

// data-ok: retail's bytes at 0X2C4220
float D_002C4220[4] = {0.0f, 1.0f, 0.0f, 0.0f};

// data-ok: retail's bytes at 0X2C4230
unsigned int g_smpCameraSmooth[4] = {0x40800000, 0, 0x3e800000, 0};

// data-ok: retail's bytes at 0X2C4240
unsigned int D_002C4240[4] = {0x40a00000, 0, 0x3e800000, 0x420c0000};

// data-ok: retail's bytes at 0X2C4250
unsigned int D_002C4250[4] = {0x41200000, 0, 0x3dcccccd, 0x42c80000};

// data-ok: retail's bytes at 0X2C4260
float g_smpCameraSpeedBase[3] = {0.75f, 0.0f, 2.0f};

// data-ok: retail's bytes at 0X2C426C
float g_rCameraDampScale = -8.0f;

// data-ok: retail's bytes at 0X2C4270
float g_rCameraSpringScale = 15.0f;

// data-ok: retail's bytes at 0X2C4274
float g_rCameraLookPanSpring = -1e+01f;

// data-ok: retail's bytes at 0X2C4278
float g_rCameraLookPanDamp = -5.0f;

// data-ok: retail's bytes at 0X2C427C
float g_rCameraLookTiltSpring = -1e+01f;

// data-ok: retail's bytes at 0X2C4280
float g_rCameraLookTiltDamp[4] = {-5.0f, 0.0f, 0.0f, 0.0f};

// data-ok: retail's bytes at 0X2C4290
unsigned int g_adposCameraSightProbe[20] = {0, 0, 0, 0, 0, 0xc2480000, 0, 0, 0, 0x42480000, 0, 0, 0, 0, 0x42960000, 0, 0, 0, 0xc2480000, 0};
