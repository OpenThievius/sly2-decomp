// SPDX-License-Identifier: GPL-3.0-or-later
// Retail .data 0X2BDD8C-0X2BDDE8 (piece data/dmas-dzg), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

extern "C" void AddBitmapUploads();
extern "C" void AddVifFlushaPacket();
extern "C" void DrawPassSetupCamera();
extern "C" void EnsureBlipVu1Code();
extern "C" void UploadRelightLights();
extern "C" void func_0013A858();
extern "C" void EndRelightLights();
extern "C" void AddFrameCopyPacket();
extern "C" void AddFrameCopyPacketTextured();
extern "C" void BeginVu1ProgramB();
extern "C" void BeginVu1ProgramBWithSetup();
extern "C" void BeginVu1ProgramAWithSetup();
extern "C" void BeginVu1ProgramBWithAlphaSetup();
extern "C" void EnsureVu1ProgramC();
extern "C" void DrawRogWindow0();
extern "C" void DrawRogWindow1();
extern "C" void func_00211A80();
extern "C" void func_00211C10();

// data-ok: retail's bytes at 0X2BDD8C
void *D_002BDD8C[23] = {(void *)BeginVu1ProgramB, (void *)EnsureVu1ProgramC, (void *)AddVifFlushaPacket, (void *)EnsureBlipVu1Code, (void *)func_0013A858, (void *)AddBitmapUploads, (void *)BeginVu1ProgramBWithSetup, (void *)UploadRelightLights, (void *)EndRelightLights, (void *)func_00211A80, (void *)func_00211C10, (void *)AddFrameCopyPacket, (void *)AddFrameCopyPacketTextured, (void *)AddFrameCopyPacket, (void *)AddFrameCopyPacketTextured, (void *)DrawRogWindow0, (void *)BeginVu1ProgramB, (void *)DrawRogWindow1, (void *)BeginVu1ProgramB, (void *)DrawPassSetupCamera, (void *)BeginVu1ProgramB, (void *)BeginVu1ProgramAWithSetup, (void *)BeginVu1ProgramBWithAlphaSetup};
