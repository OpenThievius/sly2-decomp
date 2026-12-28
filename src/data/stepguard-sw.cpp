// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BFCE0-0X2BFD38 (piece data/stepguard-sw), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void InitLoadingLogoThread();
extern "C" void InitSndSystem();
extern "C" void InitAlphaStatePackets();
extern "C" void InitDmaChannels();
extern "C" void StartupFont();
extern "C" void StartupFrame();
extern "C" void StartupGs__Fv();
extern "C" void InitPadSystem();
extern "C" void StartupThread__Fv();
extern "C" void StaticInitClock();
extern "C" void func_0014B660();
extern "C" void func_0014BA30();
extern "C" void StartupVu0();
extern "C" void StartupVu1();
extern "C" void func_001AA978();
extern "C" void InitHeap();
extern "C" void func_00211528();

extern "C" void StartupIop();
extern "C" void StartMpegDisplayThread();

// data-ok: retail's bytes at 0X2BFCE0
void *D_002BFCE0[20] = {(void *)InitDmaChannels, (void *)StartupThread__Fv, (void *)StartupIop, (void *)StartupGs__Fv, (void *)InitHeap, (void *)func_0014BA30, (void *)func_0014B660, (void *)StartupFont, (void *)InitPadSystem, (void *)StartupFrame, (void *)InitLoadingLogoThread, (void *)StaticInitClock, (void *)StartupVu0, (void *)StartupVu1, (void *)InitSndSystem, (void *)InitAlphaStatePackets, (void *)func_00211528, (void *)func_001AA978, (void *)StartMpegDisplayThread, 0};

// data-ok: retail's bytes at 0X2BFD30
float D_002BFD30 = 0.5f;

// data-ok: retail's bytes at 0X2BFD34
float D_002BFD34 = 0.5f;
