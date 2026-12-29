// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2C8358-0X2C8914 (piece data/sdk_2c49d4), one global per Splat label as scripts/build/make_data_files.py writes them,
// but for D_002C8374: sceScfGetLanguage reads it as one byte (lbu), so it is a u8 and retail's 3 bytes after it are the padding before
// D_002C8378. An `unsigned char[4]` there, as the generator writes it, would be aligned to 8 and move every later global by 8.

extern "C" void AddRefSharedSlotheaps_thunk();
extern "C" void CreateSharedSlotheaps_114680_thunk();
extern "C" void CreateSharedSlotheaps_1be240_thunk();
extern "C" void CreateSharedSlotheaps_1befb8_thunk();
extern "C" void CreateSharedSlotheaps_1ea410_thunk();
extern "C" void CreateSharedSlotheaps_2289f0_thunk();
extern "C" void CreateSharedSlotheaps_thunk();
extern "C" void GlobalCtorBasic();
extern "C" void GlobalCtorBbmark();
extern "C" void GlobalCtorBentley();
extern "C" void GlobalCtorBlend();
extern "C" void GlobalCtorFrameCopy();
extern "C" void GlobalCtorGuardLook();
extern "C" void GlobalCtorGuardPools_171f38();
extern "C" void GlobalCtorGuardPools_173138();
extern "C" void GlobalCtorGuardPools_174878();
extern "C" void GlobalCtorJtPools();
extern "C" void GlobalCtorMark();
extern "C" void GlobalCtorMpeg();
extern "C" void GlobalCtorMurray();
extern "C" void GlobalCtorSensor();
extern "C" void GlobalCtorSensorSight();
extern "C" void GlobalCtorSharedSlotheaps();
extern "C" void GlobalCtorSlotheaps_144618();
extern "C" void GlobalCtorSlotheaps_144b08();
extern "C" void GlobalCtorSlotheaps_14d3b8();
extern "C" void GlobalCtorSlotheaps_1a02e0();
extern "C" void GlobalCtorSlotheaps_1a0af8();
extern "C" void GlobalCtorSlotheaps_1a74f8();
extern "C" void GlobalCtorSlotheaps_1a7bf8();
extern "C" void GlobalCtorSlotheaps_1ae7b0();
extern "C" void GlobalCtorSlotheaps_1ae908();
extern "C" void GlobalCtorSlotheaps_1b2800();
extern "C" void GlobalCtorSlotheaps_1d93b8();
extern "C" void GlobalCtorSlotheaps_1e5d60();
extern "C" void GlobalCtorSlotheaps_1ed788();
extern "C" void GlobalCtorStgSwitch();
extern "C" void GlobalCtorSw();
extern "C" void GlobalCtor_14b640();
extern "C" void GlobalCtor_14b7d8();
extern "C" void GlobalInitSlotheaps();
extern "C" void GlobalInitSpliceFrameSlotheaps();
extern "C" void GlobalInitSpliceSlotheaps_126168();
extern "C" void GlobalInitSpliceSlotheaps_1262c0();
extern "C" void GlobalInitSpliceSlotheaps_126418();
extern "C" void InitArcTrailStatics_thunk();
extern "C" void InitDynamicTextStatics_thunk();
extern "C" void InitSharedSlotheaps_2_thunk();
extern "C" void InitSharedSlotheaps_3_thunk();
extern "C" void InitSharedSlotheaps_thunk();
extern "C" void InitStaticBitmapA_thunk();
extern "C" void InitStaticBitmapB_thunk();
extern "C" void InitStaticSlotheaps_frm2_thunk();
extern "C" void InitStaticSlotheaps_frm_thunk();
extern "C" void StaticInitCarryFile_thunk();
extern "C" void StaticInitCloneFile_thunk();
extern "C" void StaticInitDestroySndbank_thunk();
extern "C" void StaticInitKeypadFile_thunk();
extern "C" void StaticInitLoadingLogo_thunk();
extern "C" void StaticInitMemory_thunk();
extern "C" void StaticInitMenus_thunk();
extern "C" void StaticInitPipeFile_thunk();
extern "C" void StaticInitSharedSlotheaps_thunk();
extern "C" void StaticInitSlotheapsAlo_thunk();
extern "C" void StaticInitSlotheapsSwarm_thunk();
extern "C" void StaticInitSlotheaps_11ce08_thunk();
extern "C" void StaticInitSlotheaps_128b60_thunk();
extern "C" void StaticInitSlotheaps_12ef98_thunk();
extern "C" void StaticInitSlotheaps_12f0f0_thunk();
extern "C" void StaticInitSlotheaps_1329a8_thunk();
extern "C" void StaticInitSlotheaps_1498f8_thunk();
extern "C" void StaticInitSlotheaps_149eb0_thunk();
extern "C" void StaticInitSlotheaps_170850_thunk();
extern "C" void StaticInitSlotheaps_184750_thunk();
extern "C" void StaticInitSlotheaps_1864b8_thunk();
extern "C" void StaticInitSlotheaps_186ed8_thunk();
extern "C" void StaticInitSlotheaps_190f38_thunk();
extern "C" void StaticInitSlotheaps_1df980_thunk();
extern "C" void StaticInitSlotheaps_20d878_thunk();
extern "C" void StaticInitSlotheaps_thunk_1d5130();
extern "C" void StaticInitSly_thunk();
extern "C" void StaticInitSwSlotheaps_2_thunk();
extern "C" void StaticInitSwSlotheaps_3_thunk();
extern "C" void StaticInitSwSlotheaps_thunk();
extern "C" void StaticInit_Cnvo();
extern "C" void StaticInit_Steppipe();
extern "C" void StaticInitializeRefSlotheaps_thunk();
extern "C" void StaticInitializeSidebagSlotheaps_thunk();
extern "C" void _GLOBAL_I_bis();
extern "C" void _GLOBAL__I_button();
extern "C" void asega__static_initialization_and_destruction_0_thunk();
extern "C" void asegbl__static_initialization_and_destruction_0_thunk();
extern "C" void barrier__static_initialization_and_destruction_0_thunk();
extern "C" void bif__GLOBAL__I_slotheaps();
extern "C" void difficulty__static_initialization_and_destruction_0_thunk();
extern "C" void font__static_initialization_and_destruction_0_thunk();
extern "C" void frame__static_initialization_and_destruction_0_thunk();
extern "C" void StaticInitSlotheaps_116ed8_thunk();
extern "C" void bez__static_initialization_and_destruction_0_thunk();
extern "C" void CreateSharedSlotheaps_118510_thunk();
extern "C" void bsp__static_initialization_and_destruction_0_thunk();
extern "C" void StaticInitSlotheaps_119a68_thunk();
extern "C" void StaticInitSlotheaps_119c48_thunk();
extern "C" void StaticInitSlotheaps_119da0_thunk();
extern "C" void StaticInitSlotheaps_119ef8_thunk();
extern "C" void StaticInitSlotheaps_11a3f8_thunk();
extern "C" void StaticInitSlotheaps_11ae88_thunk();
extern "C" void StaticInitSlotheaps_11b050_thunk();
extern "C" void StaticInitSlotheaps_11b1a8_thunk();
extern "C" void StaticInitSlotheaps_11cb50_thunk();
extern "C" void StaticInitSlotheaps_11e040_thunk();
extern "C" void __static_initialization_and_destruction_0_thunk();
extern "C" void StaticInitSlotheaps_12acc0_thunk();
extern "C" void StaticInitSlotheaps_12aeb0_thunk();
extern "C" void StaticInitSlotheaps_12b258_thunk();
extern "C" void StaticInitSlotheaps_12e9f0_thunk();
extern "C" void aseg__static_initialization_and_destruction_0_thunk();
extern "C" void StaticInitSlotheaps_137780_thunk();
extern "C" void StaticInitSlotheaps_1378d8_thunk();
extern "C" void StaticInitSlotheaps_138db0_thunk();
extern "C" void blip__static_initialization_and_destruction_0_thunk();
extern "C" void bomb__static_initialization_and_destruction_0_thunk();
extern "C" void StaticInitSlotheaps_13d400_thunk();
extern "C" void StaticInitSlotheaps_13e210_thunk();
extern "C" void StaticInitSlotheaps_14bd50_thunk();
extern "C" void StaticInitSlotheaps_14c3f0_thunk();
extern "C" void StaticInitSlotheaps_14c548_thunk();
extern "C" void cm__static_initialization_and_destruction_0_thunk();
extern "C" void tn__static_initialization_and_destruction_0_thunk();
extern "C" void StaticInitSlotheaps_151f70_thunk();
extern "C" void StaticInitSlotheaps_153850_thunk();
extern "C" void StaticInitSlotheaps_1539b0_thunk();
extern "C" void hitfx__static_initialization_and_destruction_0_thunk();
extern "C" void StaticInitSlotheaps_1577a0_thunk();
extern "C" void StaticInitSlotheaps_1578f8_thunk();
extern "C" void StaticInitSlotheaps_158480_thunk();
extern "C" void dzg__static_initialization_and_destruction_0_thunk();
extern "C" void expl__static_initialization_and_destruction_0_thunk();
extern "C" void epsel__static_initialization_and_destruction_0_thunk();
extern "C" void fade__static_initialization_and_destruction_0_thunk();
extern "C" void StaticInitSlotheaps_161238_thunk();
extern "C" void StaticInitSlotheaps_166118_thunk();
extern "C" void StaticInitSlotheaps_1667c8_thunk();
extern "C" void glob__static_initialization_and_destruction_0_thunk();
extern "C" void StaticCtor_00185110();
extern "C" void StaticCtor_00188468();
extern "C" void StaticCtor_0018f8e8();
extern "C" void StaticCtor_0019f088();
extern "C" void StaticCtor_0019f3c8();
extern "C" void StaticCtor_001a2bb0();
extern "C" void StaticCtor_001a3000();
extern "C" void StaticCtor_001a3240();
extern "C" void StaticCtor_001a4de8();
extern "C" void StaticCtor_001a5250();
extern "C" void StaticCtor_001ae110();
extern "C" void StaticCtor_001b0b58();
extern "C" void StaticCtor_001b1d98();
extern "C" void StaticCtor_001bc030();
extern "C" void StaticCtor_001c2900();
extern "C" void StaticCtor_001c2a58();
extern "C" void StaticCtor_001c2d00();
extern "C" void StaticCtor_001c3d50();
extern "C" void StaticCtor_001c4e30();
extern "C" void StaticCtor_001cd5d0();
extern "C" void StaticCtor_001cdcb0();
extern "C" void StaticCtor_001d1350();
extern "C" void StaticCtor_001d5788();
extern "C" void StaticCtor_001d6828();
extern "C" void StaticCtor_001d7218();
extern "C" void StaticCtor_001d7a10();
extern "C" void StaticCtor_001d7b68();
extern "C" void StaticCtor_001eec40();
extern "C" void StaticCtor_001ef830();
extern "C" void StaticCtor_001efa70();
extern "C" void StaticCtor_001f1748();
extern "C" void StaticCtor_001f20e8();
extern "C" void StaticCtor_001f8db8();
extern "C" void StaticCtor_001faf50();
extern "C" void StaticCtor_001ff7c8();
extern "C" void StaticCtor_001ffcd8();
extern "C" void func_00201600();
extern "C" void StaticCtor_00203928();
extern "C" void StaticCtor_00205e50();
extern "C" void func_0020B820();
extern "C" void func_0020CE08();
extern "C" void StaticCtor_0020d5b0();
extern "C" void func_0021D258();
extern "C" void func_0021D618();
extern "C" void func_00223F50();
extern "C" void func_002259B8();
extern "C" void func_00226530();
extern "C" void func_00226A98();
extern "C" void func_00226BF0();
extern "C" void func_00227330();
extern "C" void func_00227598();
extern "C" void func_00227B98();
extern "C" void func_00227FC8();
extern "C" void func_00229ED0();
extern "C" void func_0022B020();
extern "C" void func_0022B700();
extern "C" void func_0022C7F8();
extern "C" void func_002310E0();
extern "C" void func_002319C8();
extern "C" void func_00252788();
extern "C" void func_00252800();
extern "C" void func_00252898();
extern "C" void func_00252950();
extern "C" void func_00252A20();
extern "C" void func_00252AD0();
extern "C" void func_00252B88();
extern "C" void func_00252C80();
extern "C" void func_00252D80();
extern "C" void func_00252E20();
extern "C" void func_00252ED0();
extern "C" void func_00252FB0();
extern "C" void func_00253098();
extern "C" void func_00253170();
extern "C" void func_00253240();
extern "C" void func_00253360();
extern "C" void func_00254ED8();
extern "C" void gc__static_initialization_and_destruction_0_thunk();
extern "C" void guardposts__static_initialization_and_destruction_0_thunk();
extern "C" void pair__static_initialization_and_destruction_0_thunk();
extern "C" void proc__static_initialization_and_destruction_0_thunk();
extern "C" void static_initialization_and_destruction_0_1c3238_thunk();

extern "C" void func_00201D58();

// data-ok: retail's bytes at 0X2C8358
unsigned int g_idSemaMcCallback[7] = {0xffffffff, 0, 0x49497350, 0x7362696c, 0x20206663, 0x30303033, 0x21c};

// data-ok: typed from sceScfGetLanguage (lbu), retail's bytes at 0X2C8374
unsigned char D_002C8374 = 0;

// data-ok: retail's bytes at 0X2C8378
unsigned char D_002C8378[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 80, 115, 73, 73, 108, 105, 98, 109, 112, 101, 103, 32, 51, 48, 48, 48};

// data-ok: retail's bytes at 0X2C8398
unsigned int g_atimingRateMpeg[16] = {2, 0, 2, 0, 2, 3, 2, 3, 0, 0, 0, 0, 2, 4, 0, 6};

// data-ok: retail's bytes at 0X2C83D8
unsigned int g_astrcodeMpeg[40] = {0, 224, 0, 255, 0xffc00000, 189, 0xffffffff, 255, 0xffa00000, 189, 0xffffffff, 255, 0xffa10000, 189, 0xffffffff, 255, 0xff900000, 189, 0xffffffff, 255, 0, 192, 0, 255, 0x80000000, 189, 0xff000000, 255, 0xa0000000, 189, 0xff000000, 255, 0x88000000, 189, 0xff000000, 255, 0x90000000, 189, 0xff000000, 255};

// data-ok: retail's bytes at 0X2C8478
void *D_002C8478[8] = {(void *)func_00252788, (void *)func_00252898, (void *)func_00252A20, (void *)func_00252B88, (void *)func_00252D80, (void *)func_00252ED0, (void *)func_00253098, (void *)func_00253240};

// data-ok: retail's bytes at 0X2C8498
void *D_002C8498[10] = {(void *)func_00252800, (void *)func_00252950, (void *)func_00252AD0, (void *)func_00252C80, (void *)func_00252E20, (void *)func_00252FB0, (void *)func_00253170, (void *)func_00253360, 0, 0};

// data-ok: retail's bytes at 0X2C84C0
unsigned int g_abQuantIntraDefault[16] = {0x13101008, 0x16161310, 0x16161616, 0x1b1a181a, 0x1a1a1b1b, 0x1b1b1a1a, 0x1d1d1d1b, 0x1d222222, 0x1b1b1d1d, 0x20201d1d, 0x26252222, 0x22232325, 0x28262623, 0x30302828, 0x38382e2e, 0x5345453a};

// data-ok: retail's bytes at 0X2C8500
unsigned int g_abQuantNonIntraDefault[20] = {0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x10101010, 0x49497350, 0x6962696c, 0x20207570, 0x30303033};

// data-ok: retail's bytes at 0X2C8550
unsigned int g_aqwQuantIpuInit[20] = {0x13101008, 0x16161310, 0x16161616, 0x1b1a181a, 0x1a1a1b1b, 0x1b1b1a1a, 0x1d1d1d1b, 0x1d222222, 0x1b1b1d1d, 0x20201d1d, 0x26252222, 0x22232325, 0x28262623, 0x30302828, 0x38382e2e, 0x5345453a, 0x10101010, 0x10101010, 0x10101010, 0x10101010};

// data-ok: retail's bytes at 0X2C85A0
unsigned int D_002C85A0[8] = {0x4210000, 0x3e00842, 0x14a51084, 0x1ce718c6, 0x2529001f, 0x7c00294a, 0x35ad318c, 0x39ce7fff};

// data-ok: retail's bytes at 0X2C85C0
void *D_002C85C0[213] = {(void *)210, (void *)CreateSharedSlotheaps_114680_thunk, (void *)InitStaticBitmapA_thunk, (void *)InitStaticBitmapB_thunk, (void *)StaticInitMemory_thunk, (void *)StaticInitSlotheaps_116ed8_thunk, (void *)bez__static_initialization_and_destruction_0_thunk, (void *)CreateSharedSlotheaps_118510_thunk, (void *)bsp__static_initialization_and_destruction_0_thunk, (void *)StaticInitSlotheaps_119a68_thunk, (void *)StaticInitSlotheaps_119c48_thunk, (void *)StaticInitSlotheaps_119da0_thunk, (void *)StaticInitSlotheaps_119ef8_thunk, (void *)StaticInitSlotheaps_11a3f8_thunk, (void *)StaticInitSlotheaps_11ae88_thunk, (void *)StaticInitSlotheaps_11b050_thunk, (void *)StaticInitSlotheaps_11b1a8_thunk, (void *)StaticInitSlotheaps_11cb50_thunk, (void *)StaticInitSlotheaps_11ce08_thunk, (void *)StaticInitSlotheaps_11e040_thunk, (void *)bif__GLOBAL__I_slotheaps, (void *)__static_initialization_and_destruction_0_thunk, (void *)GlobalInitSpliceSlotheaps_126168, (void *)GlobalInitSpliceSlotheaps_1262c0, (void *)GlobalInitSpliceSlotheaps_126418, (void *)GlobalInitSpliceFrameSlotheaps, (void *)frame__static_initialization_and_destruction_0_thunk, (void *)gc__static_initialization_and_destruction_0_thunk, (void *)StaticInitSlotheaps_128b60_thunk, (void *)pair__static_initialization_and_destruction_0_thunk, (void *)proc__static_initialization_and_destruction_0_thunk, (void *)StaticInitializeRefSlotheaps_thunk, (void *)StaticInitializeSidebagSlotheaps_thunk, (void *)StaticInitSlotheaps_12acc0_thunk, (void *)StaticInitSlotheaps_12aeb0_thunk, (void *)StaticInitSlotheaps_12b258_thunk, (void *)CreateSharedSlotheaps_thunk, (void *)StaticInitSlotheaps_12e9f0_thunk, (void *)StaticInitSlotheaps_12ef98_thunk, (void *)StaticInitSlotheaps_12f0f0_thunk, (void *)aseg__static_initialization_and_destruction_0_thunk, (void *)asega__static_initialization_and_destruction_0_thunk, (void *)asegbl__static_initialization_and_destruction_0_thunk, (void *)barrier__static_initialization_and_destruction_0_thunk, (void *)StaticInitSlotheaps_1329a8_thunk, (void *)GlobalCtorBasic, (void *)GlobalCtorBbmark, (void *)GlobalCtorBentley, (void *)StaticInitSlotheaps_137780_thunk, (void *)StaticInitSlotheaps_1378d8_thunk, (void *)StaticInitSlotheaps_138db0_thunk, (void *)blip__static_initialization_and_destruction_0_thunk, (void *)bomb__static_initialization_and_destruction_0_thunk, (void *)StaticInitSlotheaps_13d400_thunk, (void *)GlobalCtorSharedSlotheaps, (void *)StaticInitSlotheaps_13e210_thunk, (void *)GlobalCtorJtPools, (void *)GlobalCtorSlotheaps_144618, (void *)GlobalCtorSlotheaps_144b08, (void *)StaticInitSwSlotheaps_thunk, (void *)StaticInitSwSlotheaps_2_thunk, (void *)StaticInitSwSlotheaps_3_thunk, (void *)StaticInitSlotheaps_1498f8_thunk, (void *)StaticInitSlotheaps_149eb0_thunk, (void *)GlobalCtor_14b640, (void *)GlobalCtor_14b7d8, (void *)StaticInitSlotheaps_14bd50_thunk, (void *)StaticInitSlotheaps_14c3f0_thunk, (void *)StaticInitSlotheaps_14c548_thunk, (void *)StaticInitSharedSlotheaps_thunk, (void *)GlobalCtorSlotheaps_14d3b8, (void *)cm__static_initialization_and_destruction_0_thunk, (void *)tn__static_initialization_and_destruction_0_thunk, (void *)StaticInitSlotheaps_151f70_thunk, (void *)StaticInitSlotheaps_153850_thunk, (void *)StaticInitSlotheaps_1539b0_thunk, (void *)GlobalCtorSensor, (void *)GlobalCtorSensorSight, (void *)difficulty__static_initialization_and_destruction_0_thunk, (void *)guardposts__static_initialization_and_destruction_0_thunk, (void *)hitfx__static_initialization_and_destruction_0_thunk, (void *)StaticInitSlotheaps_1577a0_thunk, (void *)StaticInitSlotheaps_1578f8_thunk, (void *)StaticInitSlotheaps_158480_thunk, (void *)dzg__static_initialization_and_destruction_0_thunk, (void *)expl__static_initialization_and_destruction_0_thunk, (void *)epsel__static_initialization_and_destruction_0_thunk, (void *)fade__static_initialization_and_destruction_0_thunk, (void *)font__static_initialization_and_destruction_0_thunk, (void *)InitStaticSlotheaps_frm_thunk, (void *)InitStaticSlotheaps_frm2_thunk, (void *)StaticInitSlotheaps_161238_thunk, (void *)StaticInitSlotheaps_166118_thunk, (void *)StaticInitSlotheaps_1667c8_thunk, (void *)glob__static_initialization_and_destruction_0_thunk, (void *)GlobalCtorFrameCopy, (void *)GlobalCtorBlend, (void *)StaticInitSlotheaps_170850_thunk, (void *)GlobalCtorGuardPools_171f38, (void *)GlobalCtorGuardPools_173138, (void *)GlobalCtorGuardPools_174878, (void *)StaticInitSlotheapsAlo_thunk, (void *)StaticInitSlotheapsSwarm_thunk, (void *)StaticInitSlotheaps_184750_thunk, (void *)_GLOBAL_I_bis, (void *)StaticCtor_00185110, (void *)StaticInitSlotheaps_1864b8_thunk, (void *)StaticInitSlotheaps_186ed8_thunk, (void *)StaticCtor_00188468, (void *)StaticInitSly_thunk, (void *)StaticCtor_0018f8e8, (void *)StaticInitSlotheaps_190f38_thunk, (void *)GlobalInitSlotheaps, (void *)StaticInit_Cnvo, (void *)StaticInit_Steppipe, (void *)StaticCtor_0019f088, (void *)StaticCtor_0019f3c8, (void *)GlobalCtorSlotheaps_1a02e0, (void *)GlobalCtorSlotheaps_1a0af8, (void *)StaticCtor_001a2bb0, (void *)StaticCtor_001a3000, (void *)StaticCtor_001a3240, (void *)StaticCtor_001a4de8, (void *)StaticCtor_001a5250, (void *)GlobalCtorSlotheaps_1a74f8, (void *)GlobalCtorSlotheaps_1a7bf8, (void *)GlobalCtorMark, (void *)StaticCtor_001ae110, (void *)GlobalCtorSlotheaps_1ae7b0, (void *)GlobalCtorSlotheaps_1ae908, (void *)StaticCtor_001b0b58, (void *)StaticCtor_001b1d98, (void *)GlobalCtorSlotheaps_1b2800, (void *)GlobalCtorMpeg, (void *)GlobalCtorMurray, (void *)GlobalCtorGuardLook, (void *)GlobalCtorStgSwitch, (void *)StaticCtor_001bc030, (void *)CreateSharedSlotheaps_1be240_thunk, (void *)CreateSharedSlotheaps_1befb8_thunk, (void *)StaticCtor_001c2900, (void *)StaticCtor_001c2a58, (void *)StaticCtor_001c2d00, (void *)static_initialization_and_destruction_0_1c3238_thunk, (void *)StaticCtor_001c3d50, (void *)StaticCtor_001c4e30, (void *)StaticInitKeypadFile_thunk, (void *)StaticInitLoadingLogo_thunk, (void *)StaticInitCloneFile_thunk, (void *)StaticInitPipeFile_thunk, (void *)StaticInitCarryFile_thunk, (void *)StaticCtor_001cd5d0, (void *)StaticCtor_001cdcb0, (void *)StaticCtor_001d1350, (void *)StaticInitSlotheaps_thunk_1d5130, (void *)StaticCtor_001d5788, (void *)StaticCtor_001d6828, (void *)StaticCtor_001d7218, (void *)StaticCtor_001d7a10, (void *)StaticCtor_001d7b68, (void *)GlobalCtorSlotheaps_1d93b8, (void *)StaticInitMenus_thunk, (void *)StaticInitSlotheaps_1df980_thunk, (void *)GlobalCtorSlotheaps_1e5d60, (void *)CreateSharedSlotheaps_1ea410_thunk, (void *)GlobalCtorSlotheaps_1ed788, (void *)AddRefSharedSlotheaps_thunk, (void *)StaticCtor_001eec40, (void *)StaticCtor_001ef830, (void *)StaticCtor_001efa70, (void *)StaticCtor_001f1748, (void *)StaticCtor_001f20e8, (void *)StaticCtor_001f8db8, (void *)StaticCtor_001faf50, (void *)StaticInitDestroySndbank_thunk, (void *)_GLOBAL__I_button, (void *)StaticCtor_001ff7c8, (void *)StaticCtor_001ffcd8, (void *)func_00201600, (void *)func_00201D58, (void *)StaticCtor_00203928, (void *)StaticCtor_00205e50, (void *)func_0020B820, (void *)func_0020CE08, (void *)StaticCtor_0020d5b0, (void *)StaticInitSlotheaps_20d878_thunk, (void *)GlobalCtorSw, (void *)InitDynamicTextStatics_thunk, (void *)InitArcTrailStatics_thunk, (void *)func_0021D258, (void *)func_0021D618, (void *)InitSharedSlotheaps_thunk, (void *)InitSharedSlotheaps_2_thunk, (void *)InitSharedSlotheaps_3_thunk, (void *)func_00223F50, (void *)func_002259B8, (void *)func_00226530, (void *)func_00226A98, (void *)func_00226BF0, (void *)func_00227330, (void *)func_00227598, (void *)func_00227B98, (void *)func_00227FC8, (void *)CreateSharedSlotheaps_2289f0_thunk, (void *)func_00229ED0, (void *)func_0022B020, (void *)func_0022B700, (void *)func_0022C7F8, (void *)func_002310E0, (void *)func_002319C8, (void *)func_00254ED8, 0, (void *)6};
